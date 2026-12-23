// SPDX-License-Identifier: Zlib
/* ------------------------------------------------------------------------- */
/*!
 *  \file       mgl_ios_notification_observer.mm
 *  \brief      MGL iOS用システム通知受信クラス
 *  \date       Since: February 18, 2021. 4:04:23 JST.
 *  \author     Acerola
 */
/* ------------------------------------------------------------------------- */

#import <mgl/platform/apple/ios/mgl_ios_notification_observer.h>
#if defined(MGL_TARGET_IOS)

#import <mgl/event/mgl_event.h>
#import <AVFoundation/AVFoundation.h>
#import <UIKit/UIKit.h>

@implementation MGLiOSNotificationObserver

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      初期化処理
 */
/* ------------------------------------------------------------------------- */
- (id)init
{
    self = [super init];
    
    NSNotificationCenter *notificationCenter = [NSNotificationCenter defaultCenter];
        
    // iOS 27以降
    if (@available(iOS 27.0, *))
    {
        // オーディオセッションの停止
        [notificationCenter addObserver:self
                               selector:@selector(audioSessionDidBecomeInactiveObserver:)
                                   name:AVAudioSessionDidBecomeInactiveNotification
                                 object:nil];

        // オーディオセッションの再開
        [notificationCenter addObserver:self
                               selector:@selector(audioSessionResumptionRecommendationObserver:)
                                   name:AVAudioSessionResumptionRecommendationNotification
                                 object:nil];
    }
    // iOS 26以前
    else
    {
        // オーディオセッションの停止と再開
        [notificationCenter addObserver:self
                               selector:@selector(audioSessionInterruptionObserver:)
                                   name:AVAudioSessionInterruptionNotification
                                 object:nil];
    }
    
    // アプリケーションの中断コールバック
    [notificationCenter addObserver:self
                           selector:@selector(applicationWillResignActiveObserver:)
                               name:UIApplicationWillResignActiveNotification
                             object:nil];
    return self;
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      オーディオの中断と再開（iOS 26以前）
 */
/* ------------------------------------------------------------------------- */
- (void)audioSessionInterruptionObserver:(NSNotification *)notification
{
    NSNumber *interruptType = [notification.userInfo objectForKey:AVAudioSessionInterruptionTypeKey];
    
    // 中断
    if ([interruptType unsignedIntegerValue] == AVAudioSessionInterruptionTypeBegan)
    {
        MGL::Event::Notify(MGL::Event::NotifyType::AudioSuspend);
    }
    // 再開
    else if ([interruptType unsignedIntegerValue] == AVAudioSessionInterruptionTypeEnded)
    {
        MGL::Event::Notify(MGL::Event::NotifyType::AudioResume);
    }
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      オーディオの中断（iOS 27以降）
 */
/* ------------------------------------------------------------------------- */
- (void)audioSessionDidBecomeInactiveObserver:(NSNotification *)notification
{
    if (@available(iOS 27.0, *))
    {
        AVAudioSessionDeactivationContext *context = notification.userInfo[AVAudioSessionDeactivationContextKey];
        
        if (context.source == AVAudioSessionDeactivationSourceSystem)
        {
            MGL::Event::Notify(MGL::Event::NotifyType::AudioSuspend);
        }
    }
}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      オーディオの再開（iOS 27以降）
 */
/* ------------------------------------------------------------------------- */
- (void)audioSessionResumptionRecommendationObserver:(NSNotification *)notification
{
#if 0
    // Note:
    //  もし通知されたrecommendationを参照して再開の可否を判別するなら次のようにする。
    //  MGLはゲーム用途特化のライブラリなので、セッションカテゴリをAmbientにしつつ常に再開で問題ないという想定。
    if (@available(iOS 27.0, *))
    {
        AVAudioSessionResumptionContext *context = notification.userInfo[AVAudioSessionResumptionContextKey];
        if (context.recommendation == AVAudioSessionResumptionRecommendationShouldResume)
        {
            MGL::Event::Notify(MGL::Event::NotifyType::AudioResume);
        }
    }
#else
    MGL::Event::Notify(MGL::Event::NotifyType::AudioResume);
#endif

}

/* ------------------------------------------------------------------------- */
/*!
 *  \brief      アプリケーションの中断
 */
/* ------------------------------------------------------------------------- */
- (void)applicationWillResignActiveObserver:(NSNotification *)notification
{
    MGL::Event::Notify(MGL::Event::NotifyType::AppSuspend);
}

@end

#endif // MGL_TARGET_IOS

// vim: et ts=4 sw=4 sts=4
