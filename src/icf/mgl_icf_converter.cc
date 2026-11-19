// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_converter.cc
 *  \brief      MGL ICF変換
 *  \date       Since: August 15, 2026. 23:40:42 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/icf/mgl_icf_converter.h>

#include <mgl/common/mgl_color_xterm.h>
#include <mgl/icf/mgl_icf_types.h>
#include <mgl/text/mgl_text_format.h>
#include <mgl/text/mgl_text_format_options.h>

namespace MGL::ICF
{
namespace
{
//! コンテナの予約サイズ
constexpr size_t kContainerReserveSize = 96;    // 96はデフォルトアロケータの最小ブロックに収まる最大値。
                                                // 常にデフォルトアロケータが使われる訳ではないため、ある種のおまじない。
}    // namespace
namespace
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      テキストからUTF-32文字を取得
 *  \param[out] u32char     UTF-32文字の格納先
 *  \param[in]  text        変換元のテキスト
 *  \return     解析した次の文字の先頭アドレス。失敗時はnullptr。
 */
/* ------------------------------------------------------------------------- */
const char *GetUTF32(char32_t &u32char, const char *text) noexcept
{
    u32char = static_cast<char32_t>(static_cast<uint8_t>(text[0]));
    int length = 0;

    // 1バイト
    if ((u32char & 0x80u) == 0)
    {
        length = 1;
    }
    // 2バイト
    else if ((u32char >> 5u) == 0x06)
    {
        u32char = u32char & 0x1Fu;
        length = 2;
    }
    // 3バイト
    else if ((u32char >> 4u) == 0x0E)
    {
        u32char = u32char & 0x0Fu;
        length = 3;
    }
    // 4バイト
    else if ((u32char >> 3u) == 0x1E)
    {
        u32char = u32char & 0x07u;
        length = 4;
    }
    // それ以外は不正
    else
    {
        return nullptr;
    }

    // 2バイト目以降を取得
    for (int i = 0; i < length - 1; i++)
    {
        const auto lowCode = static_cast<uint8_t>(text[i + 1]);
        if ((lowCode >> 6u) != 0x02)
        {
            return nullptr;
        }

        u32char <<= 6u;
        u32char |= (lowCode & 0x3Fu);
    }

    // 最短で符号化されていない文字は不正扱い
    if (((length == 2) && (u32char <= 0x7F)) ||
        ((length == 3) && (u32char <= 0x7FF)) ||
        ((length == 4) && (u32char <= 0xFFFF)))
    {
        return nullptr;
    }

    return &text[length];
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      文字に対応したインデックス文字を取得
 *  \param[in]  resource    変換元のリソース
 *  \param[in]  character   変換元の文字
 *  \param[in]  faceType    書体
 *  \return     インデックス符号
 */
/* ------------------------------------------------------------------------- */
IndexCode GetIndexCode(
    const IResource &resource,
    char32_t character,
    FaceType faceType) noexcept
{
    switch (character)
    {
        // NUL文字は終了コード
        case '\0':
            return IndexCode(Code::EndOfText);

        // ラインフィードは改行
        case 0x0A:
            return IndexCode(Code::NewLine);

        // 復帰コードは無視
        case 0x0D:
            return IndexCode(Code::Ignore);

        default:
            break;
    }

    return IndexCode(resource.GetIndex(character, faceType, 0 /*TODO*/));
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォーマットオプションをICF文字列に変換
 *  \param[in]  options フォーマットオプション
 *  \return     ICF文字列
 */
/* ------------------------------------------------------------------------- */
String ConvertFormatOptions(const Text::FormatOptions &options) noexcept
{
    String result;

    constexpr Text::FormatOptions kDefaultOptions;

    // 引数インデックス
    if (options.index != kDefaultOptions.index)
    {
        result.Append(ControlCode(
            ControlNumber::SubstituteIndex,
            static_cast<uint8_t>(options.index)));
    }

    // 桁幅
    if (options.width != kDefaultOptions.width)
    {
        result.Append(ControlCode(
            ControlNumber::SubstituteDigitNumber,
            static_cast<uint8_t>(options.width)));
    }

    // 桁埋め文字
    if (options.fillCharacter != kDefaultOptions.fillCharacter)
    {
        result.Append(ControlCode(
            ControlNumber::SubstituteFillCharacter,
            static_cast<uint8_t>(options.fillCharacter)));
    }

    // 小数点以下の桁幅
    if (options.precision != kDefaultOptions.precision)
    {
        result.Append(ControlCode(
            ControlNumber::SubstitutePrecision,
            static_cast<uint8_t>(options.precision)));
    }

    // 16進数表示設定
    if (options.hexWidth != kDefaultOptions.hexWidth || options.valueDisplayMode != kDefaultOptions.valueDisplayMode)
    {
        auto argument = static_cast<uint8_t>(static_cast<uint8_t>(options.hexWidth) & 0x3Fu);
        if (options.valueDisplayMode == Text::FormatOptions::ValueDisplayMode::UpperCaseHex)
        {
            argument |= 1u << 7u;
        }

        result.Append(ControlCode(
            ControlNumber::SubstituteHexView,
            argument));
    }

    // 各種フラグ
    if ((options.showPlusSign != kDefaultOptions.showPlusSign) ||
        (options.showSeparator != kDefaultOptions.showSeparator) ||
        (options.skipAutoIndex != kDefaultOptions.skipAutoIndex))
    {
        uint8_t flags = 0;

        // 符号の表示
        if (options.showPlusSign)
        {
            flags |= 1u << static_cast<uint8_t>(SubstituteFlagLayout::PlusSign);
        }
        // 区切り文字の表示
        if (options.showSeparator)
        {
            flags |= 1u << static_cast<uint8_t>(SubstituteFlagLayout::ShowSeparator);
        }
        // 自動インデックスのスキップ
        if (options.skipAutoIndex)
        {
            flags |= 1u << static_cast<uint8_t>(SubstituteFlagLayout::SkipAutoIndex);
        }

        result.Append(ControlCode(
            ControlNumber::SubstituteFlags,
            flags));
    }

    // 最後に置換符号を追加
    result.Append(Code::Substitute);

    return result;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      置換オプションを解析
 *  \param[out] string      ICF文字列
 *  \param[in]  resource    変換元のリソース
 *  \param[in]  enable      有効フラグ
 *  \param[in]  text        解析するテキスト
 *  \param[in]  faceType    フォントフェイスの種類
 *  \return     解析した文字の次のアドレス。失敗時はtextと同じ。
 */
/* ------------------------------------------------------------------------- */
const char *ParseSubstitute(
    String &string,
    const IResource &resource,
    bool enable,
    const char *text,
    FaceType faceType) noexcept
{
    // フォーマットの無効化が指定されているならパースしない
    if (!enable)
    {
        return text;
    }

    // 先頭が'{'でなければ置換ではない
    if (text[0] != '{')
    {
        return text;
    }

    // '{'が連続して続いている場合はエスケープシーケンス
    if (text[1] == '{')
    {
        string.Append(GetIndexCode(resource, '{', faceType));
        return &text[2];
    }

    // パースしてインデックス文字に変換
    Text::FormatOptions options;
    if (const auto *next = Text::FormatArgument::Parse(options, text); text != next)
    {
        if (options.isValid)
        {
            string.Append(ConvertFormatOptions(options));
        }

        return next;
    }

    return text;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          色指定タグを解析
 *  \param[out]     string      ICF文字列
 *  \param[in]      tagName     タグ名
 */
/* ------------------------------------------------------------------------- */
void ParseColorTag(String &string, const STL::string &tagName) noexcept
{
    if (tagName.empty())
    {
        return;
    }

    if (auto xcolor = GetXColor(Hash::FNV1a(tagName.c_str())); xcolor)
    {
        string.Append(ControlCode(ControlNumber::Color, static_cast<uint8_t>(xcolor.value())));
    }
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          書体指定タグを解析
 *  \param[out]     string      ICF文字列
 *  \param[in,out]  faceType    フォントフェイスの種類
 *  \param[in]      tagName     タグ名
 *  \param[in]      resource    変換元のリソース
 */
/* ------------------------------------------------------------------------- */
void ParseFaceTag(
    String &string,
    FaceType &faceType,
    const STL::string &tagName,
    const IResource &resource) noexcept
{
    // 一旦はボールドのみに対応する。今後どうするかは未定。
    if (tagName == "bold")
    {
        if (resource.GetProperties().validFaces.Has(FaceType::Bold))
        {
            if (string.Append(ControlCode(
                    ControlNumber::FontFace,
                    static_cast<uint8_t>(FaceType::Bold))))
            {
                faceType = FaceType::Bold;
            }
        }
    }
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          ルビを解析
 *  \param[out]     string      ICF文字列
 *  \param[in]      faceType    フォントフェイスの種類
 *  \param[in]      tagName     タグ名
 *  \param[in]      resource    変換元のリソース
 *  \retval         true        成功
 *  \retval         false       失敗
 */
/* ------------------------------------------------------------------------- */
bool ParseRuby(
    String &string,
    FaceType faceType,
    const STL::string &tagName,
    const IResource &resource) noexcept
{
    STL::string baseText;
    STL::string rubyText;
    bool isWide = false;

    baseText.reserve(kContainerReserveSize);
    rubyText.reserve(kContainerReserveSize);

    auto hasRubyFace = resource.GetProperties().validFaces.Has(FaceType::Ruby);

    const char *name = tagName.c_str();

    // 親文字を取得
    size_t delimiter = 0;
    for (size_t i = 0;; i++)
    {
        // 区切り文字':'をチェック
        if (name[i] == ':')
        {
            // ':'が連続していなければ区切り文字
            if (name[i + 1] != ':')
            {
                delimiter = i;
                break;
            }

            // 連続している場合はエスケープシーケンス
            baseText.push_back(':');
            i++;
        }
        // 区切り文字'='をチェック
        else if (name[i] == '=')
        {
            // '='が連続していなければ区切り文字
            if (name[i + 1] != '=')
            {
                isWide = true;
                delimiter = i;
                break;
            }

            // 連続している場合はエスケープシーケンス
            baseText.push_back('=');
            i++;
        }
        // 区切り文字が来る前にタグ名が終了していたらルビ扱いにしない
        else if (name[i] == '\0')
        {
            return false;
        }
        else
        {
            baseText.push_back(name[i]);
        }
    }

    // ルビ文字を取得
    for (size_t i = delimiter + 1; name[i] != '\0'; i++)
    {
        rubyText.push_back(name[i]);
    }

    // 親文字とルビ文字のどちらかが空であれば失敗
    if (baseText.empty() || rubyText.empty())
    {
        return false;
    }

    // 親文字をUTF-32に変換
    STL::u32string u32BaseText;
    u32BaseText.reserve(224);
    {
        const auto *current = baseText.c_str();
        while (*current != '\0')
        {
            char32_t u32char = 0;
            if (const auto *next = GetUTF32(u32char, current); next != nullptr)
            {
                u32BaseText.push_back(u32char);
                current = next;
            }
            else
            {
                return false;
            }
        }
    }

    // ルビ文字をUTF-32に変換
    STL::u32string u32RubyText;
    if (hasRubyFace)
    {
        u32RubyText.reserve(224);
        const auto *current = rubyText.c_str();
        while (*current != '\0')
        {
            char32_t u32char = 0;
            if (const auto *next = GetUTF32(u32char, current); next != nullptr)
            {
                u32RubyText.push_back(u32char);
                current = next;
            }
            else
            {
                return false;
            }
        }
    }

    // ルビ開始文字を挿入
    if (hasRubyFace)
    {
        string.Append(isWide ? Code::WideRubyStart : Code::RubyStart);
    }

    // 親文字をインデックス文字に変換
    for (const auto character : u32BaseText)
    {
        string.Append(GetIndexCode(resource, character, faceType));
    }

    if (hasRubyFace)
    {
        // ルビ区切り文字を挿入
        string.Append(Code::RubySeparator);

        // ルビ文字をインデックス文字に変換
        for (auto character : u32RubyText)
        {
            string.Append(GetIndexCode(resource, character, faceType));
        }

        // ルビ終了文字を挿入
        string.Append(Code::RubyEnd);
    }

    return true;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          リセットタグを解析
 *  \param[out]     string      ICF文字列
 *  \param[in,out]  faceType    フォントフェイスの種類
 *  \param[in]      tagName     タグ名
 */
/* ------------------------------------------------------------------------- */
void ParseResetTag(
    String &string,
    FaceType &faceType,
    const STL::string &tagName) noexcept
{
    // タグ名が空であれば全てのタグをリセット
    if (tagName.empty())
    {
        string.Append(Code::ResetAll);
        faceType = FaceType::Normal;
    }
    else
    {
        for (const auto letter : tagName)
        {
            // 色変更をリセット
            if (letter == '#')
            {
                string.Append(Code::ResetColor);
            }
            // 書体変更をリセット
            else if (letter == '$')
            {
                string.Append(Code::ResetFontFace);
                faceType = FaceType::Normal;
            }
        }
    }
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      タグ名を取得
 *  \param[out] tagName     タグ名の格納先
 *  \param[in]  text        解析元のテキスト
 *  \return     解析後の次の文字の先頭アドレス。失敗時はtextと同じ。
 */
/* ------------------------------------------------------------------------- */
const char *GetTagName(STL::string &tagName, const char *text) noexcept
{
    for (size_t i = 0;; i++)
    {
        auto letter = text[i];

        if (letter == '>')
        {
            return &text[i + 1];
        }

        switch (letter)
        {
            case '\0':
            case 0x0D:
            case 0x0A:
                return text;

            default:
                tagName.push_back(letter);
                break;
        }
    }
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          タグの解析
 *  \param[out]     string      ICF文字列
 *  \param[in,out]  faceType    フォントフェイスの種類
 *  \param[in]      resource    変換元のリソース
 *  \param[in]      enable      有効フラグ
 *  \param[in]      text        解析するテキスト
 *  \return         解析した文字の次のアドレス。失敗時はtextと同じ。
 */
/* ------------------------------------------------------------------------- */
const char *ParseTag(
    String &string,
    FaceType &faceType,
    const IResource &resource,
    bool enable,
    const char *text) noexcept
{
    // 無効なら何もしない
    if (!enable)
    {
        return text;
    }

    // 先頭が'<'でなければタグではない
    const auto *current = text;
    if (*current != '<')
    {
        return text;
    }
    current++;

    // '<'が連続しているならエスケープシーケンス
    if (*current == '<')
    {
        string.Append(GetIndexCode(resource, '<', faceType));
        return current + 1;
    }

    const auto tagType = *current++;

    // タグを解析
    if ((tagType == '#') || (tagType == '$') || (tagType == '@') || (tagType == '/'))
    {
        STL::string tagName;
        tagName.reserve(kContainerReserveSize);

        if (const auto *next = GetTagName(tagName, current); next != current)
        {
            // 色指定
            if (tagType == '#')
            {
                ParseColorTag(string, tagName);
            }
            // 書体指定
            else if (tagType == '$')
            {
                ParseFaceTag(string, faceType, tagName, resource);
            }
            // ルビ
            else if (tagType == '@')
            {
                ParseRuby(string, faceType, tagName, resource);
            }
            // タグのリセット
            else if (tagType == '/')
            {
                ParseResetTag(string, faceType, tagName);
            }

            return next;
        }
    }

    return text;
}
}    // namespace

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      Unicode文字列をICF文字列に変換
 *  \param[in]  text            変換元の文字列
 *  \param[in]  resource        変換元のリソース
 *  \param[in]  enableFormat    テキスト整形を有効にするかのフラグ
 *  \param[in]  enableTag       タグを有効にするかのフラグ
 *  \return     ICF文字列。失敗時には空の文字列。
 */
/* ------------------------------------------------------------------------- */
String UnicodeToICF(
    const STL::string &text,
    const IResource &resource,
    bool enableFormat,
    bool enableTag) noexcept
{
    // 変換元が空なら処理する必要なし
    if (text.empty())
    {
        return String();
    }

    // 格納先を準備
    String string(text.size() * 2);    // 元のサイズの倍あれば足りるだろうという想定

    auto currentFaceType = FaceType::Normal;
    const char *current = text.c_str();

    while (*current != '\0')
    {
        const char *next = nullptr;

        // 改行
        if ((*current == 0x0A) || (*current == 0x0D))
        {
            if (*current == 0x0A)    // LFのみ変換（CRは無視）
            {
                string.Append(Code::NewLine);
            }
            current++;
        }
        // 置換
        else if (next = ParseSubstitute(string, resource, enableFormat, current, currentFaceType); next != current)
        {
            current = next;
        }
        // タグ
        else if (next = ParseTag(string, currentFaceType, resource, enableTag, current); next != current)
        {
            current = next;
        }
        // それ以外はインデックスに変換
        else
        {
            char32_t u32char = 0;
            if (next = GetUTF32(u32char, current); next != nullptr)
            {
                string.Append(GetIndexCode(resource, u32char, currentFaceType));
                current = next;
            }
            else
            {
                break;
            }
        }
    }

    // 末尾に終端符号を付与
    string.Append(Code::EndOfText);

    return string;
}
}    // namespace MGL::ICF

// vim: et ts=4 sw=4 sts=4
