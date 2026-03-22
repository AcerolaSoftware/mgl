// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_macos_view_controller.h
 *  \brief      MGL macOS用ビューコントローラ
 *  \date       Since: February 11, 2021. 23:45:22 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_MACOS_VIEW_CONTROLLER_H_1613054722
#define INCGUARD_MGL_MACOS_VIEW_CONTROLLER_H_1613054722

#include <mgl/mgl_environment.h>
#if defined(MGL_TARGET_MACOS)

#import <Cocoa/Cocoa.h>

//! MGL macOS用ビューコントローラ
@interface MGLmacOSViewController : NSViewController
@property(class, nullable, readonly) NSWindow *mainWindow;
@end

#endif  // MGL_TARGET_MACOS
#endif	// INCGUARD_MGL_MACOS_VIEW_CONTROLLER_H_1613054722

// vim: et ts=4 sw=4 sts=4
