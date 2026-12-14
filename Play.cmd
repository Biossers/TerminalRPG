@echo off
setlocal
pushd "%~dp0" || exit /b 1
chcp 936 >nul
".\build\TerminalRPG.exe"
set "gameExit=%errorlevel%"
popd
exit /b %gameExit%
