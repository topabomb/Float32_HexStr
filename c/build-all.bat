@echo off
chcp 65001 > nul
echo =====================================
echo Building C Project (Library, Tests, Examples)
echo =====================================

REM Create output directories if they don't exist
if not exist bin mkdir bin
if not exist obj mkdir obj

echo.
echo --- Compiling Library ---
cl /c /utf-8 /W4 /D_CRT_SECURE_NO_WARNINGS /Isrc src\float32_hex_converter.c /Foobj\float32_hex_converter.obj
if errorlevel 1 (
    echo ERROR: Failed to compile library.
    exit /b 1
)

echo.
echo --- Compiling Tests ---
cl /c /utf-8 /W4 /D_CRT_SECURE_NO_WARNINGS /Isrc tests\test_framework.c /Foobj\test_framework.obj
if errorlevel 1 (
    echo ERROR: Failed to compile test framework.
    exit /b 1
)
cl /c /utf-8 /W4 /D_CRT_SECURE_NO_WARNINGS /Isrc tests\test_float32_hex_converter.c /Foobj\test_float32_hex_converter.obj
if errorlevel 1 (
    echo ERROR: Failed to compile tests.
    exit /b 1
)

echo.
echo --- Compiling Examples ---
cl /c /utf-8 /W4 /Isrc examples\example_basic.c /Foobj\example_basic.obj
if errorlevel 1 (
    echo ERROR: Failed to compile example_basic.c.
    exit /b 1
)
cl /c /utf-8 /W4 /Isrc examples\example_performance.c /Foobj\example_performance.obj
if errorlevel 1 (
    echo ERROR: Failed to compile example_performance.c.
    exit /b 1
)
cl /c /utf-8 /W4 /D_CRT_SECURE_NO_WARNINGS /Isrc examples\cli_converter.c /Foobj\cli_converter.obj
if errorlevel 1 (
    echo ERROR: Failed to compile cli_converter.c.
    exit /b 1
)

echo.
echo --- Linking ---
lib obj\float32_hex_converter.obj /OUT:bin\float32_hex_converter.lib
if errorlevel 1 (
    echo ERROR: Failed to create library.
    exit /b 1
)

link obj\test_framework.obj obj\test_float32_hex_converter.obj bin\float32_hex_converter.lib /OUT:bin\test_runner.exe
if errorlevel 1 (
    echo ERROR: Failed to link test executable.
    exit /b 1
)

link obj\example_basic.obj bin\float32_hex_converter.lib /OUT:bin\example_basic.exe
if errorlevel 1 (
    echo ERROR: Failed to link example_basic.exe.
    exit /b 1
)

link obj\example_performance.obj bin\float32_hex_converter.lib /OUT:bin\example_performance.exe
if errorlevel 1 (
    echo ERROR: Failed to link example_performance.exe.
    exit /b 1
)

link obj\cli_converter.obj bin\float32_hex_converter.lib /OUT:bin\cli_converter.exe
if errorlevel 1 (
    echo ERROR: Failed to link cli_converter.exe.
    exit /b 1
)

echo.
echo Build completed successfully!
