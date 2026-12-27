@echo off
cd /d "%~dp0"
if exist ".venv\Scripts\python.exe" (
    ".venv\Scripts\python.exe" agent_tools\mcal_studio_ui.py
) else (
    python agent_tools\mcal_studio_ui.py
)
