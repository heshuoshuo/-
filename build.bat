@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" amd64
set INCLUDE=C:\Windows Kits\10\Include\10.0.26100.0\ucrt;C:\Windows Kits\10\Include\10.0.26100.0\shared;C:\Windows Kits\10\Include\10.0.26100.0\um;C:\Windows Kits\10\Include\10.0.26100.0\winrt;C:\Windows Kits\10\Include\10.0.26100.0\cppwinrt;%INCLUDE%
set LIB=C:\Windows Kits\10\Lib\10.0.26100.0\ucrt\x64;C:\Windows Kits\10\Lib\10.0.26100.0\um\x64;%LIB%
set PATH=C:\Windows Kits\10\bin\10.0.26100.0\x64;%PATH%
cd /d D:\classunited
D:\Qtt\Qt\6.11.1\msvc2022_64\bin\qmake.exe classunited.pro -spec win32-msvc
nmake
