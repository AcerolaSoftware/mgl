// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_i_renderer.h
 *  \brief      MGL フォントレンダラインターフェース
 *  \date       Since: August 2, 2026. 0:08:12 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_I_RENDERER_H_1785596892
#define INCGUARD_MGL_FONT_I_RENDERER_H_1785596892

#include <mgl/font/mgl_font_i_resource.h>
#include <mgl/font/mgl_font_options.h>
#include <mgl/icf/mgl_icf_string.h>
#include <mgl/text/mgl_text_format.h>

namespace MGL::Font
{
//! フォントレンダラのインターフェース
class IRenderer
{
public:
    virtual ~IRenderer() noexcept = default;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief          文字の表示
     *  \param[in,out]  options     表示オプション
     *  \param[in]      resource    フォントリソース
     *  \param[in]      text        表示する文字列
     *  \param[in]      formatArgs  フォーマット引数
     *  \retval         true        文字列を最後まで表示した
     *  \retval         false       文字列の表示を途中で中断した
     */
    /* ------------------------------------------------------------------------- */
    virtual bool Print(
        Options &options,
        const IResource &resource,
        const char *text,
        const Text::FormatArgs &formatArgs) noexcept = 0;

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief          ICF文字列を表示
     *  \param[in,out]  options         表示オプション
     *  \param[in]      resource        フォントリソース
     *  \param[in]      string          表示するICF文字列
     *  \param[in]      formatArgs      フォーマット引数
     *  \retval         true            文字列を最後まで表示した
     *  \retval         false           文字列の表示を途中で中断した
     */
    /* ------------------------------------------------------------------------- */
    virtual bool Print(
        Options &options,
        const IResource &resource,
        const ICF::StringView &string,
        const Text::FormatArgs &formatArgs) noexcept = 0;
};

}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_I_RENDERER_H_1785596892

// vim: et ts=4 sw=4 sts=4
