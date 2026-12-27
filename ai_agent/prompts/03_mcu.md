# MODULE MCAL R25-11: MCU (Module ID 101)
## Kien truc bat buoc: MCAL/HLD-MCAL | MCAL/IPC_MCAL | MCAL/IP_MCAL | Config

## Quy tac tiet kiem token
1. KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Mcu/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (RCC->CR, RCC->PLLCFGR, RCC->CFGR, FLASH->ACR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="MCUDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG/MCAL/IP_MCAL/Mcu/` — thuan STM32F407VG, KHONG include `Det.h` hay `MCAL/HLD-MCAL`):**
   - `STM32F407VG/MCAL/IP_MCAL/Mcu/include/Mcu_Ip_Types.h`
   - `STM32F407VG/MCAL/IP_MCAL/Mcu/include/Mcu_Ip.h`
   - `STM32F407VG/MCAL/IP_MCAL/Mcu/src/Mcu_Ip.c`
2. **Lop 2 - IPC Wrapper (`STM32F407VG/MCAL/IPC_MCAL/Mcu/` — cau noi giua `MCAL/HLD-MCAL` va `MCAL/IP_MCAL`):**
   - `STM32F407VG/MCAL/IPC_MCAL/Mcu/include/Mcu_Ipc.h`
   - `STM32F407VG/MCAL/IPC_MCAL/Mcu/src/Mcu_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`STM32F407VG/MCAL/HLD-MCAL/Mcu/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `STM32F407VG/MCAL/HLD-MCAL/Mcu/include/Mcu_VersionInfo.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Mcu/include/Mcu_Types.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Mcu/include/Mcu.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Mcu/src/Mcu.c`
4. **Generated Config (`STM32F407VG/Config/Mcu/` — dac thu cho STM32F407VG):**
   - `STM32F407VG/Config/Mcu/include/Mcu_Cfg.h`
   - `STM32F407VG/Config/Mcu/src/Mcu_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `MCU_MODULE_ID = 101U`.
- **API chuan (IP-MCAL):** Mcu_Init, Mcu_InitRamSection, Mcu_InitClock, Mcu_DistributePllClock, Mcu_GetPllStatus, Mcu_GetResetReason, Mcu_GetResetRawValue, Mcu_PerformReset, Mcu_SetMode, Mcu_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** HSE 8MHz -> PLL 168MHz (PLLM=8, PLLN=336, PLLP=2, PLLQ=7), APB1=/4 (42MHz), APB2=/2 (84MHz), FLASH_ACR 5 WS + Cache; reset reason RCC_CSR; SCB->AIRCR reset.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
