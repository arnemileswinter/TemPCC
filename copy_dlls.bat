@echo off
REM Copy required DLLs for TemPCC

echo Copying LibTorch DLLs...
copy "C:\Users\stud8\Desktop\libtorch-win-shared-with-deps-2.2.1+cu121\libtorch\lib\*.dll" RelWithDebInfo\ >nul

echo Copying CUDA 12.1 Runtime DLLs...
copy "C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.1\bin\*.dll" RelWithDebInfo\ >nul

echo.
echo DLLs copied successfully!
echo You can now run: RelWithDebInfo\TemPCC.exe
