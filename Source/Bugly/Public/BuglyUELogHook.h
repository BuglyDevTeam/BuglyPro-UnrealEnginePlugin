/**
**********************************************************************************************************************************************************************************************************************************
* @file:	BuglyUELogHook.h
* @author:	hodxiang
* @date:	2025年04月07日 20:20:38 星期一
* @brief:	UE 日志钩子
**********************************************************************************************************************************************************************************************************************************
**/
#pragma once

// #include "CoreTypes.h"
// #include "Misc/OutputDevice.h"
// #include "Misc/CString.h"
#include "CoreMinimal.h"

class FBuglyUELogHook : public FOutputDevice
{
public:
    FBuglyUELogHook();
    FBuglyUELogHook(const TArray<FString>& Categorys, ELogVerbosity::Type level);
    virtual ~FBuglyUELogHook();

protected:
    virtual void Serialize(const TCHAR* Message, ELogVerbosity::Type Verbosity, const class FName& Category) override;

private:
    TArray<FString> reportCategories;
    ELogVerbosity::Type bridgeLevel{ELogVerbosity::Type::NoLogging};
};
