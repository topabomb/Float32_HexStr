@echo off
chcp 65001 > nul
cd /d %~dp0
echo =====================================
echo Building and Running Tests
echo =====================================

REM Step 1: Build everything
call build-all.bat
if errorlevel 1 (
    echo ERROR: Build failed.
    exit /b 1
)

REM Step 2: Run tests
echo.
echo --- Running Tests ---
.\bin\test_runner.exe
if errorlevel 1 (
    echo ERROR: Tests failed.
    exit /b 1
)

echo.
echo Tests completed successfully!
