@echo off
cd /d "%~dp0"
where cl >nul 2>nul
if errorlevel 1 (
  echo Open the x64 Native Tools Command Prompt for Visual Studio and try again.
  exit /b 1
)
cl /nologo /std:c11 /I. /Ikernel\include /Ikernel\MSVC-MingW main.c kernel\tasks.c kernel\queue.c kernel\list.c kernel\heap_4.c kernel\MSVC-MingW\port.c winmm.lib /Fe:heartbeat.exe
if errorlevel 1 exit /b 1
heartbeat.exe
