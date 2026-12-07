// Copyright Tencent, Inc. All Rights Reserved.
#import <Foundation/Foundation.h>
#include "IOSBugly.h"

#include "BuglyDefines.h"
#include "BuglyModule.h"

#include <chrono>
#import <BuglyPro/Bugly.h>
#import <BuglyPro/BuglyConfig.h>
#import <BuglyPro/BuglyLaunchMonitorPlugin.h>
#import <BuglyPro/BuglyLogger.h>

@interface BuglyDelegateObj : NSObject<BuglyDelegate>
+ (instancetype) GetInstance;
@end

@implementation BuglyDelegateObj

+ (instancetype) GetInstance {
    static BuglyDelegateObj* s_instance = nil;
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        s_instance = [[BuglyDelegateObj alloc] init];
    });
    return s_instance;
}

- (NSString * __nullable)attachmentForException:(NSException * __nullable)exception {
    [[BuglyLogger defaultLogger] flush];
    return nil;
}
@end

static void async_task(dispatch_block_t block) {
    static dispatch_queue_t s_queue = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        s_queue = dispatch_queue_create("bugly.ue.error.logreport", DISPATCH_QUEUE_SERIAL);
    });
    
    if (s_queue == nil || block == nil) {
        return;
    }
    
    dispatch_async(s_queue, block);
}

static void logger_func(RMLoggerLevel level, const char *log) {
    NSLog(@"%s", log);
}

void FIOSBugly::StartWithAppInfo(const FString& InAppId, const FString& InAppKey, const FString& InAppVersion, const FString& InChannel)
{
    NSString* appID = [NSString stringWithFString:InAppId];
    NSString* appKey = [NSString stringWithFString:InAppKey];
    NSString* appVersion = [NSString stringWithFString:InAppVersion];
    NSString* appChannel = [NSString stringWithFString:InChannel];
    [Bugly registerLogCallback:logger_func];

    NSLog(@"FIOSBugly::StartWitchAppInfo, appID:%@, appKey:%@, appVersion:%@, appChannel:%@", appID, appKey, appVersion, appChannel);
    BuglyConfig *config = [[BuglyConfig alloc] initWithAppId:appID appKey:appKey];
    config.appVersion = appVersion;
    config.channel = appChannel;
    config.delegate = [BuglyDelegateObj GetInstance];
#if UE_BUILD_DEVELOPMENT
    config.userIdentifier = @"userid";
#endif //UE_BUILD_DEVELOPMENT
    [Bugly startWithConfig:config];
}

void FIOSBugly::UpdateAppVersion(const FString& InAppVersion)
{
    NSString* appVersion = [NSString stringWithFString:InAppVersion];
    [Bugly updateAppVersion:appVersion];
}

void FIOSBugly::UpdateUserIdentifier(const FString& UserID)
{
    NSString* userID = [NSString stringWithFString:UserID];
    [Bugly updateUserIdentifier:userID];
}

void FIOSBugly::UpdateDeviceIdentifier(const FString& DeviceID)
{
    NSString* deviceID = [NSString stringWithFString:DeviceID];
    [Bugly updateDeviceIdentifier:deviceID];
}

void FIOSBugly::SetUserValueForKey(const FString& Value, const FString& Key)
{
    NSString* value = [NSString stringWithFString:Value];
    NSString* key = [NSString stringWithFString:Key];
    [Bugly setUserValue:value forKey:key];
}

void FIOSBugly::ReportException(const uint64 Category, const FString& Name, const FString& Reason,
                                const TArray<FString>& CallStack, const TMultiMap<FString, FString>& Info,
                                const bool Terminate)
{
    NSUInteger category = (NSUInteger)Category;
    NSString* name = [NSString stringWithFString:Name];
    NSString* reason = [NSString stringWithFString:Reason];
    NSMutableArray * callstack = [NSMutableArray new];
    for (const FString& Element : CallStack)
    {
        NSString* stack = [NSString stringWithFString:Element];
        [callstack addObject:stack];
    }
    NSMutableDictionary* info = [NSMutableDictionary dictionary];
    for (auto It = Info.CreateConstIterator(); It; ++It)
    {
        FString Key = It.Key();
        FString Value = It.Value();
        NSString* NSKey = [NSString stringWithUTF8String:TCHAR_TO_UTF8(*Key)];
        NSString* NSValue = [NSString stringWithUTF8String:TCHAR_TO_UTF8(*Value)];
        [info setObject:NSValue forKey:NSKey];
    }
    async_task(^{
        [Bugly reportExceptionWithCategory:category
                                      name:name
                                    reason:reason
                                 callStack:callstack
                                 extraInfo:info
                              terminateApp:false];
    });
}

void FIOSBugly::SetTag(const uint64 Tag)
{
    [Bugly setTag:Tag];
}

void FIOSBugly::SetScene(const FString& Scene)
{
    NSString* scene = [NSString stringWithFString:Scene];
    [Bugly setScene:scene];
}

void FIOSBugly::SetAddtionalAttachments(const TArray<FString>& PathArray)
{
    NSMutableArray * array = [NSMutableArray new];
    for (const FString& Element : PathArray)
    {
        NSString *path = [NSString stringWithUTF8String:TCHAR_TO_UTF8(*Element)];
        [array addObject:path];
    }
    [Bugly setAdditionalAttachmentPaths:array];
}

void FIOSBugly::Log(int32_t level, const FString& tag, const FString& msg) {
    NSString* tagStr = [NSString stringWithFString:tag];
    NSString* msgStr = [NSString stringWithFString:msg];
    if (msgStr == nil) {
        return;
    }
//    const auto now = std::chrono::high_resolution_clock::now();
    [[BuglyLogger defaultLogger] bridgeLog:(BuglyLogLevel)level tag:tagStr file:@"" func:@"" line:0 msg:msgStr];

//    UE_LOG(LogTemp, Log, TEXT("IOSBugly Log cost time:%llu"), std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - now).count());
}
