# MODULE MCAL R25-11: PWM (Module ID 121)
## Kien truc bat buoc: MCAL/HLD-MCAL | MCAL/IPC_MCAL | MCAL/IP_MCAL | Config

## Quy tac tiet kiem token
1. KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Pwm/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (TIM4->CCMR1, TIM4->CCER, TIM4->CCR1, TIM4->ARR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="PWMDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG/MCAL/IP_MCAL/Pwm/` — thuan STM32F407VG, KHONG include `Det.h` hay `MCAL/HLD-MCAL`):**
   - `STM32F407VG/MCAL/IP_MCAL/Pwm/include/Pwm_Ip_Types.h`
   - `STM32F407VG/MCAL/IP_MCAL/Pwm/include/Pwm_Ip.h`
   - `STM32F407VG/MCAL/IP_MCAL/Pwm/src/Pwm_Ip.c`
2. **Lop 2 - IPC Wrapper (`STM32F407VG/MCAL/IPC_MCAL/Pwm/` — cau noi giua `MCAL/HLD-MCAL` va `MCAL/IP_MCAL`):**
   - `STM32F407VG/MCAL/IPC_MCAL/Pwm/include/Pwm_Ipc.h`
   - `STM32F407VG/MCAL/IPC_MCAL/Pwm/src/Pwm_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`STM32F407VG/MCAL/HLD-MCAL/Pwm/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `STM32F407VG/MCAL/HLD-MCAL/Pwm/include/Pwm_VersionInfo.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Pwm/include/Pwm_Types.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Pwm/include/Pwm.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Pwm/src/Pwm.c`
4. **Generated Config (`STM32F407VG/Config/Pwm/` — dac thu cho STM32F407VG):**
   - `STM32F407VG/Config/Pwm/include/Pwm_Cfg.h`
   - `STM32F407VG/Config/Pwm/src/Pwm_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `PWM_MODULE_ID = 121U`.
- **API chuan (IP-MCAL):** Pwm_Init, Pwm_DeInit, Pwm_SetDutyCycle (0x0000..0x8000), Pwm_SetPeriodAndDuty, Pwm_SetOutputToIdle, Pwm_GetOutputState, Pwm_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** TIM4 CH1..CH4 (PD12..PD15 AF2), PWM Mode 1 (OCxM=110), preload OCxPE + ARPE.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
