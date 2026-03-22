// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_macos_keycode.h
 *  \brief      MGL macOS用キーコード変換
 *  \date       Since: December 27, 2020. 18:55:16 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_MACOS_KEYCODE_H_1609062916
#define INCGUARD_MGL_MACOS_KEYCODE_H_1609062916

#include <mgl/mgl_environment.h>
#if defined(MGL_TARGET_MACOS)

#include <mgl/input/keyboard/mgl_keyboard_keycode.h>

namespace MGL::Platform::MacOS
{
MGL::Input::Keycode ConvertKeycode(unsigned short macosKeycode);
}   // namespace MGL::Platform::MacOS

#endif  // MGL_TARGET_MACOS
#endif	// INCGUARD_MGL_MACOS_KEYCODE_H_1609062916

// vim: et ts=4 sw=4 sts=4
