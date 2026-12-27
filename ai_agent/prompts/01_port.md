# MODULE MCAL R25-11: PORT (Module ID 124)
## Kien truc bat buoc: MCAL/HLD-MCAL | MCAL/IPC_MCAL | MCAL/IP_MCAL | Config

## Quy tac tiet kiem token
1. KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Port/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (RCC->AHB1ENR, GPIOA->MODER, GPIOA->BSRR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="PortDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG/MCAL/IP_MCAL/Port/` — thuan STM32F407VG, KHONG include `Det.h` hay `MCAL/HLD-MCAL`):**
   - `STM32F407VG/MCAL/IP_MCAL/Port/include/Port_Ip_Types.h`
   - `STM32F407VG/MCAL/IP_MCAL/Port/include/Port_Ip.h`
   - `STM32F407VG/MCAL/IP_MCAL/Port/src/Port_Ip.c`
2. **Lop 2 - IPC Wrapper (`STM32F407VG/MCAL/IPC_MCAL/Port/` — cau noi giua `MCAL/HLD-MCAL` va `MCAL/IP_MCAL`):**
   - `STM32F407VG/MCAL/IPC_MCAL/Port/include/Port_Ipc.h`
   - `STM32F407VG/MCAL/IPC_MCAL/Port/src/Port_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`STM32F407VG/MCAL/HLD-MCAL/Port/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `STM32F407VG/MCAL/HLD-MCAL/Port/include/Port_VersionInfo.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Port/include/Port_Types.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Port/include/Port.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Port/src/Port.c`
4. **Generated Config (`STM32F407VG/Config/Port/` — dac thu cho STM32F407VG):**
   - `STM32F407VG/Config/Port/include/Port_Cfg.h`
   - `firmware/STM32F407VG/Config/Port/src/Port_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `PORT_MODULE_ID = 124U`.
- **API chuan (IP-MCAL):** Port_Init (0x00), Port_SetPinDirection (0x01), Port_RefreshPortDirection (0x02), Port_GetVersionInfo (0x03), Port_SetPinMode (0x04) + 7 ma loi DET (0x0A..0x10).
- **Phan cung (STM32F407VG_IP):** Cau hinh RCC_AHB1ENR, MODER, OTYPER, OSPEEDR, PUPDR, AFRL/AFRH, BSRR; chong glitch [SWS_Port_00055]; bao ve SWD PA13/PA14. STM32F407VG/Config/Port/src/Port_PBcfg.c cau hinh san 4 LED PD12..PD15 va nut PA0.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
