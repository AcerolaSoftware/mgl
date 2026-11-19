// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_register.h
 *  \brief      MLG フォント登録
 *  \date       Since: September 6, 2026. 22:52:05 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_REGISTER_H_1788702725
#define INCGUARD_MGL_FONT_REGISTER_H_1788702725

#include <mgl/common/mgl_unique_ptr.h>
#include <mgl/font/mgl_font_default_renderer.h>
#include <mgl/font/mgl_font_i_resource.h>
#include <mgl/font/mgl_font_types.h>

namespace MGL::Font
{
bool Register(
    FontKey key,
    UniquePtr<IResource> &resource,
    UniquePtr<IRenderer> &renderer) noexcept;

bool Unregister(FontKey key) noexcept;

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントの登録（デフォルトレンダラ使用）
 *  \tparam     FontResourceClass   フォントリソースクラス
 *  \param[in]  key                 フォントキー
 *  \param[in]  args                フォントリソースクラスのコンストラクタに渡す引数
 *  \return     登録されたインスタンスの共有ポインタ。失敗した場合は無効なポインタ。
 */
/* ------------------------------------------------------------------------- */
template <class FontResourceClass, class... Args>
bool Register(FontKey key, Args... args) noexcept
{
    return Register(
        key,
        UniquePtr<FontResourceClass>::Make(args...),
        UniquePtr<DefaultRenderer>::Make());
}

}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_REGISTER_H_1788702725

// vim: et ts=4 sw=4 sts=4
