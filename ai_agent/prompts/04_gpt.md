# MODULE MCAL R25-11: GPT (Module ID 100)
## Kien truc bat buoc: MCAL/HLD-MCAL | MCAL/IPC_MCAL | MCAL/IP_MCAL | Config

## Quy tac tiet kiem token
1. KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Gpt/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (TIM2->CR1, TIM2->PSC, TIM2->ARR, TIM2->DIER, TIM2->SR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="GPTDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG/MCAL/IP_MCAL/Gpt/` — thuan STM32F407VG, KHONG include `Det.h` hay `MCAL/HLD-MCAL`):**
   - `STM32F407VG/MCAL/IP_MCAL/Gpt/include/Gpt_Ip_Types.h`
   - `STM32F407VG/MCAL/IP_MCAL/Gpt/include/Gpt_Ip.h`
   - `STM32F407VG/MCAL/IP_MCAL/Gpt/src/Gpt_Ip.c`
2. **Lop 2 - IPC Wrapper (`STM32F407VG/MCAL/IPC_MCAL/Gpt/` — cau noi giua `MCAL/HLD-MCAL` va `MCAL/IP_MCAL`):**
   - `STM32F407VG/MCAL/IPC_MCAL/Gpt/include/Gpt_Ipc.h`
   - `STM32F407VG/MCAL/IPC_MCAL/Gpt/src/Gpt_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`STM32F407VG/MCAL/HLD-MCAL/Gpt/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `STM32F407VG/MCAL/HLD-MCAL/Gpt/include/Gpt_VersionInfo.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Gpt/include/Gpt_Types.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Gpt/include/Gpt.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Gpt/src/Gpt.c`
4. **Generated Config (`STM32F407VG/Config/Gpt/` — dac thu cho STM32F407VG):**
   - `STM32F407VG/Config/Gpt/include/Gpt_Cfg.h`
   - `STM32F407VG/Config/Gpt/src/Gpt_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `GPT_MODULE_ID = 100U`.
- **API chuan (IP-MCAL):** Gpt_Init, Gpt_DeInit, Gpt_GetTimeElapsed, Gpt_GetTimeRemaining, Gpt_StartTimer, Gpt_StopTimer, Gpt_EnableNotification, Gpt_DisableNotification, Gpt_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** TIM2/TIM3/TIM5 ho tro Continuous va One-Shot (OPM), bat clock APB1, sinh UG, co UIF.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
