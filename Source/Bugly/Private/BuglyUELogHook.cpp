#include "BuglyUELogHook.h"
#include "BuglyModule.h"

FBuglyUELogHook::FBuglyUELogHook() {
    UE_LOG(LogTemp, Log, TEXT("On FBuglyUELogHook()"));
    check(GLog);
    GLog->AddOutputDevice(this);
}

FBuglyUELogHook::FBuglyUELogHook(const TArray<FString>& Categorys, ELogVerbosity::Type level) : reportCategories(Categorys), bridgeLevel(level) {
    UE_LOG(LogTemp, Log, TEXT("On FBuglyUELogHook(), reportCategories:%d, bridgeLevel:%d"), reportCategories.Num(), bridgeLevel);
    check(GLog);
    GLog->AddOutputDevice(this);
}

FBuglyUELogHook::~FBuglyUELogHook() {
    UE_LOG(LogTemp, Log, TEXT("On ~FBuglyUELogHook()"));
    if (GLog != nullptr)
    {
        GLog->RemoveOutputDevice(this);
    }
}

void FBuglyUELogHook::Serialize(const TCHAR* Message, ELogVerbosity::Type Verbosity, const class FName& Category) {
    FBuglyModule* BuglyModulePtr = FBuglyModule::GetPtr();
    if (!BuglyModulePtr) {
        return;
    }
    
    TSharedPtr<IBugly> bugly = BuglyModulePtr->GetBugly();
    if (!bugly) {
        return;
    }

    if (ELogVerbosity::Type::Error == Verbosity && !GIsCriticalError) {
        const FString CategoryStr = Category.ToString();
        if (reportCategories.Num() > 0 && !reportCategories.Contains(CategoryStr)) {
            return;
        }
        TArray<FString> Strings;
        TMultiMap<FString, FString> Info;
        bugly->ReportException(6, CategoryStr, Message, Strings, Info, false);
    }

    /// 自动桥接日志
    if ((bridgeLevel != ELogVerbosity::Type::NoLogging) && (Verbosity <= bridgeLevel)) {
        int32_t level = 6;
        if (Verbosity <= ELogVerbosity::Type::Log) {
            level = 6 - (int32_t)Verbosity;
        } else if (Verbosity < ELogVerbosity::Type::NumVerbosity){
            level = 0;
        }

        bugly->Log(level, Category.ToString(), Message);
    }
}
