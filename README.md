# BuglyUnreal

BuglyPro SDK 适配 Unreal Engine 插件，用于快速接入基于 UE 开发的项目中。

## 使用方式

### 安装 Unreal Engine

插件支持 UE 4.25 及以后的版本，目前仅支持 iOS 和 Android 平台。关于 UE 引擎的下载，参见官方文档[《Installing Unreal Engine》](https://docs.unrealengine.com/4.27/en-US/Basics/InstallingUnrealEngine/)。

### 安装插件

在 UE 工程目录下，若已创建或安装过相关插件，则会存在一个`Plugins`目录，否则可手动创建:
```bash
mkdir Plugins
```
下载次插件内容到`BuglyUnreal`目录下:

重新启动 UE 编辑器，UBT会自动检索并安装 Bugly 插件到项目中。此时可在**设置->插件**中看到已安装的 BuglyUnreal 插件, 并确保已启用该插件。

![plguin_buglyunreal](./Resources/plugin_buglyunreal.png)

### 插件配置

Bugly 正常使用需要配置相关的 **AppID** 和 **AppKey**。可在**设置->项目设置->插件->Bugly**中找到相关的设置内容。

![plugin_setting](./Resources/plugin_setting.png)

需要在 Bugly 平台注册相关的 AppID 和 AppKey，并将相关内容填充到对应的选项中。关于注册和使用的相关信息，参考[Bugly文档中心](https://bugly.tds.qq.com/docs)相关内容。

由于 Bugly 平台对产品注册方式的限制，需要分别注册各个平台的产品，并将其填写入对应的平台中。目前仅支持 iOS 和 Android 平台。


## CONTRIBUTING

关于插件的开发方式，详情参见[《CONTRIBUTING》](./CONTRIBUTING.md)

