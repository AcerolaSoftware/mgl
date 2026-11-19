// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_default_renderer.h
 *  \brief      MGL デフォルトのフォントレンダラ
 *  \date       Since: August 4, 2026. 23:31:37 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_DEFAULT_RENDERER_H_1785853897
#define INCGUARD_MGL_FONT_DEFAULT_RENDERER_H_1785853897

#include <mgl/font/mgl_font_i_renderer.h>
#include <mgl/font/mgl_font_types.h>
#include <mgl/render/mgl_renderer_2d.h>

namespace MGL::Font
{
//! デフォルトのフォントレンダラ
class DefaultRenderer : public IRenderer
{
public:
    bool Print(
        Options &options,
        const IResource &resource,
        const char *text,
        const Text::FormatArgs &formatArgs) noexcept override;

    bool Print(
        Options &options,
        const IResource &resource,
        const ICF::StringView &string,
        const Text::FormatArgs &formatArgs) noexcept override;

private:
    // 表示用パラメータの構造体
    struct Work
    {
        Render::Renderer2D &renderer;                     // 2Dレンダラ
        Render::DrawOption2D drawOption;                  // 2Dレンダラの描画オプション
        Vector2 position;                                 // 表示位置
        ICF::FaceType faceType{ICF::FaceType::Normal};    // 書体
        int32_t remainCount{-1};                          // 残り表示数

        // コンストラクタ
        explicit constexpr Work(Render::Renderer2D &renderer_) noexcept
            : renderer(renderer_)
        {
        }
    };

    static size_t PrintLine(
        const IResource &resource,
        Work &work,
        const Options &options,
        const ICF::StringView &string,
        size_t stringOffset) noexcept;

    static size_t PrintRuby(
        const IResource &resource,
        Work &work,
        const Options &options,
        const ICF::StringView &string,
        size_t offset) noexcept;

    static float GetLineWidth(
        const IResource &resource,
        const Work &work,
        const Options &options,
        const ICF::StringView &string,
        size_t offset) noexcept;

    static size_t GetRubyWidth(
        float &baseTextWidth,
        float &rubyTextWidth,
        uint32_t &baseTextCount,
        const IResource &resource,
        const ICF::StringView &string,
        size_t offset,
        ICF::FaceType faceType,
        const Options &options) noexcept;
};
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_DEFAULT_RENDERER_H_1785853897

// vim: et ts=4 sw=4 sts=4
