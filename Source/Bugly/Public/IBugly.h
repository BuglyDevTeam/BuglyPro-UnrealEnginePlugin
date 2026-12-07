// Copyright Tencent, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

class BUGLY_API IBugly
{
public:
    IBugly() {};
    virtual ~IBugly() {};

    virtual void StartWithAppInfo(const FString& InAppId, const FString& InAppKey, const FString& InAppVersion, const FString& InChannel){}
    
    virtual void UpdateAppVersion(const FString& InAppVersion){}
    virtual void UpdateUserIdentifier(const FString& UserID){}
    virtual void UpdateDeviceIdentifier(const FString& DeviceID){}
    
    virtual void SetUserValueForKey(const FString& Value, const FString& Key){}
    
    virtual void ReportException(const uint64 Category, const FString& Name, const FString& Reason,
                                 const TArray<FString>& CallStack, const TMultiMap<FString, FString>& Info,
                                 const bool Terminate){}
    
    virtual void SetTag(const uint64 Tag){}
    virtual void SetScene(const FString& Scene){}
    virtual void SetAddtionalAttachments(const TArray<FString>& PathArray){}

    virtual void Log(int32_t level, const FString& tag, const FString& msg){}
};
