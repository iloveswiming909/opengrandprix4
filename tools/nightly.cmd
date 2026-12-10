@echo off
rem Windows scheduled task "GP4RE nightly" (03:00 daily, owner approval 2026-12-10): tools\nightly.py
cd /d "%~dp0.."
if not exist build\nightly mkdir build\nightly
".venv\Scripts\python.exe" tools\nightly.py >> build\nightly\task.log 2>&1
