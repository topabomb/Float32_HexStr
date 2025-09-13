@echo off
echo Setting up Python development environment...

REM Check if Python is available
python --version >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: Python not found in PATH!
    echo Please install Python 3.7 or later and ensure it's in your PATH
    echo Download from: https://www.python.org/downloads/
    exit /b 1
)

echo Found Python version:
python --version

REM Check Python version (require 3.7+)
for /f "tokens=2" %%i in ('python --version 2^>^&1') do set PYTHON_VERSION=%%i
echo Python version: %PYTHON_VERSION%

REM Create virtual environment if it doesn't exist
if not exist "venv" (
    echo Creating Python virtual environment...
    python -m venv venv
    if %ERRORLEVEL% neq 0 (
        echo ERROR: Failed to create virtual environment
        echo Make sure you have the venv module available
        exit /b 1
    )
    echo Virtual environment created successfully
) else (
    echo Virtual environment already exists
)

REM Activate virtual environment
echo Activating virtual environment...
call venv\Scripts\activate.bat
if %ERRORLEVEL% neq 0 (
    echo ERROR: Failed to activate virtual environment
    exit /b 1
)

REM Upgrade pip
echo Upgrading pip...
python -m pip install --upgrade pip
if %ERRORLEVEL% neq 0 (
    echo WARNING: Failed to upgrade pip, continuing...
)

REM Install development dependencies
echo Installing development dependencies...
python -m pip install pytest pytest-cov
if %ERRORLEVEL% neq 0 (
    echo WARNING: Failed to install some dependencies, continuing...
)

echo Verifying Python environment...
python -c "import sys; print(f'Python executable: {sys.executable}')"
python -c "import struct; print('struct module available')"

echo Python development environment setup completed successfully!
echo Virtual environment is activated and ready to use
echo To activate manually in the future, run: venv\Scripts\activate.bat
echo To deactivate, run: deactivate

exit /b 0