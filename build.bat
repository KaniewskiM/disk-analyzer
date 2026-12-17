@echo off
setlocal EnableExtensions
set "APP_DIR=%~dp0"
if not defined QT_DIR set "QT_DIR=C:\Qt\6.10.2\mingw_64"
if not defined CMAKE_DIR set "CMAKE_DIR=C:\Qt\Tools\CMake_64\bin"
if not defined NINJA_DIR set "NINJA_DIR=C:\Qt\Tools\Ninja"
if not defined MINGW_DIR set "MINGW_DIR=C:\Qt\Tools\mingw1310_64"

set "BUILD_CONFIG=%~1"
if not defined BUILD_CONFIG set "BUILD_CONFIG=release"
if /I "%BUILD_CONFIG%"=="release" set "CMAKE_CONFIG=Release"
if /I "%BUILD_CONFIG%"=="debug" set "CMAKE_CONFIG=Debug"
if not defined CMAKE_CONFIG goto :usage

if not exist "%CMAKE_DIR%\cmake.exe" (
  echo [BLAD] Nie znaleziono cmake.exe. Ustaw CMAKE_DIR.
  pause
  exit /b 1
)
if not exist "%NINJA_DIR%\ninja.exe" (
  echo [BLAD] Nie znaleziono ninja.exe. Ustaw NINJA_DIR.
  pause
  exit /b 1
)
if not exist "%QT_DIR%\lib\cmake\Qt6\Qt6Config.cmake" if not exist "%QT_DIR%\lib\cmake\Qt5\Qt5Config.cmake" (
  echo [BLAD] Nie znaleziono konfiguracji Qt w "%QT_DIR%". Ustaw QT_DIR.
  pause
  exit /b 1
)
if not exist "%MINGW_DIR%\bin\g++.exe" (
  echo [BLAD] Nie znaleziono g++.exe. Ustaw MINGW_DIR na katalog zgodnego MinGW.
  pause
  exit /b 1
)

set "PATH=%CMAKE_DIR%;%NINJA_DIR%;%MINGW_DIR%\bin;%QT_DIR%\bin;%PATH%"
set "BUILD_DIR=%APP_DIR%build\standalone\%BUILD_CONFIG%"
set "BUILD_JOBS=%NUMBER_OF_PROCESSORS%"
if not defined BUILD_JOBS set "BUILD_JOBS=4"
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

pushd "%BUILD_DIR%"
echo Konfiguracja Analizatora Dysku (%CMAKE_CONFIG%)...
"%CMAKE_DIR%\cmake.exe" -S "%APP_DIR%" -B "%BUILD_DIR%" -G Ninja -DCMAKE_BUILD_TYPE=%CMAKE_CONFIG% -DCMAKE_PREFIX_PATH="%QT_DIR%" -DCMAKE_MAKE_PROGRAM="%NINJA_DIR%\ninja.exe" -DCMAKE_CXX_COMPILER="%MINGW_DIR%\bin\g++.exe"
if errorlevel 1 goto :configure_error

"%CMAKE_DIR%\cmake.exe" --build "%BUILD_DIR%" --parallel %BUILD_JOBS%
if errorlevel 1 goto :build_error

popd
echo.
echo Budowanie zakonczone: "%BUILD_DIR%\DiskAnalyzer.exe"
exit /b 0

:configure_error
popd
echo [BLAD] Konfiguracja CMake nie powiodla sie. Sprawdz wersje Qt i MinGW.
pause
exit /b 1

:build_error
popd
echo [BLAD] Kompilacja nie powiodla sie.
pause
exit /b 1

:usage
echo Uzycie: build.bat [release^|debug]
echo Przyklad: build.bat release
exit /b 2
