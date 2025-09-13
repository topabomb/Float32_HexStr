@echo off
chcp 65001 > nul
echo =================================
echo Running All C Language Tasks
echo =================================

REM Step 1: Setup MSVC Environment
call setup-c.bat
if errorlevel 1 (
    echo ERROR: Failed to setup MSVC environment.
    exit /b 1
)

REM Step 2: Run tests (which includes building)
echo.
echo --- Building and Running Tests ---
cd c
call test.bat
if errorlevel 1 (
    echo ERROR: Test run failed.
    cd ..
    exit /b 1
)

REM Step 3: Run examples (build is redundant but harmless)
echo.
echo --- Building and Running Examples ---
call example.bat
if errorlevel 1 (
    echo ERROR: Example run failed.
    cd ..
    exit /b 1
)
cd ..

echo.
echo =================================
echo All C language tasks completed successfully!
echo =================================
