@echo off
rem Creates keywords\<NN>-<name> regardless of the PowerShell execution policy.
rem Usage: scripts\new-keyword 01 atomic
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0new-problem.ps1" -Keyword %*
exit /b %ERRORLEVEL%
