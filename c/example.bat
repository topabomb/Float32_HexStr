@echo off
chcp 65001 > nul
echo =====================================
echo Building and Running Examples
echo =====================================

REM Step 1: Build everything
call build-all.bat
if errorlevel 1 (
    echo ERROR: Build failed.
    exit /b 1
)

REM Step 2: Run examples
echo.
echo --- Running Examples ---
echo.
echo --- Output of example_basic.exe ---
.\bin\example_basic.exe
echo.
echo --- Output of example_performance.exe ---
.\bin\example_performance.exe

echo.
echo Examples ran successfully!
