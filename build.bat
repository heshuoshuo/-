@echo off
setlocal
cd /d "%~dp0"
qmake classunited.pro
if errorlevel 1 exit /b %errorlevel%
nmake
