# Microsoft Developer Studio Project File - Name="AntiCRC_CrcPatcher_C" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

CFG=AntiCRC_CrcPatcher_C - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "AntiCRC_CrcPatcher_C.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "AntiCRC_CrcPatcher_C.mak" CFG="AntiCRC_CrcPatcher_C - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "AntiCRC_CrcPatcher_C - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""

!IF  "$(CFG)" == "AntiCRC_CrcPatcher_C - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /O2 /D "NDEBUG" /D "_CONSOLE" /D "WIN32" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /W3 /O2 /D "NDEBUG" /D "_CONSOLE" /D "WIN32" /D "_MBCS" /TC /FD /c /MT
# ADD BASE RSC /l 0x804 /d "NDEBUG"
# ADD RSC /l 0x804 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib /nologo /subsystem:console /machine:I386

!ENDIF 

# Begin Target

# Name "AntiCRC_CrcPatcher_C - Win32 Release"

# Begin Group "Source Files"

# PROP Default_Filter "c;rc;def;r;odl;idl;hpj;bat"
# Begin Source File
SOURCE=..\src\main.c
# End Source File
# Begin Source File
SOURCE=..\src\patcher.c
# End Source File
# Begin Source File
SOURCE=..\src\crc32.c
# End Source File
# Begin Source File
SOURCE=..\src\gf2.c
# End Source File
# Begin Source File
SOURCE=..\src\io.c
# End Source File

# End Group

# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File
SOURCE=..\src\compat.h
# End Source File
# Begin Source File
SOURCE=..\src\crc32.h
# End Source File
# Begin Source File
SOURCE=..\src\gf2.h
# End Source File
# Begin Source File
SOURCE=..\src\io.h
# End Source File
# Begin Source File
SOURCE=..\src\patcher.h
# End Source File

# End Group

# End Target
# End Project