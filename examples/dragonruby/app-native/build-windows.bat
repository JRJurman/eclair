@echo off
rem builds native\windows-amd64\eclair.dll for DragonRuby
rem requires Visual Studio Build Tools and LLVM (clang-cl on PATH)

cd /d "%~dp0.."
mkdir native\windows-amd64 2>nul

rem copy the nvda dll next to the exe (for dev and publishing)
rem download from https://download.nvaccess.org/releases/stable/
copy /y app-native\nvdaControllerClient.dll .. >nul
copy /y app-native\nvdaControllerClient.dll . >nul

clang-cl	-nologo -LD -MT -W3 -EHsc ^
					-I ..\include -I app-native ^
					app-native\eclair_bindings.c app-native\eclair\eclair.c app-native\eclair\eclair_windows.cpp ^
					-Fe:native\windows-amd64\eclair.dll ^
					ole32.lib sapi.lib oleaut32.lib user32.lib uiautomationcore.lib ^
					&& del native\windows-amd64\eclair.lib
