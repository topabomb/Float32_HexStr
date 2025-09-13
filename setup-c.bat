@echo off
echo ================================
echo Setting up MSVC Development Env
echo ================================

REM -----------------------------
REM 1. Locate vswhere.exe
REM -----------------------------
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"

if not exist "%VSWHERE%" (
    echo ERROR: vswhere.exe not found!
    echo Please install Visual Studio or Build Tools.
    echo https://visualstudio.microsoft.com/downloads/
    pause
    exit /b 1
)

REM -----------------------------
REM 2. Find latest VS installation with C++ tools
REM -----------------------------
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -prerelease -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    set "VS_INSTALL_PATH=%%i"
)

if not defined VS_INSTALL_PATH (
    echo ERROR: Visual Studio with C++ build tools not found!
    pause
    exit /b 1
)

echo Found Visual Studio at: %VS_INSTALL_PATH%

REM -----------------------------
REM 3. Locate vcvars64.bat
REM -----------------------------
set "VSTOOLS_PATH=%VS_INSTALL_PATH%\VC\Auxiliary\Build\vcvars64.bat"

if not exist "%VSTOOLS_PATH%" (
    echo ERROR: vcvars64.bat not found at:
    echo %VSTOOLS_PATH%
    echo Try installing "Desktop development with C++"
    pause
    exit /b 1
)

REM -----------------------------
REM 4. Call vcvars64.bat
REM -----------------------------
echo Initializing MSVC environment...
call "%VSTOOLS_PATH%"

if %ERRORLEVEL% neq 0 (
    echo ERROR: Failed to initialize MSVC environment!
    pause
    exit /b 1
)

REM -----------------------------
REM 5. Verify cl.exe is available
REM -----------------------------
where cl >nul 2>&1
if errorlevel 1 (
    echo ERROR: cl.exe not found in PATH after initialization!
    pause
    exit /b 1
)

echo.
echo ================================
echo MSVC environment initialized!
echo You can now run commands like:
echo    cl hello.c
echo    lib hello.obj /OUT:hello.lib
echo    cl /LD hello.c /Fe:hello.dll
echo ================================
echo.

REM -----------------------------
REM 6. Exit after setup
REM -----------------------------
exit /b 0
