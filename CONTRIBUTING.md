# Contributing

BuglyUnreal 是在 iOS/Android Bugly专业版SDK 基础上，对其借口进行了C/C++封装，并适配了 UE 插件相关的接口。因此其监控能力、配置管理、数据上报等都与原SDK能力相同。

## 插件开发

插件的开发工具、相关配置等，都是遵循 UE Plugin 的规则，详细内容可参考 UE 文档[《Plugins》](https://docs.unrealengine.com/4.27/en-US/ProductionPipelines/Plugins/)。

开发和调试 BuglyUnreal 时，需要将其安装到已有的 UE 工程，可在 UE 编辑器中创建 Demo 工程，并遵循接入规则安装插件。插件安装完成后，可以通过 UE 编辑器生成对应的工程(Xcode/Virtusl Studio)之后，便可以进行代码编辑开发。

> 在 Mac 端，可以使用 [JetBrains Rider](https://www.jetbrains.com/rider/)，方便 UBT 中的 C# 脚本开发和 C/C++ 代码的开发。

### 真机调试

由于硬件限制等因素，UE 项目暂无法在模拟器上调试，需要使用真机调试。

> UE 编译工程时使用的是 [UBT](https://docs.unrealengine.com/4.27/en-US/ProductionPipelines/BuildTools/UnrealBuildTool/)(UnrealBuildTool) 工具，暂无法使用 Xcode 的自动签名， 因此需要准备好签名证书。可以使用 KeyStore 申请公司内部的开发者证书。

关于 iOS 端的详细调试方法，可以参考[《Debugging iOS Projects With Xcode》](https://docs.unrealengine.com/4.27/en-US/SharingAndReleasing/Mobile/iOS/iOSDebugging/DebuggingWithXcode/)。

关于 Android 端的详细调试方法，可以参考[《Debugging Android Projects》](https://docs.unrealengine.com/5.0/en-US/debugging-unreal-engine-projects-for-android-using-android-studio/)。

## 插件结构

* BuglyUnreal.uplugin
    
    插件工程文件，插件相关配置、工程、属性的描述文件。

* Source/Bugly 

    插件封装相关代码实现。

* Source/BuglyEditor

    插件配置相关的代码实现，主要用在 UE 编辑器中，可在编辑器中插入配置相关的内容。

* Source/BuglySDK

    原SDK的framework和arr包。后续SDK升级可需要替换对应的包即可。

* .Build.cs 

    UBT的编译配置文件，相关的编译配置，依赖调整都需要修改此文件，文件修改后，需要在 UE 编辑器中重新生成工程文件。


## ToDo List

目前 Bugly UE 插件已支持了基本的插件接入和初始化能力支持，使用方之需要在游戏中启用插件，并设置对应的 AppID 及 AppKey 即可。但部分 Bugly 自定义支持的接口还未完全适配需要逐步完善。

