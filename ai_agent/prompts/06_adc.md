# MODULE MCAL R25-11: ADC (Module ID 123)
## Kien truc bat buoc: MCAL/HLD-MCAL | MCAL/IPC_MCAL | MCAL/IP_MCAL | Config

## Quy tac tiet kiem token
1. KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Adc/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (ADC1->CR1, ADC1->CR2, ADC1->SQR1, ADC1->SQR3, ADC1->SR, ADC1->DR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="ADCDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG/MCAL/IP_MCAL/Adc/` — thuan STM32F407VG, KHONG include `Det.h` hay `MCAL/HLD-MCAL`):**
   - `STM32F407VG/MCAL/IP_MCAL/Adc/include/Adc_Ip_Types.h`
   - `STM32F407VG/MCAL/IP_MCAL/Adc/include/Adc_Ip.h`
   - `STM32F407VG/MCAL/IP_MCAL/Adc/src/Adc_Ip.c`
2. **Lop 2 - IPC Wrapper (`STM32F407VG/MCAL/IPC_MCAL/Adc/` — cau noi giua `MCAL/HLD-MCAL` va `MCAL/IP_MCAL`):**
   - `STM32F407VG/MCAL/IPC_MCAL/Adc/include/Adc_Ipc.h`
   - `STM32F407VG/MCAL/IPC_MCAL/Adc/src/Adc_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`STM32F407VG/MCAL/HLD-MCAL/Adc/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `STM32F407VG/MCAL/HLD-MCAL/Adc/include/Adc_VersionInfo.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Adc/include/Adc_Types.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Adc/include/Adc.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Adc/src/Adc.c`
4. **Generated Config (`STM32F407VG/Config/Adc/` — dac thu cho STM32F407VG):**
   - `STM32F407VG/Config/Adc/include/Adc_Cfg.h`
   - `STM32F407VG/Config/Adc/src/Adc_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `ADC_MODULE_ID = 123U`.
- **API chuan (IP-MCAL):** Adc_Init, Adc_DeInit, Adc_SetupResultBuffer, Adc_StartGroupConversion, Adc_StopGroupConversion, Adc_ReadGroup, Adc_GetGroupStatus, Adc_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** ADC1 12-bit, Single/Continuous conversion, state machine ADC_IDLE -> ADC_BUSY -> ADC_COMPLETED.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
