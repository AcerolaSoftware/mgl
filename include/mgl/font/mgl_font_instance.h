// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_font_instance.h
 *  \brief      MGL フォントのインスタンス
 *  \date       Since: September 5, 2026. 17:18:55 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_FONT_INSTANCE_H_1788596335
#define INCGUARD_MGL_FONT_INSTANCE_H_1788596335

#include <mgl/common/mgl_unique_ptr.h>
#include <mgl/font/mgl_font_i_renderer.h>
#include <mgl/font/mgl_font_i_resource.h>

namespace MGL::Font
{
//! フォントのインスタンス
struct Instance
{
    UniquePtr<IResource> resource;  //!< フォントリソース
    UniquePtr<IRenderer> renderer;  //!< フォントレンダラ
};

//! フォントのインスタンスの共有ポインタ
using SharedInstancePtr = std::shared_ptr<Instance>;
}    // namespace MGL::Font

#endif    // INCGUARD_MGL_FONT_INSTANCE_H_1788596335

// vim: et ts=4 sw=4 sts=4
