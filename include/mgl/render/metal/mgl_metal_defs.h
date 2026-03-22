// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_metal_defs.h
 *  \brief      MGL Metalレンダラ用定義
 *  \date       Since: March 18, 2021. 15:09:38 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_METAL_DEFS_H_1616047778
#define INCGUARD_MGL_METAL_DEFS_H_1616047778

#include <mgl/render/mgl_render_types.h>

namespace MGL::Render::Metal
{
//! Metal用のエンジンタイプを表す値
constexpr RendererType kRendererTypeMetal = MakeRendererType("MGL-Metal");
}   // namespace MGL::Render::Metal

#endif	// INCGUARD_MGL_METAL_DEFS_H_1616047778

// vim: et ts=4 sw=4 sts=4
