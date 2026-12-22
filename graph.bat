@echo off
cd /d "%~dp0" || exit /b
graphify extract . --code-only --no-gitignore --force || exit /b
graphify cluster-only . --force --no-label