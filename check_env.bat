@echo off
call "D:\vs2022\VC\Auxiliary\Build\vcvarsall.bat" amd64 >nul 2>&1
echo %INCLUDE% > D:\classunited\env_output.txt
echo ===LIB=== >> D:\classunited\env_output.txt
echo %LIB% >> D:\classunited\env_output.txt
