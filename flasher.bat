@echo off
rem open-simple-HA Display - lokaler Web-Flasher (Firmware per USB aus dem Browser aufspielen)
cd /d "%~dp0"
where py >nul 2>nul && (py -3 tools\flasher.py) || (where python >nul 2>nul && (python tools\flasher.py) || ("%USERPROFILE%\.platformio\penv\Scripts\python.exe" tools\flasher.py))
pause
