@echo off
setlocal EnableExtensions
set "APP_DIR=%~dp0"
if not defined QT_DIR set "QT_DIR=C:\Qt\6.10.2\mingw_64"
if not defined CMAKE_DIR set "CMAKE_DIR=C:\Qt\Tools\CMake_64\bin"
if not defined NINJA_DIR set "NINJA_DIR=C:\Qt\Tools\Ninja"
if not defined MINGW_DIR set "MINGW_DIR=C:\Qt\Tools\mingw1310_64"

set "BUILD_CONFIG=%~1"
if not defined BUILD_CONFIG set "BUILD_CONFIG=release"
if /I not "%BUILD_CONFIG%"=="release" if /I not "%BUILD_CONFIG%"=="debug" goto :usage
set "EXE=%APP_DIR%build\standalone\%BUILD_CONFIG%\DiskAnalyzer.exe"

if not exist "%EXE%" (
  echo Brak gotowej aplikacji. Budowanie bez Qt Creatora...
  call "%APP_DIR%build.bat" "%BUILD_CONFIG%"
  if errorlevel 1 exit /b 1
)

set "PATH=%QT_DIR%\bin;%MINGW_DIR%\bin;%PATH%"
start "Analizator Dysku" "%EXE%"
exit /b 0

:usage
echo Uzycie: run.bat [release^|debug]
exit /b 2
