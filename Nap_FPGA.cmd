@echo off
setlocal
cd /d "%~dp0"
where pwsh.exe >nul 2>nul
if errorlevel 1 (
    powershell.exe -NoProfile -File "fpga\de2_115\program_demo.ps1"
) else (
    pwsh.exe -NoProfile -File "fpga\de2_115\program_demo.ps1"
)
set "result=%errorlevel%"
pause
exit /b %result%
