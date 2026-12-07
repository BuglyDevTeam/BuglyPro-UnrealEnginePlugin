// Copyright Tencent, Inc. All Rights Reserved.

#include "BuglyModule.h"

#include "Misc/ConfigCacheIni.h"

#include "BuglyDefines.h"
#if PLATFORM_ANDROID
#include "Android/AndroidBugly.h"
#elif PLATFORM_IOS
#include "IOS/IOSBugly.h"
#endif
#include "Misc/FileHelper.h"
#include "BuglyUELogHook.h"

DEFINE_LOG_CATEGORY(LogBugly)

#define LOCTEXT_NAMESPACE "FBuglyModule"

#if UE_BUILD_DEBUG
void WriteTextToFile(const FString& Text, const FString& FilePath)
{
    TArray<uint8> Data;
        const TCHAR* CharArray = *Text;
        int32 Size = FCString::Strlen(CharArray);
        for (int32 i = 0; i < Size; ++i)
        {
            Data.Add(CharArray[i]);
        }

        // 获取Documents目录的路径
        FString DocumentsPath = FPaths::ProjectDir() + "Documents/";

        // 将TArray<uint8>写入文件
        FFileHelper::SaveArrayToFile(Data, *(DocumentsPath + FilePath));
}

void WriteTextToSDCard(const FString& Text, const FString& FilePath)
{
    TArray<uint8> Data;
        const TCHAR* CharArray = *Text;
        int32 Size = FCString::Strlen(CharArray);
        for (int32 i = 0; i < Size; ++i)
        {
            Data.Add(CharArray[i]);
        }

        // 获取Documents目录的路径
        FString DocumentsPath = "/sdcard/";

        // 将TArray<uint8>写入文件
        FFileHelper::SaveArrayToFile(Data, *(DocumentsPath + FilePath));
}
#endif //UE_BUILD_DEBUG

void FBuglyModule::StartupModule()
{
	FString BuglyAppId;
    FString BuglyAppKey;

#if PLATFORM_ANDROID
	GConfig->GetString(TEXT("/Script/BuglyEditor.BuglySettings"), TEXT("AndroidAppID"), BuglyAppId, GGameIni);
    GConfig->GetString(TEXT("/Script/BuglyEditor.BuglySettings"), TEXT("AndroidAppKey"), BuglyAppKey, GGameIni);
	Bugly = MakeShared<FAndroidBugly>();
#elif PLATFORM_IOS
    GConfig->GetString(TEXT("/Script/BuglyEditor.BuglySettings"), TEXT("IOSAppID"), BuglyAppId, GGameIni);
    GConfig->GetString(TEXT("/Script/BuglyEditor.BuglySettings"), TEXT("IOSAppKey"), BuglyAppKey, GGameIni);
	Bugly = MakeShared<FIOSBugly>();
#else
	Bugly = nullptr;
#endif
    
    FString BuglyAppVersion;
    GConfig->GetString(TEXT("/Script/BuglyEditor.BuglySettings"), TEXT("BuglyAppVersion"), BuglyAppVersion, GGameIni);

    bool BuglyAutoInit = false;
    GConfig->GetBool(TEXT("/Script/BuglyEditor.BuglySettings"), TEXT("BuglyAutoInit"), BuglyAutoInit, GGameIni);
    UE_LOG(LogTemp, Display, TEXT("Bugly, on StartupModule, BuglyAutoInit:%d"), BuglyAutoInit);
    if (!BuglyAutoInit) {
        return ;
    }

	if (Bugly)
	{
        Bugly->StartWithAppInfo(BuglyAppId, BuglyAppKey, BuglyAppVersion, TEXT(""));
        Bugly->UpdateAppVersion(BuglyAppVersion);
	}

    bool bBuglyEnableReportErrorLog = false;
    if (Bugly) {
        GConfig->GetBool(TEXT("/Script/BuglyEditor.BuglySettings"), TEXT("BuglyReportErrorLog"), bBuglyEnableReportErrorLog, GGameIni);
        BuglyEnableReportErrorLog(bBuglyEnableReportErrorLog);
    }

    UE_LOG(LogTemp, Display, TEXT("Bugly, On FBuglyModule::StartupModule(), appid:%s, appkey:%s, app_version:%s, report_error_log:%d"), 
                            *BuglyAppId, *BuglyAppKey, *BuglyAppVersion, bBuglyEnableReportErrorLog);

#if UE_BUILD_DEBUG
    FString Text = "Hello, world!";
    FString FilePath = "Output.txt";
    WriteTextToFile(Text, FilePath);
    FString DocumentsPath = FPaths::ProjectDir() + "Documents/" + FilePath;

#if PLATFORM_ANDROID
    WriteTextToSDCard(Text, FilePath);
    FString AbsoluteFilePath = "/sdcard/" + FilePath;
#elif PLATFORM_IOS
    NSString *applicationSupportDir = [NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES) lastObject];
    FString APPSupportPath = FString(applicationSupportDir.UTF8String);

    FString AbsoluteFilePath = APPSupportPath + "/BuglyUEDemo1/Documents/" + FilePath;
#else
    FString AbsoluteFilePath = FPaths::ConvertRelativePathToFull(FPaths::Combine(*DocumentsPath, *FilePath));
#endif

    TArray<FString> FileArray;
    FileArray.Add(AbsoluteFilePath);
    if (Bugly) {
        Bugly->SetAddtionalAttachments(FileArray);
        TArray<FString> Strings = { "Hello", "World", "!" };
        TMultiMap<FString, FString> Info = { { "Name", "John" }, { "Age", "30" } };
        Bugly->ReportException(3,"test","testReason", Strings, Info, false);
    }
#endif //UE_BUILD_DEBUG

}

void FBuglyModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

void FBuglyModule::BuglyEnableReportErrorLog(const bool bEnable) {
    UE_LOG(LogTemp, Log, TEXT("Bugly, on BuglyEnableReportErrorLog, bEnable:%d, Bugly:%llu"), bEnable, (uintptr_t)Bugly.Get());
    if (bEnable && Bugly) {
        BuglyUELogHooker = MakeShared<FBuglyUELogHook>();
    } else {
        BuglyUELogHooker = nullptr;
    }
}

void FBuglyModule::BuglyEnableReportErrorLog(const bool bEnable, const TArray<FString>& reportCategorys,
                                             ELogVerbosity::Type bridgeLevel) {
    UE_LOG(LogTemp, Log, TEXT("Bugly, on BuglyEnableReportErrorLog, bEnable:%d, Bugly:%llu, reportCategorys:%d, bridgeLevel:%d"), bEnable, (uintptr_t)Bugly.Get(), reportCategorys.Num(), (int)bridgeLevel);
    if (bEnable && Bugly) {
        BuglyUELogHooker = MakeShared<FBuglyUELogHook>(reportCategorys, bridgeLevel);
    } else {
        BuglyUELogHooker = nullptr;
    }
}

TSharedPtr<IBugly> FBuglyModule::GetBugly()
{
	return Bugly;
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FBuglyModule, Bugly)
