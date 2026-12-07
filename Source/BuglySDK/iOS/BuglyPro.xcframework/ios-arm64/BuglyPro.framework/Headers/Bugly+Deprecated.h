//
//  Bugly.h
//
//  Version: 2.0(1)
//
//  Copyright (c) 2017年 Tencent. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface Bugly (Deprecated)

/**
 *  获取USER ID
 *
 *  @return USER ID
 */
+ (NSString *)buglyUserIdentifier;

/**
 *  获取设备ID
 *
 *  @return 设备ID
 */
+ (NSString *)buglyDeviceId;

/**
 *  SDK 版本信息
 *
 *  @return SDK版本号
 */
+ (NSString *)sdkVersion;

/**
 *  APP 版本信息
 *
 *  @return SDK版本号
 */
+ (NSString *)appVersion;

/**
 * 用于标识进程唯一启动。在 sdk 初始化时生成
 *
 * @return launchId
 */
+ (nonnull NSString *)launchIdentifier;

/**
 *  更新版本信息
 *
 *  @param version 应用版本信息
 */
+ (void)updateAppVersion:(NSString *)version DEPRECATED_MSG_ATTRIBUTE("useless");

/**
 *  设置关键数据，随崩溃信息上报
 *
 *  @param value KEY
 *  @param key VALUE
 */
+ (void)setUserValue:(NSString *)value forKey:(NSString *)key
DEPRECATED_MSG_ATTRIBUTE("deprecated, use BuglyCrashMonitorPlugin instead");


/**
 *  获取关键数据
 *
 *  @return 关键数据
 */
+ (NSDictionary * _Nullable)allUserValues
DEPRECATED_MSG_ATTRIBUTE("deprecated, use BuglyCrashMonitorPlugin instead");

/**
 *  设置标签
 *
 *  @param tag 标签ID，可在网站生成
 */
+ (void)setTag:(NSUInteger)tag DEPRECATED_MSG_ATTRIBUTE("deprecated");

/**
 *  获取当前设置标签
 *
 *  @return 当前标签ID
 */
+ (NSUInteger)currentTag DEPRECATED_MSG_ATTRIBUTE("deprecated");

/**
 *  上报自定义Objective-C异常
 *
 *  @param exception 异常信息
 */
+ (void)reportException:(NSException *)exception
DEPRECATED_MSG_ATTRIBUTE("deprecated, use BuglyCrashMonitorPlugin instead");

/**
 *  上报错误
 *
 *  @param error 错误信息
 */
+ (void)reportError:(NSError *)error
DEPRECATED_MSG_ATTRIBUTE("deprecated, use BuglyCrashMonitorPlugin instead");

/**
 *    @brief 上报自定义错误
 *
 *    @param category    类型(Cocoa=3,CSharp=4,JS=5,Lua=6)
 *    @param aName       名称
 *    @param aReason     错误原因
 *    @param aStackArray 堆栈
 *    @param info        附加数据
 *    @param terminate   上报后是否退出应用进程
 */
+ (void)reportExceptionWithCategory:(NSUInteger)category
                               name:(NSString *)aName
                             reason:(NSString *)aReason
                          callStack:(NSArray *)aStackArray
                          extraInfo:(NSDictionary *)info
                       terminateApp:(BOOL)terminate
DEPRECATED_MSG_ATTRIBUTE("deprecated, use BuglyCrashMonitorPlugin instead");

/**
 *  App 是否发生了连续闪退
 *  如果 启动SDK 且 5秒内 闪退，且次数达到 3次 则判定为连续闪退
 *
 *  @return 是否连续闪退
 */
+ (BOOL)isAppCrashedOnStartUpExceedTheLimit
DEPRECATED_MSG_ATTRIBUTE("deprecated, use BuglyCrashMonitorPlugin instead");

/**
 *  关闭bugly监控
 */
+ (void)closeCrashReport DEPRECATED_MSG_ATTRIBUTE("deprecated");

/// 关闭bugly所有监控，only for extension
+ (void)closeBuglyMonitor DEPRECATED_MSG_ATTRIBUTE("deprecated");
/**
 * 设置自定义附件的绝对路径的集合。
 * 文件压缩后的大小不大于10M，二次启动时上报。
 */
+ (void)setAdditionalAttachmentPaths:(NSArray<NSString *>*)pathArray
DEPRECATED_MSG_ATTRIBUTE("deprecated, use BuglyCrashMonitorPlugin instead");

@end

NS_ASSUME_NONNULL_END
