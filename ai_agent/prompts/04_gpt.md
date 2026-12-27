# MODULE MCAL R25-11: GPT (Module ID 100)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `firmware/Common/`, `firmware/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Gpt/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (TIM2->CR1, TIM2->PSC, TIM2->ARR, TIM2->DIER, TIM2->SR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="GPTDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`firmware/STM32F407VG_IP/Gpt/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `firmware/STM32F407VG_IP/Gpt/include/Gpt_Ip_Types.h`
   - `firmware/STM32F407VG_IP/Gpt/include/Gpt_Ip.h`
   - `firmware/STM32F407VG_IP/Gpt/src/Gpt_Ip.c`
2. **Lop 2 - IPC Wrapper (`firmware/IPC_HW/Gpt/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `firmware/IPC_HW/Gpt/include/Gpt_Ipc.h`
   - `firmware/IPC_HW/Gpt/src/Gpt_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`firmware/IP-MCAL/Gpt/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `firmware/IP-MCAL/Gpt/include/Gpt_VersionInfo.h`
   - `firmware/IP-MCAL/Gpt/include/Gpt_Types.h`
   - `firmware/IP-MCAL/Gpt/include/Gpt.h`
   - `firmware/IP-MCAL/Gpt/src/Gpt.c`
4. **Generated Config (`firmware/Config/Gpt/` — dac thu cho STM32F407VG):**
   - `firmware/Config/Gpt/include/Gpt_Cfg.h`
   - `firmware/Config/Gpt/src/Gpt_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `GPT_MODULE_ID = 100U`.
- **API chuan (IP-MCAL):** Gpt_Init, Gpt_DeInit, Gpt_GetTimeElapsed, Gpt_GetTimeRemaining, Gpt_StartTimer, Gpt_StopTimer, Gpt_EnableNotification, Gpt_DisableNotification, Gpt_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** TIM2/TIM3/TIM5 ho tro Continuous va One-Shot (OPM), bat clock APB1, sinh UG, co UIF.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
