@echo off
REM TemPCC Build Configuration Script
REM This script configures the build to use CUDA 12.1 (required for LibTorch 2.2.1+cu121)

echo Clearing CMake cache...
if exist CMakeCache.txt del CMakeCache.txt
if exist CMakeFiles rmdir /s /q CMakeFiles

echo Running CMake...
cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_PREFIX_PATH="C:\Users\stud8\Desktop\libtorch-win-shared-with-deps-2.2.1+cu121\libtorch" .

if %ERRORLEVEL% NEQ 0 (
    echo CMake configuration failed!
    exit /b %ERRORLEVEL%
)

echo.
echo Fixing CUDA version in TemPCC.vcxproj...
echo Replacing CUDA 12.9 with CUDA 12.1 to match LibTorch requirements...

powershell -Command "(Get-Content TemPCC.vcxproj) -replace 'CUDA 12\.9','CUDA 12.1' -replace 'v12\.9','v12.1' | Set-Content TemPCC.vcxproj"

if %ERRORLEVEL% NEQ 0 (
    echo Failed to fix vcxproj file!
    exit /b %ERRORLEVEL%
)

echo.
echo Configuration complete!
echo.
echo Next steps:
echo   1. Build: cmake --build . --config RelWithDebInfo
echo   2. Copy DLLs: copy_dlls.bat
echo   3. Run: RelWithDebInfo\TemPCC.exe
