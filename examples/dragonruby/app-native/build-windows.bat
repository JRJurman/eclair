@echo off
rem builds native\windows-amd64\eclair.dll for DragonRuby
rem requires Visual Studio Build Tools and LLVM (clang-cl on PATH)

cd /d "%~dp0.."
mkdir native\windows-amd64 2>nul

clang-cl	-nologo -LD -MT -W3 -EHsc ^
					-I ..\include -I app-native ^
					app-native\eclair_bindings.c app-native\eclair\eclair.c app-native\eclair\eclair_windows.cpp app-native\eclair\nvda\nvda_controller_c.c ^
					-Fe:native\windows-amd64\eclair.dll ^
					ole32.lib sapi.lib oleaut32.lib user32.lib uiautomationcore.lib rpcrt4.lib ^
					&& del native\windows-amd64\eclair.lib
