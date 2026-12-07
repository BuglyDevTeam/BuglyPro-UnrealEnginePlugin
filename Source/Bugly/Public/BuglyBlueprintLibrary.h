// Copyright Tencent, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Templates/SharedPointer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BuglyBlueprintLibrary.generated.h"

UCLASS()
class BUGLY_API UBuglyBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	/** 
	 *  InAppVersion: App版本号
	 *  InChannel: 渠道
	*/
	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void StartWithAppInfo(const FString& InAppId, const FString& InAppKey, const FString& InAppVersion, const FString& InChannel);

	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void SetAppVersion(const FString& InAppVersion);

	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void SetUserId(const FString& InUserId);
    
    UFUNCTION(BlueprintCallable, Category = "Bugly")
    static void SetDeviceId(const FString& InDeviceId);
    
    UFUNCTION(BlueprintCallable, Category = "Bugly")
    static void SetUserValueForKey(const FString& InValue, const FString& InKey);

	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void ReportException(const int32 Category, const FString& Name, const FString& Reason,
		const FString& CallStack, const FString& Info, const bool Terminate);

	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void SetTag(const int32 InTag);

	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void SetScene(const FString& InScene);
    
    UFUNCTION(BlueprintCallable, Category = "Bugly")
    static void SetAddtionalAttachments(const TArray<FString>& PathArray);

	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void SetEnableReportErrorLog(const bool bEnable);

	/**
	 * @brief 设置是否上报错误日志
	 * @param bEnable 是否上报
	 * @param reportCategorys 需要上报的错误类型白名单
	 */
	UFUNCTION(BlueprintCallable, Category = "Bugly")
	static void SetEnableReportErrorLog2(const bool bEnable, const TArray<FString>& reportCategorys);
    
    /**
     * @brief 设置是否上报错误日志
     * @param bEnable 是否上报
     * @param reportCategorys 需要上报的错误类型白名单
     * @param bridgeLevel 自动将UE_LOG桥接到Bugly日志的日志等级，类型是ELogVerbosity::Type，设置后，会自动将UE_LOG桥接到Bugly日志，在发生crash时会自动上传这些日志
     *                    如果不需要将UE_LOG桥接到Bugly日志，则使用SetEnableReportErrorLog2
     */
    UFUNCTION(BlueprintCallable, Category = "Bugly")
    static void SetEnableReportErrorLog3(const bool bEnable, const TArray<FString>& reportCategorys, int bridgeLevel);
};
