// Copyright Tencent, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BuglySettings.generated.h"

/**
 * 
 */
UCLASS(config = Game, defaultconfig)
class BUGLYEDITOR_API UBuglySettings : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, config, meta=(ToolTip="是否根据DefaultGame.ini自动初始化Bugly。如果为True,则需要在DefaultGame.ini中包含下面的iOS和Android的appId和appKey"))
	bool BuglyAutoInit;

	UPROPERTY(EditAnywhere, config)
	FString BuglyAppVersion;

	UPROPERTY(EditAnywhere, config, meta=(ToolTip="是否上报UE_LOG中的Error日志"))
	bool BuglyReportErrorLog;

	UPROPERTY(EditAnywhere, config, Category = "Android")
	FString AndroidAppID;
	
	UPROPERTY(EditAnywhere, config, Category = "Android")
	FString AndroidAppKey;

	UPROPERTY(EditAnywhere, config, Category = "IOS")
	FString IOSAppID;

	UPROPERTY(EditAnywhere, config, Category = "IOS")
	FString IOSAppKey;
};
