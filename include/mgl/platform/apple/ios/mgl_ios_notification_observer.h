// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_ios_notification_observer.h
 *  \brief      MGL iOS用システム通知受信クラス
 *  \date       Since: February 18, 2021. 4:04:47 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#ifndef INCGUARD_MGL_IOS_NOTIFICATION_OBSERVER_H_1613588687
#define INCGUARD_MGL_IOS_NOTIFICATION_OBSERVER_H_1613588687

#import <mgl/mgl_environment.h>
#if defined(MGL_TARGET_IOS)

#import <Foundation/Foundation.h>

@interface MGLiOSNotificationObserver : NSObject

- (id)init;

@end

#endif  // MGL_TARGET_IOS
#endif	// INCGUARD_MGL_IOS_NOTIFICATION_OBSERVER_H_1613588687

// vim: et ts=4 sw=4 sts=4
