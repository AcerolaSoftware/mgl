// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_tvos_notification_observer.h
 *  \brief      MGL tvOS用システム通知クラス
 *  \date       Since: February 27, 2021. 15:57:49 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_TVOS_NOTIFICATION_OBSERVER_H_1614409069
#define INCGUARD_MGL_TVOS_NOTIFICATION_OBSERVER_H_1614409069

#import <mgl/mgl_environment.h>
#if defined(MGL_TARGET_TVOS)

#import <Foundation/Foundation.h>

@interface MGLtvOSNotificationObserver : NSObject

- (id)init;

@end

#endif  // MGL_TARGET_TVOS

#endif	// INCGUARD_MGL_TVOS_NOTIFICATION_OBSERVER_H_1614409069

// vim: et ts=4 sw=4 sts=4
