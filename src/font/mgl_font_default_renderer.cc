// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_default_renderer.cc
 *  \brief      MGL デフォルトのフォントレンダラ
 *  \date       Since: August 4, 2026. 23:33:43 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/font/mgl_font_default_renderer.h>

#include <mgl/icf/mgl_icf_converter.h>
#include <mgl/icf/mgl_icf_format.h>

namespace MGL::Font
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief          文字の表示
 *  \param[in]      resource    フォントリソース
 *  \param[in]      options     表示オプション
 *  \param[in]      text        表示する文字列
 *  \param[in]      formatArgs  フォーマット引数
 *  \retval         true        文字列を最後まで表示した
 *  \retval         false       文字列の表示を途中で中断した
 */
/* ------------------------------------------------------------------------- */
bool DefaultRenderer::Print(
    Options &options,
    const IResource &resource,
    const char *text,
    const Text::FormatArgs &formatArgs) noexcept
{
    // 受けた文字列がNULLなら何もしない
    if (text == nullptr)
    {
        return true;
    }

    // 受けた文字列が空なら何もしない
    if (*text == '\0')
    {
        return true;
    }

    // 表示上限数が0なら何もしない
    if (options.limitCount == 0)
    {
        return false;
    }

    // ICF文字列に変換して表示
    const auto string = ICF::UnicodeToICF(text, resource, true, true);
    return Print(options, resource, string, formatArgs);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          ICF文字列を表示
 *  \param[in]      resource        フォントリソース
 *  \param[in]      options         表示オプション
 *  \param[in]      string          表示するICF文字列
 *  \param[in]      formatArgs      フォーマット引数
 *  \retval         true            文字列を最後まで表示した
 *  \retval         false           文字列の表示を途中で中断した
 */
/* ------------------------------------------------------------------------- */
bool DefaultRenderer::Print(
    Options &options,
    const IResource &resource,
    const ICF::StringView &string,
    const Text::FormatArgs &formatArgs) noexcept
{
    // 受けた文字列が空なら何もしない
    if (string.IsEmpty())
    {
        return true;
    }

    // 表示上限数が0なら何もしない
    if (options.limitCount == 0)
    {
        return false;
    }

    // 描画準備
    Render::Renderer2D renderer;
    Work work(renderer);
    work.drawOption = options;
    work.position = options.firstPosition;
    work.faceType = ICF::FaceType::Normal;
    work.remainCount = options.limitCount;
    work.drawOption.SetAlignment(kAlignmentMiddleCenter);

    // 整形後の文字列を取得
    const auto formattedString = ICF::Format(string, resource, formatArgs);

    auto isTerminated = false;

    for (size_t current = 0;;)
    {
        // 終端に達していたら終了
        if (formattedString[current] == ICF::Code::EndOfText)
        {
            isTerminated = true;
            break;
        }

        // 1行分表示
        current = PrintLine(resource, work, options, formattedString, current);

        // 改行後の表示位置の更新
        if (formattedString[current] == ICF::Code::NewLine)
        {
            work.position.x = options.firstPosition.x;
            work.position.y += (resource.GetLineAdvance(0 /*TODO*/) * options.scale.y) + options.margin.y;
            current++;
        }

        // 残り表示数が0なら抜ける
        if (work.remainCount == 0)
        {
            break;
        }
    }

    // 次の文字の表示位置を更新n
    options.firstPosition = work.position;

    return isTerminated;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          1行分の表示
 *  \param[in]      resource        フォントリソース
 *  \param[in,out]  work            表示用パラメータの構造体
 *  \param[in]      options         フォントオプション
 *  \param[in]      string          ICF文字列
 *  \param[in]      stringOffset    文字列上の開始位置
 *  \retval         true            文字列を最後まで表示した
 *  \retval         false           文字列の表示を途中で中断した
 */
/* ------------------------------------------------------------------------- */
size_t DefaultRenderer::PrintLine(
    const IResource &resource,
    Work &work,
    const Options &options,
    const ICF::StringView &string,
    size_t stringOffset) noexcept
{
    const auto topCode = string[stringOffset];

    // 入力された文字列の先頭が既に行末であれば何もしない
    if (topCode == ICF::Code::NewLine || topCode == ICF::Code::EndOfText)
    {
        return stringOffset;
    }

    // 水平アンカーが左寄せでなければ位置を補正
    if ((options.horizontalAlignment == Alignment::Horizontal::Center) ||
        (options.horizontalAlignment == Alignment::Horizontal::Right))
    {
        // 行末までの幅を計算
        float offset = GetLineWidth(resource, work, options, string, stringOffset);

        // 中央揃えの場合はオフセットを半分にする
        if (options.horizontalAlignment == Alignment::Horizontal::Center)
        {
            offset *= 0.5f;
        }

        work.position.x -= offset;
    }

    // 行の終端まで描画
    auto current = stringOffset;
    while (work.remainCount != 0)
    {
        const auto code = string[current];
        const ICF::ControlCode controlCode(code);

        // 改行か終了コードで終了
        if ((code == ICF::Code::NewLine) || (code == ICF::Code::EndOfText))
        {
            break;
        }

        // 色の変更
        if (controlCode.GetNumber() == ICF::ControlNumber::Color)
        {
            work.drawOption.SetMaskColor(XColor{controlCode.GetArgument()});
        }
        // 書体の変更
        else if (controlCode.GetNumber() == ICF::ControlNumber::FontFace)
        {
            work.faceType = ICF::FaceType{controlCode.GetArgument()};
        }
        // ルビ
        else if ((code == ICF::Code::RubyStart) || (code == ICF::Code::WideRubyStart))
        {
            current = PrintRuby(resource, work, options, string, current);
        }
        // 全てのタグをリセット
        else if (code == ICF::Code::ResetAll)
        {
            work.drawOption.SetMaskColor(options.maskColor);
            work.faceType = ICF::FaceType::Normal;
        }
        // 色をリセット
        else if (code == ICF::Code::ResetColor)
        {
            work.drawOption.SetMaskColor(options.maskColor);
        }
        // 書体のリセット
        else if (code == ICF::Code::ResetFontFace)
        {
            work.faceType = ICF::FaceType::Normal;
        }
        // それ以外はグリフに変換
        else if (const auto indexCode = string.GetIndexCode(current); indexCode.IsValid())
        {
            if (const auto *glyph = resource.GetGlyph(indexCode.GetIndex(), work.faceType, 0 /*TODO*/); glyph != nullptr)
            {
                if (glyph->texture.GetTexture().IsValid())
                {
                    const auto &textureBounds = glyph->texture.GetBounds();
                    const Vector2 drawPosition(
                        work.position.x + (((textureBounds.width / 2.0f) + glyph->bearing.x) * options.scale.x),
                        work.position.y + (((textureBounds.height / 2.0f) - glyph->bearing.y) * options.scale.y));

                    work.renderer.DrawSprite(drawPosition, glyph->texture, work.drawOption);
                }

                work.position.x += (options.margin.x + glyph->advance) * options.scale.x;

                if (work.remainCount >= 1)
                {
                    work.remainCount--;
                }
            }
        }

        current++;
    }

    return current;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief          ルビ付き文字の描画
 *  \param[in]      resource        フォントリソース
 *  \param[in,out]  work            表示用パラメータの構造体
 *  \param[in]      options         フォントオプション
 *  \param[in]      string          ICF文字列
 *  \param[in]      offset          文字列上の開始位置
 *  \return         ルビ付き文字の終了位置
 */
/* ------------------------------------------------------------------------- */
size_t DefaultRenderer::PrintRuby(
    const IResource &resource,
    Work &work,
    const Options &options,
    const ICF::StringView &string,
    size_t offset) noexcept
{
    // ルビの区切り符号の位置を取得
    const auto separatorOffset = string.Find(ICF::Code::RubySeparator, offset + 1);
    if (separatorOffset == SIZE_MAX)
    {
        return offset;    // 見つからなければ失敗
    }

    // ルビの終了符号の位置を取得
    const auto endOffset = string.Find(ICF::Code::RubySeparator, separatorOffset + 1);
    if (endOffset == SIZE_MAX)
    {
        return offset;    // 見つからなければ失敗
    }

    // 親文字を幅広にするかを取得
    const bool isWide = string[offset] == ICF::Code::WideRubyStart;

    // ルビの幅を取得
    float baseTextWidth = 0.0f;
    float rubyTextWidth = 0.0f;
    uint32_t baseTextCount = 0;
    if (const auto tailOffset = GetRubyWidth(baseTextWidth, rubyTextWidth, baseTextCount, resource, string, offset, work.faceType, options); tailOffset == offset)
    {
        return offset;
    }

    auto currentPosition = work.position;

    // 幅広にする場合は追加のマージンを算出
    float additionalMargin = 0.0f;
    if (isWide && (baseTextWidth < rubyTextWidth))
    {
        additionalMargin = (rubyTextWidth - baseTextWidth) / static_cast<float>(baseTextCount + 1);
        baseTextWidth = rubyTextWidth;
        currentPosition.x += additionalMargin;
    }

    bool shouldPrintRuby = true;

    // 親文字を描画
    auto current = offset + 1;
    while (current < separatorOffset)
    {
        const auto indexCode = string.GetIndexCode(current);

        // ルビ内の制御符号は基本的にスキップ（本来は不正）
        if (!indexCode.IsValid())
        {
            current++;
            continue;
        }

        // グリフを取得して描画
        if (const auto *glyph = resource.GetGlyph(indexCode.GetIndex(), work.faceType, 0 /*TODO*/); glyph != nullptr)
        {
            if (glyph->texture.GetTexture().IsValid())
            {
                const auto &textureBounds = glyph->texture.GetBounds();
                const Vector2 drawPosition(
                    currentPosition.x + (((textureBounds.width / 2.0f) + glyph->bearing.x) * options.scale.x),
                    currentPosition.y + (((textureBounds.height / 2.0f) - glyph->bearing.y) * options.scale.y));

                work.renderer.DrawSprite(drawPosition, glyph->texture, work.drawOption);
            }

            currentPosition.x += (options.margin.x + glyph->advance) * options.scale.x;
            currentPosition.x += additionalMargin;
        }

        // 文字カウントを減らして0なら終了
        if (work.remainCount >= 1)
        {
            if (--work.remainCount <= 0)
            {
                shouldPrintRuby = false;    // 親文字表示中に文字数制限に達して中断した場合、ルビは表示しない。
                current = separatorOffset;
                break;
            }
        }

        current += indexCode.GetSize();
    }

    // 表示するならルビを表示
    if (shouldPrintRuby)
    {
        // ルビの表示位置を算出
        auto rubyPosition = work.position;
        rubyPosition.x += baseTextWidth / 2.0f;
        rubyPosition.x -= rubyTextWidth / 2.0f;
        rubyPosition.y -= resource.GetRubyOffset(0 /*TODO*/);

        // ルビを描画
        current = separatorOffset + 1;
        while (current < endOffset)
        {
            const auto indexCode = string.GetIndexCode(current);

            // ルビ内の制御符号は基本的にスキップ（本来は不正）
            if (!indexCode.IsValid())
            {
                current++;
                continue;
            }

            // グリフを取得して描画
            if (const auto *glyph = resource.GetGlyph(indexCode.GetIndex(), ICF::FaceType::Ruby, 0 /*TODO*/); glyph != nullptr)
            {
                if (glyph->texture.GetTexture().IsValid())
                {
                    const auto &textureBounds = glyph->texture.GetBounds();
                    const Vector2 drawPosition(
                        rubyPosition.x + (((textureBounds.width / 2.0f) + glyph->bearing.x) * options.scale.x),
                        rubyPosition.y + (((textureBounds.height / 2.0f) - glyph->bearing.y) * options.scale.y));

                    work.renderer.DrawSprite(drawPosition, glyph->texture, work.drawOption);
                }

                rubyPosition.x += glyph->advance * options.scale.x;
            }

            current += indexCode.GetSize();
        }
    }

    // 送り幅を適用
    work.position.x += baseTextWidth;

    return endOffset;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      1行分の幅を計算
 *  \param[in]  resource        フォントリソース
 *  \param[in]  work            表示用パラメータの構造体
 *  \param[in]  options         フォントオプション
 *  \param[in]  string          ICF文字列
 *  \param[in]  offset          文字列上の開始位置
 *  \return     1行分の幅
 */
/* ------------------------------------------------------------------------- */
float DefaultRenderer::GetLineWidth(
    const IResource &resource,
    const Work &work,
    const Options &options,
    const ICF::StringView &string,
    size_t offset) noexcept
{
    auto currentFaceType = work.faceType;

    // 行末までの文字数をカウントして補正するオフセット（文字幅）を計算する
    auto width = 0.0f;
    for (auto current = offset;;)
    {
        const auto code = string[current];
        const ICF::ControlCode controlCode(code);

        // 改行
        if ((code == ICF::Code::NewLine) || (code == ICF::Code::EndOfText))
        {
            break;
        }
        // 書体の変更
        else if (controlCode.GetNumber() == ICF::ControlNumber::FontFace)
        {
            currentFaceType = ICF::FaceType{controlCode.GetArgument()};
            current++;
        }
        // ルビ
        else if ((code == ICF::Code::RubyStart) || (code == ICF::Code::WideRubyStart))
        {
            float baseTextWidth = 0.0f;
            float rubyTextWidth = 0.0f;
            uint32_t baseTextCount = 0;
            const auto next = GetRubyWidth(baseTextWidth, rubyTextWidth, baseTextCount, resource, string, current, currentFaceType, options);
            if (next != current)
            {
                if (code == ICF::Code::WideRubyStart)
                {
                    width += std::max(baseTextWidth, rubyTextWidth);
                }
                else
                {
                    width += baseTextWidth;
                }
                current = next;
            }
            else
            {
                current++;
            }
        }
        // 書体のリセット
        else if ((code == ICF::Code::ResetAll) || (code == ICF::Code::ResetFontFace))
        {
            currentFaceType = ICF::FaceType::Normal;
            current++;
        }
        // インデックス
        else if (const auto indexCode = string.GetIndexCode(current); indexCode.IsValid())
        {
            if (const auto *glyph = resource.GetGlyph(indexCode.GetIndex(), currentFaceType, 0 /*TODO*/); glyph != nullptr)
            {
                width += (options.margin.x + glyph->advance) * options.scale.x;
            }

            current += indexCode.GetSize();
        }

        // 上記以外は単にスキップ
        current++;
    }

    return width;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      ルビ付き文字の幅を取得
 *  \param[out] baseTextWidth   親文字の幅の格納先
 *  \param[out] rubyTextWidth   ルビ文字の幅の格納先
 *  \param[out] baseTextCount   親文字の数の格納先
 *  \param[in]  resource        フォントリソース
 *  \param[in]  string          ICF文字列
 *  \param[in]  offset          文字列上の開始位置
 *  \param[in]  faceType        書体
 *  \param[in]  options         フォントオプション
 *  \return     ルビ付き表示の終了位置
 */
/* ------------------------------------------------------------------------- */
size_t DefaultRenderer::GetRubyWidth(
    float &baseTextWidth,
    float &rubyTextWidth,
    uint32_t &baseTextCount,
    const IResource &resource,
    const ICF::StringView &string,
    size_t offset,
    ICF::FaceType faceType,
    const Options &options) noexcept
{
    baseTextCount = 0;
    baseTextWidth = 0.0f;
    rubyTextWidth = 0.0f;

    // 親文字の幅を算出
    auto current = offset + 1;
    while (string[current] != ICF::Code::RubySeparator)
    {
        const auto indexCode = string.GetIndexCode(current);

        // 途中でルビの区切り符号以外の制御符号が見つかったら失敗
        if (!indexCode.IsValid())
        {
            return offset;
        }

        // 親文字の幅と文字数を加算
        if (const auto *glyph = resource.GetGlyph(indexCode.GetIndex(), faceType, 0 /*TODO*/); glyph != nullptr)
        {
            baseTextWidth += (options.margin.x + glyph->advance) * options.scale.x;
            baseTextCount++;
        }

        current += indexCode.GetSize();
    }

    // ルビ文字の幅を算出
    current++;
    while (string[current] != ICF::Code::RubyEnd)
    {
        const auto indexCode = string.GetIndexCode(current);

        // 途中でルビの終端以外の制御符号が見つかったら失敗
        if (!indexCode.IsValid())
        {
            return offset;
        }

        // ルビ文字の幅を加算
        if (const auto *glyph = resource.GetGlyph(indexCode.GetIndex(), ICF::FaceType::Ruby, 0 /*TODO*/); glyph != nullptr)
        {
            rubyTextWidth += glyph->advance * options.scale.x;
        }

        current += indexCode.GetSize();
    }

    return current++;
}
}    // namespace MGL::Font

// vim: et ts=4 sw=4 sts=4
