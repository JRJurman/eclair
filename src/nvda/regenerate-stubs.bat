rem this regenerates the nvda_controller_c.c and nvda_controller.h off of the .acf and .idl files in this directory;
rem run this file from a VS Developer Command Prompt, from this directory

midl /nologo /env x64 /server none /prefix client eclair_nvda_ /acf nvda_controller.acf /h nvda_controller.h /cstub nvda_controller_c.c nvda_controller.idl
