@echo off
cd /d "%~dp0"
if exist ".venv\Scripts\python.exe" (
    ".venv\Scripts\python.exe" ai_agent\src\mcal_studio_ui.py
) else (
    python ai_agent\src\mcal_studio_ui.py
)
