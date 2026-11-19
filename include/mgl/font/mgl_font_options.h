// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_options.h
 *  \brief      MGL フォントオプション
 *  \date       Since: August 2, 2026. 0:10:34 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_OPTIONS_H_1785597034
#define INCGUARD_MGL_FONT_OPTIONS_H_1785597034

#include <mgl/common/mgl_color.h>
#include <mgl/render/mgl_draw_option_2d.h>
#include <mgl/render/mgl_render_types.h>

namespace MGL::Font
{
//! フォント描画オプション
struct Options
{
    Vector2 firstPosition;                                                     //!< 初期基準位置
    Alignment::Horizontal horizontalAlignment{Alignment::Horizontal::Left};    //!< 水平方向の配置情報
    Vector2 scale{1.0f, 1.0f};                                                 //!< スケール値
    Color maskColor{kColorWhite};                                              //!< マスクカラー
    Render::SamplerType samplerType{Render::SamplerType::Nearest};             //!< サンプラータイプ
    Vector2 margin;                                                            //!< 字間と行間
    int32_t limitCount{-1};                                                    //!< 表示上限数

    /* ------------------------------------------------------------------------- */
    /*!
     *  \brief      DrawOption2Dクラスに変換するオペレータ
     *  \return     DrawOption2Dクラス
     */
    /* ------------------------------------------------------------------------- */
    constexpr operator Render::DrawOption2D() const noexcept
    {
        Render::DrawOption2D option;
        option.SetScale(scale);
        option.SetMaskColor(maskColor);
        option.SetSamplerType(samplerType);

        return option;
    }
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_OPTIONS_H_1785597034

// vim: et ts=4 sw=4 sts=4
