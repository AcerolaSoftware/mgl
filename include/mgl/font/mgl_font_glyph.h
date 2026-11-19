// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_glyph.h
 *  \brief      MGL フォントグリフ
 *  \date       Since: August 2, 2026. 0:05:22 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_GLYPH_H_1785596722
#define INCGUARD_MGL_FONT_GLYPH_H_1785596722

#include <mgl/render/mgl_texture_with_bounds.h>

namespace MGL::Font
{
//! グリフ情報
struct Glyph
{
    char32_t code{0};                     //!< 文字コード（UTF-32）
    Vector2 size;                         //!< サイズ（幅と高さ）
    float advance{0.0f};                  //!< 送り幅
    Vector2 bearing;                      //!< ベアリング
    Render::TextureWithBounds texture;    //!< 表示するテクスチャ
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_GLYPH_H_1785596722

// vim: et ts=4 sw=4 sts=4
