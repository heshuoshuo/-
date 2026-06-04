@echo off
call "D:\vs2022\VC\Auxiliary\Build\vcvarsall.bat" amd64 >nul 2>&1
cd /d D:\classunited
D:\Qtt\Qt\6.11.1\msvc2022_64\bin\qmake.exe classunited.pro -spec win32-msvc
nmake
