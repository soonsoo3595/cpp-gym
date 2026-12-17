@echo off
rem Runs new-problem.ps1 regardless of the PowerShell execution policy.
rem Usage: scripts\new-problem 001 dynamic-array
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0new-problem.ps1" %*
exit /b %ERRORLEVEL%
