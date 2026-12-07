// Copyright Tencent, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

#include "IBugly.h"

class FBuglyUELogHook;
class BUGLY_API FBuglyModule : public IModuleInterface
{
public:

	/**
	 * Singleton-like access to this module's interface.  This is just for convenience!
	 * Beware of calling this during the shutdown phase, though.  Your module might have been unloaded already.
	 *
	 * @return Returns singleton instance, loading the module on demand if needed
	 */
	static inline FBuglyModule& Get()
	{
		return FModuleManager::LoadModuleChecked<FBuglyModule>("Bugly");
	}
    
    static inline FBuglyModule* GetPtr()
    {
        return FModuleManager::GetModulePtr<FBuglyModule>("Bugly");
    }

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

    TSharedPtr<IBugly> GetBugly();

	void BuglyEnableReportErrorLog(const bool bEnable);

	/**
	 * @brief 设置是否上报错误日志
	 * @param bEnable 是否上报
	 * @param reportCategorys 需要上报的错误类型白名单
     * @param bridgeLevel 需要桥接的日志等级
	 */
	void BuglyEnableReportErrorLog(const bool bEnable, const TArray<FString>& reportCategorys,
                                   ELogVerbosity::Type bridgeLevel = ELogVerbosity::Type::NoLogging);
private:
    TSharedPtr<IBugly> Bugly = nullptr;
	TSharedPtr<FBuglyUELogHook> BuglyUELogHooker = nullptr;
};
