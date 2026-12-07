// Copyright Tencent, Inc. All Rights Reserved.

using System.IO;
using UnrealBuildTool;

public class BuglySDK : ModuleRules
{
	public BuglySDK(ReadOnlyTargetRules Target) : base(Target)
	{
		Type = ModuleType.External;

		PublicDefinitions.Add("WITH_BUGLY=1");

		if (Target.Platform == UnrealTargetPlatform.IOS)
		{
			PublicAdditionalFrameworks.Add(
				new Framework(
					"BuglyPro", 
					Path.Combine(ModuleDirectory, "iOS/BuglyPro.xcframework/ios-arm64/BuglyPro.framework")
				)
			);

			PublicFrameworks.Add("SystemConfiguration");
			PublicFrameworks.Add("Security");

			PublicSystemLibraries.Add("c++");
			PublicSystemLibraries.Add("z");
		}
		else if (Target.Platform == UnrealTargetPlatform.Android)
		{
			string PluginPath = Utils.MakePathRelativeTo(ModuleDirectory, Target.RelativeEnginePath);
			AdditionalPropertiesForReceipt.Add("AndroidPlugin", Path.Combine(PluginPath, "BuglySDK_UPL.xml"));
		}
	}
}
