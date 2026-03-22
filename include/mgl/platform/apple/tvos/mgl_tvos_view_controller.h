// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_tvos_view_controller.h
 *  \brief      MGL tvOS用ビューコントローラ
 *  \date       Since: February 27, 2021. 12:14:31 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_TVOS_VIEW_CONTROLLER_H_1614395671
#define INCGUARD_MGL_TVOS_VIEW_CONTROLLER_H_1614395671

#include <mgl/mgl_environment.h>
#if defined(MGL_TARGET_TVOS)

#import <UIKit/UIKit.h>
#import <GameController/GameController.h>

@interface MGLtvOSViewController : GCEventViewController
@end

#endif  // MGL_TARGET_IOS


#endif	// INCGUARD_MGL_TVOS_VIEW_CONTROLLER_H_1614395671

// vim: et ts=4 sw=4 sts=4
