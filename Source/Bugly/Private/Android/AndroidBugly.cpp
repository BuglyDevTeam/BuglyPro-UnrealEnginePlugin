// Copyright Tencent, Inc. All Rights Reserved.

#include "AndroidBugly.h"

#include "Android/AndroidJNI.h"
#include "Android/AndroidJavaEnv.h"
#include "Android/AndroidApplication.h"

static jmethodID StartCrashReportMethod;
static jmethodID UpdateAppVersionMethod;
static jmethodID UpdateUserIdentifierMethod;
static jmethodID UpdateDeviceIdentiferMethod;
static jmethodID SetUserValueForKeyMethod;
static jmethodID ReportExceptionMethod;
static jmethodID SetTagMethod;
static jmethodID SetSceneMethod;
static jmethodID SetAdditionalAttachmentsMethod;

FAndroidBugly::FAndroidBugly()
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        StartCrashReportMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
            "AndroidThunkJava_Bugly_StartCrashReport", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V", false);
        UpdateAppVersionMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
            "AndroidThunkJava_Bugly_UpdateAppVersion", "(Ljava/lang/String;)V", false);
        UpdateUserIdentifierMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
            "AndroidThunkJava_Bugly_UpdateUserIdentifier", "(Ljava/lang/String;)V", false);
        UpdateDeviceIdentiferMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
            "AndroidThunkJava_Bugly_UpdateDeviceIdentifier", "(Ljava/lang/String;)V", false);
        SetUserValueForKeyMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
            "AndroidThunkJava_Bugly_SetUserValueForKey", "(Ljava/lang/String;Ljava/lang/String;)V", false);
        ReportExceptionMethod =
        FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
            "AndroidThunkJava_Bugly_ReportException", "(ILjava/lang/String;Ljava/lang/String;[Ljava/lang/String;Ljava/util/Map;)V", false);
//        SetTagMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
//            "AndroidThunkJava_Bugly_SetTag", "(i;)V", false);
        SetSceneMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,
            "AndroidThunkJava_Bugly_SetScene", "(Ljava/lang/String;)V", false);
        SetAdditionalAttachmentsMethod = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID,"AndroidThunkJava_Bugly_SetAdditionalAttachments", "([Ljava/lang/String;)V", false);
    }
}

void FAndroidBugly::StartWithAppInfo(const FString& InAppId, const FString& InAppKey, const FString& InAppVersion, const FString& InChannel)
{
    JNIEnv* Env = FAndroidApplication::GetJavaEnv();
    UE_LOG(LogTemp, Display, TEXT("Bugly, On FAndroidBugly::StartWithAppInfo, appid:%s, appkey:%s, appVersion:%s, appChannel:%s, Env:0x%llu, StartMethodID:0x%llu"),
            *InAppId, *InAppKey, *InAppVersion, *InChannel, (uintptr_t)Env, (uintptr_t)StartCrashReportMethod);
    if (Env)
    {
        auto AppID = FJavaHelper::ToJavaString(Env, InAppId);
        auto AppKey = FJavaHelper::ToJavaString(Env, InAppKey);
        auto AppVersion = FJavaHelper::ToJavaString(Env, InAppVersion);
        auto AppChannel = FJavaHelper::ToJavaString(Env, InChannel);
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, StartCrashReportMethod, *AppID, *AppKey, *AppVersion, *AppChannel);
    }
}

void FAndroidBugly::UpdateAppVersion(const FString& InAppVersion)
{
    // if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    // {
    //     auto AppVersion = FJavaHelper::ToJavaString(Env, InAppVersion);
    //     FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, UpdateAppVersionMethod, *AppVersion);
    // }
}

void FAndroidBugly::UpdateUserIdentifier(const FString& UserID)
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        auto JUserID = FJavaHelper::ToJavaString(Env, UserID);
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, UpdateUserIdentifierMethod, *JUserID);
    }
}

void FAndroidBugly::UpdateDeviceIdentifier(const FString& DeviceID)
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        auto JDeviceID = FJavaHelper::ToJavaString(Env, DeviceID);
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, UpdateDeviceIdentiferMethod, *JDeviceID);
    }
}

void FAndroidBugly::SetUserValueForKey(const FString& Value, const FString& Key)
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        auto JValue = FJavaHelper::ToJavaString(Env, Value);
        auto JKey = FJavaHelper::ToJavaString(Env, Key);
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, SetUserValueForKeyMethod, *JValue, *JKey);
    }
}

void FAndroidBugly::ReportException(const uint64 Category, const FString& Name, const FString& Reason,
                                const TArray<FString>& CallStack, const TMultiMap<FString, FString>& Info,
                                const bool Terminate)
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        jstring JName = Env->NewStringUTF(TCHAR_TO_UTF8(*Name));
        jstring JReason = Env->NewStringUTF(TCHAR_TO_UTF8(*Reason));

        jobjectArray JavaCallStack = (jobjectArray)Env->NewObjectArray(CallStack.Num(), Env->FindClass("java/lang/String"), NULL);
        for (int32 i = 0; i < CallStack.Num(); i++)
        {
            jstring JavaString = Env->NewStringUTF(TCHAR_TO_UTF8(*CallStack[i]));
            Env->SetObjectArrayElement(JavaCallStack, i, JavaString);
            Env->DeleteLocalRef(JavaString);
        }
        
        
        jclass MapClass = Env->FindClass("java/util/HashMap");
        jmethodID MapConstructor = Env->GetMethodID(MapClass, "<init>", "()V");
        jobject JavaMap = Env->NewObject(MapClass, MapConstructor);
        jmethodID MapPutMethod = Env->GetMethodID(MapClass, "put", "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");
        for (auto It = Info.CreateConstIterator(); It; ++It)
        {
            jstring JavaKey = Env->NewStringUTF(TCHAR_TO_UTF8(*It.Key()));
            jstring JavaValue = Env->NewStringUTF(TCHAR_TO_UTF8(*It.Value()));
            Env->CallObjectMethod(JavaMap, MapPutMethod, JavaKey, JavaValue);
            Env->DeleteLocalRef(JavaKey);
            Env->DeleteLocalRef(JavaValue);
        }
        
        
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, ReportExceptionMethod, Category, JName, JReason, JavaCallStack, JavaMap);
    }
}

void FAndroidBugly::SetTag(const uint64 Tag)
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, SetTagMethod, Tag);
    }
}

void FAndroidBugly::SetScene(const FString& Scene)
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
    {
        auto JScene = FJavaHelper::ToJavaString(Env, Scene);
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, SetSceneMethod, *JScene);
    }
}

void FAndroidBugly::SetAddtionalAttachments(const TArray<FString>& PathArray)
{
    if (JNIEnv* Env = FAndroidApplication::GetJavaEnv()){
        jobjectArray JavaPathArray = (jobjectArray)Env->NewObjectArray(PathArray.Num(), Env->FindClass("java/lang/String"), NULL);
        for (int32 i = 0; i < PathArray.Num(); i++)
        {
            jstring JavaString = Env->NewStringUTF(TCHAR_TO_UTF8(*PathArray[i]));
            Env->SetObjectArrayElement(JavaPathArray, i, JavaString);
            Env->DeleteLocalRef(JavaString);
        }
        
        FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, SetAdditionalAttachmentsMethod, JavaPathArray);
    }
    
}
