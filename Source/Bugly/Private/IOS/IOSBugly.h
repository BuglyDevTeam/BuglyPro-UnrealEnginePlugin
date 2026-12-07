// Copyright Tencent, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "IBugly.h"

class FIOSBugly : public IBugly
{
public:
    virtual ~FIOSBugly() {}

    void StartWithAppInfo(const FString& InAppId, const FString& InAppKey, const FString& InAppVersion, const FString& InChannel) override;
    
    void UpdateAppVersion(const FString& InAppVersion) override;
    void UpdateUserIdentifier(const FString& UserID) override;
    void UpdateDeviceIdentifier(const FString& DeviceID) override;
    
    void SetUserValueForKey(const FString& Value, const FString& Key) override;
    
    void ReportException(const uint64 Category, const FString& Name, const FString& Reason,
                         const TArray<FString>& CallStack, const TMultiMap<FString, FString>& Info,
                         const bool Terminate) override;
    
    void SetTag(const uint64 Tag) override;
    void SetScene(const FString& Scene) override;
    void SetAddtionalAttachments(const TArray<FString>& PathArray) override;

    void Log(int32_t level, const FString& tag, const FString& msg) override;
};
