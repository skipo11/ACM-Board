@echo off
setlocal enabledelayedexpansion
set SRC=
for %%f in (*.cpp) do set SRC=!SRC! %%f
echo [building] g++ -std=c++17 -Wall!SRC! -o app.exe
g++ -std=c++17 -Wall !SRC! -o app.exe
if %errorlevel% neq 0 (
    echo [FAIL] build failed
    exit /b 1
)
echo [OK] build success
app.exe
