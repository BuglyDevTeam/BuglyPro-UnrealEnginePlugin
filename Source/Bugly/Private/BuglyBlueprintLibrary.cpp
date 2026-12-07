// Copyright Tencent, Inc. All Rights Reserved.

#include "BuglyBlueprintLibrary.h"

#include "BuglyModule.h"


void UBuglyBlueprintLibrary::StartWithAppInfo(const FString& InAppId, const FString& InAppKey, const FString& InAppVersion, const FString& InChannel)
{
    FBuglyModule::Get().GetBugly()->StartWithAppInfo(InAppId, InAppKey, InAppVersion, InChannel);
}

void UBuglyBlueprintLibrary::SetAppVersion(const FString& InAppVersion)
{
    FBuglyModule::Get().GetBugly()->UpdateAppVersion(InAppVersion);
}

void UBuglyBlueprintLibrary::SetUserId(const FString& InUserId)
{
    FBuglyModule::Get().GetBugly()->UpdateUserIdentifier(InUserId);
}

void UBuglyBlueprintLibrary::SetDeviceId(const FString& InDeviceId)
{
    FBuglyModule::Get().GetBugly()->UpdateDeviceIdentifier(InDeviceId);
}

void UBuglyBlueprintLibrary::SetUserValueForKey(const FString& InValue, const FString& InKey)
{
    FBuglyModule::Get().GetBugly()->SetUserValueForKey(InValue, InKey);
}

void UBuglyBlueprintLibrary::ReportException(const int32 Category, const FString& Name, const FString& Reason,
    const FString& CallStack, const FString& Info, const bool Terminate)
{
    FBuglyModule::Get().GetBugly()->ReportException(Category, Name, Reason, {CallStack}, {{"Key", Info}}, Terminate);
}

void UBuglyBlueprintLibrary::SetTag(const int32 InTag)
{
    FBuglyModule::Get().GetBugly()->SetTag(InTag);
}

void UBuglyBlueprintLibrary::SetScene(const FString& InScene)
{
    FBuglyModule::Get().GetBugly()->SetScene(InScene);
}

void UBuglyBlueprintLibrary::SetAddtionalAttachments(const TArray<FString>& PathArray)
{
    FBuglyModule::Get().GetBugly()->SetAddtionalAttachments(PathArray);
}

void UBuglyBlueprintLibrary::SetEnableReportErrorLog(const bool bEnable)
{
    FBuglyModule::Get().BuglyEnableReportErrorLog(bEnable);
}

void UBuglyBlueprintLibrary::SetEnableReportErrorLog2(const bool bEnable, const TArray<FString>& reportCategorys)
{
    FBuglyModule::Get().BuglyEnableReportErrorLog(bEnable, reportCategorys);
}

void UBuglyBlueprintLibrary::SetEnableReportErrorLog3(const bool bEnable, const TArray<FString>& reportCategorys, int bridgeLevel)
{
    FBuglyModule::Get().BuglyEnableReportErrorLog(bEnable, reportCategorys, (ELogVerbosity::Type)bridgeLevel);
}
