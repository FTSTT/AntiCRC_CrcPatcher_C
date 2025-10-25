# VC6 NMAKE Makefile for AntiCRC_CrcPatcher_C
# Usage: nmake /f AntiCRC_CrcPatcher_C.mak

!IFNDEF CFG
CFG=Release
!ENDIF

CC=cl.exe
LINK=link.exe

CFLAGS_COMMON=/nologo /W3 /D "WIN32" /D "_CONSOLE" /D "_MBCS" /TC
!IF "$(CFG)" == "Release"
CFLAGS=$(CFLAGS_COMMON) /O2 /D "NDEBUG" /MT
!ELSE
CFLAGS=$(CFLAGS_COMMON) /Od /D "_DEBUG" /MTd /Zi
!ENDIF

LFLAGS=/nologo /subsystem:console /machine:I386
LIBS=kernel32.lib user32.lib

OUTDIR=.\bin
INTDIR=.\obj

OBJS=\
    $(INTDIR)\main.obj \
    $(INTDIR)\patcher.obj \
    $(INTDIR)\crc32.obj \
    $(INTDIR)\gf2.obj \
    $(INTDIR)\io.obj

TARGET=$(OUTDIR)\AntiCRC_CrcPatcher_C.exe

all: dirs $(TARGET)

dirs:
	@if not exist $(OUTDIR) mkdir $(OUTDIR)
	@if not exist $(INTDIR) mkdir $(INTDIR)

$(INTDIR)\main.obj: ..\src\main.c ..\src\patcher.h ..\src\compat.h
	$(CC) $(CFLAGS) /I..\src /Fo$@ /c ..\src\main.c
$(INTDIR)\patcher.obj: ..\src\patcher.c ..\src\patcher.h ..\src\crc32.h ..\src\gf2.h ..\src\io.h ..\src\compat.h
	$(CC) $(CFLAGS) /I..\src /Fo$@ /c ..\src\patcher.c
$(INTDIR)\crc32.obj: ..\src\crc32.c ..\src\crc32.h ..\src\compat.h
	$(CC) $(CFLAGS) /I..\src /Fo$@ /c ..\src\crc32.c
$(INTDIR)\gf2.obj: ..\src\gf2.c ..\src\gf2.h ..\src\compat.h
	$(CC) $(CFLAGS) /I..\src /Fo$@ /c ..\src\gf2.c
$(INTDIR)\io.obj: ..\src\io.c ..\src\io.h
	$(CC) $(CFLAGS) /I..\src /Fo$@ /c ..\src\io.c

$(TARGET): $(OBJS)
	$(LINK) $(LFLAGS) /OUT:$@ $(OBJS) $(LIBS)

clean:
	-@if exist $(INTDIR) rmdir /s /q $(INTDIR)
	-@if exist $(OUTDIR) rmdir /s /q $(OUTDIR)
