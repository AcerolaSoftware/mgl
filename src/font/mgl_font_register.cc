// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_register.cc
 *  \brief      MGL フォント登録
 *  \date       Since: September 6, 2026. 22:58:58 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#include <mgl/font/mgl_font_register.h>

#include <mgl/font/mgl_font_storage.h>

namespace MGL::Font
{
/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントの登録
 *  \param[in]  key         フォントキー
 *  \param[in]  resource    フォントリソース
 *  \param[in]  renderer    フォントレンダラ
 *  \return     登録されたインスタンスの共有ポインタ。失敗した場合は無効なポインタ。
 */
/* ------------------------------------------------------------------------- */
bool Register(FontKey key, UniquePtr<IResource> &resource, UniquePtr<IRenderer> &renderer) noexcept
{
    auto &storage = FontStorage::GetInstance();

    return storage.Register(key, resource, renderer);
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      フォントの登録解除
 *  \param[in]  key     フォントキー
 *  \retval     true    成功
 *  \retval     false   失敗
 */
/* ------------------------------------------------------------------------- */
bool Unregister(FontKey key) noexcept
{
    auto &storage = FontStorage::GetInstance();

    return storage.Unregister(key);
}
}    // namespace MGL::Font

// vim: et ts=4 sw=4 sts=4
