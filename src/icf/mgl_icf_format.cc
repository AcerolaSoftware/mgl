// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_icf_format.cc
 *  \brief      MGL ICF文字列整形
 *  \date       Since: August 16, 2026. 19:19:53 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/icf/mgl_icf_format.h>

#include <mgl/icf/mgl_icf_converter.h>

namespace MGL::ICF
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      ICF文字列の整形
 *  \param[in]  string      整形する文字列
 *  \param[in]  resource    変換元のリソース
 *  \param[in]  args        引数
 *  \return     整形後のICF文字列
 */
/* ------------------------------------------------------------------------- */
String Format(const StringView &string, const IResource &resource, const Text::FormatArgs &args) noexcept
{
    String dest(string.GetSize() * 2);

    Text::FormatOptions options;
    options.isValid = true;
    size_t autoIndex = 0;

    for (size_t currentOffset = 0;; currentOffset++)
    {
        const auto code = string[currentOffset];
        if (code == Code::EndOfText)
        {
            break;
        }

        const ControlCode controlCode(code);
        const auto number = controlCode.GetNumber();
        const auto argument = controlCode.GetArgument();

        // 置換設定
        switch (number)
        {
            // 置換設定 - 引数のインデックス
            case ControlNumber::SubstituteIndex:
                options.index = argument;
                continue;

            // 置換設定 - 数値の桁幅設定
            case ControlNumber::SubstituteDigitNumber:
                options.width = argument;
                continue;

            // 置換設定 - 桁幅の埋め文字設定
            case ControlNumber::SubstituteFillCharacter:
                options.fillCharacter = static_cast<char>(argument);
                continue;

            // 置換設定 - 16進数表示設定
            case ControlNumber::SubstituteHexView:
                options.hexWidth = static_cast<int>(argument & 0x3Fu);
                options.valueDisplayMode = ((argument & 0x80u) != 0)
                                               ? Text::FormatOptions::ValueDisplayMode::UpperCaseHex
                                               : Text::FormatOptions::ValueDisplayMode::LowerCaseHex;
                continue;

            // 置換設定 - 小数点数の表示精度
            case ControlNumber::SubstitutePrecision:
                options.precision = argument;
                continue;

            // 置換設定 - フラグ情報
            case ControlNumber::SubstituteFlags:
            {
                SubstituteFlags flags(argument);
                options.showPlusSign = flags.Has(SubstituteFlagLayout::PlusSign);
                options.showSeparator = flags.Has(SubstituteFlagLayout::ShowSeparator);
                options.skipAutoIndex = flags.Has(SubstituteFlagLayout::SkipAutoIndex);
            }
                continue;

            // それ以外は置換設定でない
            default:
                break;
        }

        // 置換の実行
        if (code == Code::Substitute)
        {
            // インデックスの指定があればそのインデックス，無ければ自動インデックスを使う
            size_t argsIndex = autoIndex;
            if (options.index >= 0)
            {
                argsIndex = static_cast<size_t>(options.index);
            }

            STL::string argumentString;

            // インデックスが引数の有効範囲内であれば置き換え文字を取得
            if (argsIndex < args.size())
            {
                argumentString += args[argsIndex].ToString(options);
            }
            // 有効範囲外
            else
            {
                argumentString += "<!OOR!>";    // Out Of Range
            }

            // 置き換え文字をインデックス化して追加
            dest.Append(UnicodeToICF(argumentString, resource, false, false));

            // 自動インデックスをスキップするオプションが指定されていなければ更新
            if (!options.skipAutoIndex)
            {
                autoIndex++;
            }

            // オプションは一度使用したらデフォルトに戻す
            options = Text::FormatOptions();
            options.isValid = true;
        }
        // インデックス符号はそのまま追加
        else if (const auto indexCode = string.GetIndexCode(currentOffset); indexCode.IsValid())
        {
            dest.Append(indexCode);
            currentOffset += indexCode.GetSize() - 1;    // インデックス符号は2つペアになる可能性がある。
        }
    }

    // 最後に終端文字を書き込んでおく
    dest.Append(Code::EndOfText);

    return dest;
}
}    // namespace MGL::ICF

// vim: et ts=4 sw=4 sts=4
