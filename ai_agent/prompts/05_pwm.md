# MODULE MCAL R25-11: PWM (Module ID 121)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `firmware/Common/`, `firmware/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Pwm/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (TIM4->CCMR1, TIM4->CCER, TIM4->CCR1, TIM4->ARR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="PWMDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`firmware/STM32F407VG_IP/Pwm/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `firmware/STM32F407VG_IP/Pwm/include/Pwm_Ip_Types.h`
   - `firmware/STM32F407VG_IP/Pwm/include/Pwm_Ip.h`
   - `firmware/STM32F407VG_IP/Pwm/src/Pwm_Ip.c`
2. **Lop 2 - IPC Wrapper (`firmware/IPC_HW/Pwm/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `firmware/IPC_HW/Pwm/include/Pwm_Ipc.h`
   - `firmware/IPC_HW/Pwm/src/Pwm_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`firmware/IP-MCAL/Pwm/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `firmware/IP-MCAL/Pwm/include/Pwm_VersionInfo.h`
   - `firmware/IP-MCAL/Pwm/include/Pwm_Types.h`
   - `firmware/IP-MCAL/Pwm/include/Pwm.h`
   - `firmware/IP-MCAL/Pwm/src/Pwm.c`
4. **Generated Config (`firmware/Config/Pwm/` — dac thu cho STM32F407VG):**
   - `firmware/Config/Pwm/include/Pwm_Cfg.h`
   - `firmware/Config/Pwm/src/Pwm_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `PWM_MODULE_ID = 121U`.
- **API chuan (IP-MCAL):** Pwm_Init, Pwm_DeInit, Pwm_SetDutyCycle (0x0000..0x8000), Pwm_SetPeriodAndDuty, Pwm_SetOutputToIdle, Pwm_GetOutputState, Pwm_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** TIM4 CH1..CH4 (PD12..PD15 AF2), PWM Mode 1 (OCxM=110), preload OCxPE + ARPE.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
