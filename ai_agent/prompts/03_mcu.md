# MODULE MCAL R25-11: MCU (Module ID 101)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `firmware/Common/`, `firmware/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Mcu/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (RCC->CR, RCC->PLLCFGR, RCC->CFGR, FLASH->ACR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="MCUDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`firmware/STM32F407VG_IP/Mcu/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `firmware/STM32F407VG_IP/Mcu/include/Mcu_Ip_Types.h`
   - `firmware/STM32F407VG_IP/Mcu/include/Mcu_Ip.h`
   - `firmware/STM32F407VG_IP/Mcu/src/Mcu_Ip.c`
2. **Lop 2 - IPC Wrapper (`firmware/IPC_HW/Mcu/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `firmware/IPC_HW/Mcu/include/Mcu_Ipc.h`
   - `firmware/IPC_HW/Mcu/src/Mcu_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`firmware/IP-MCAL/Mcu/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `firmware/IP-MCAL/Mcu/include/Mcu_VersionInfo.h`
   - `firmware/IP-MCAL/Mcu/include/Mcu_Types.h`
   - `firmware/IP-MCAL/Mcu/include/Mcu.h`
   - `firmware/IP-MCAL/Mcu/src/Mcu.c`
4. **Generated Config (`firmware/Config/Mcu/` — dac thu cho STM32F407VG):**
   - `firmware/Config/Mcu/include/Mcu_Cfg.h`
   - `firmware/Config/Mcu/src/Mcu_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `MCU_MODULE_ID = 101U`.
- **API chuan (IP-MCAL):** Mcu_Init, Mcu_InitRamSection, Mcu_InitClock, Mcu_DistributePllClock, Mcu_GetPllStatus, Mcu_GetResetReason, Mcu_GetResetRawValue, Mcu_PerformReset, Mcu_SetMode, Mcu_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** HSE 8MHz -> PLL 168MHz (PLLM=8, PLLN=336, PLLP=2, PLLQ=7), APB1=/4 (42MHz), APB2=/2 (84MHz), FLASH_ACR 5 WS + Cache; reset reason RCC_CSR; SCB->AIRCR reset.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
