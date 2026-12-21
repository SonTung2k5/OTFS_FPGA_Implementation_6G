@echo off
cd /d "%~dp0"
set "PYTHONUTF8=1"
if not exist "build\demo-env\Scripts\python.exe" (
    echo See docs\guide\12_demo_de2_115.md - Python setup
    pause
    exit /b 1
)
"build\demo-env\Scripts\python.exe" -m host.demo
if errorlevel 1 pause
