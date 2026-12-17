@echo off
rem Runs submit.ps1 regardless of the PowerShell execution policy.
rem Usage: scripts\submit 001-dynamic-array [-NoRecord] [-NoTidy]
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0submit.ps1" %*
exit /b %ERRORLEVEL%
