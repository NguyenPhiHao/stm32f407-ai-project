@echo off
setlocal
cd /d "%~dp0"
echo ========================================================================
echo  CHUYEN DOI CAU TRUC MONOREPO: firmware/  ^|  ai_agent/  ^|  reference/
echo ========================================================================

if not exist "firmware" mkdir firmware
if not exist "ai_agent" mkdir ai_agent
if not exist "reference" mkdir reference

echo [1/4] Di chuyen ma nguon nhung sang firmware\ ...
if exist "Core" move /Y "Core" "firmware\App" >nul
if exist "Common" move /Y "Common" "firmware\Common" >nul
if exist "Platform" move /Y "Platform" "firmware\Platform" >nul
if exist "IP-MCAL" move /Y "IP-MCAL" "firmware\IP-MCAL" >nul
if exist "IPC_HW" move /Y "IPC_HW" "firmware\IPC_HW" >nul
if exist "STM32F407VG_IP" move /Y "STM32F407VG_IP" "firmware\STM32F407VG_IP" >nul
if exist "Config" move /Y "Config" "firmware\Config" >nul
if exist "cmake" move /Y "cmake" "firmware\cmake" >nul
if exist "startup_stm32f407xx.s" move /Y "startup_stm32f407xx.s" "firmware\startup_stm32f407xx.s" >nul
if exist "STM32F407VGTx_FLASH.ld" move /Y "STM32F407VGTx_FLASH.ld" "firmware\STM32F407VGTx_FLASH.ld" >nul
if exist "CMakeLists.txt" del /Q "CMakeLists.txt"
if exist "build" rmdir /S /Q "build"
if exist "Drivers" rmdir /S /Q "Drivers" 2>nul

echo [2/4] Di chuyen tai lieu & API key sang ai_agent\ ...
if exist "docs" move /Y "docs" "ai_agent\docs" >nul
if exist ".env" move /Y ".env" "ai_agent\.env" >nul
if exist ".env.example" move /Y ".env.example" "ai_agent\.env.example" >nul
if exist "AGENTS.md" del /Q "AGENTS.md"
if exist "prompts" rmdir /S /Q "prompts"
if exist "agent_tools" rmdir /S /Q "agent_tools"

echo [3/4] Di chuyen thu muc tham khao sang reference\ ...
if exist "Refer_STM32F407VG" move /Y "Refer_STM32F407VG" "reference\Refer_STM32F407VG" >nul

echo [4/4] Kiem tra bien dich doc lap nhanh firmware\ ...
cmake -S firmware -B firmware/build -G Ninja -DCMAKE_TOOLCHAIN_FILE=firmware/cmake/arm-none-eabi.cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build firmware/build

echo.
echo ========================================================================
echo  HOAN TAT! Ban co the xoa file migrate_monorepo.bat va mo launch_ui.bat
echo ========================================================================
pause
