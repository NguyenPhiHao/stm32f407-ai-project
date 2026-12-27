# MODULE MCAL R25-11: PORT (Module ID 124)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `firmware/Common/`, `firmware/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Port/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (RCC->AHB1ENR, GPIOA->MODER, GPIOA->BSRR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="PortDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`firmware/STM32F407VG_IP/Port/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `firmware/STM32F407VG_IP/Port/include/Port_Ip_Types.h`
   - `firmware/STM32F407VG_IP/Port/include/Port_Ip.h`
   - `firmware/STM32F407VG_IP/Port/src/Port_Ip.c`
2. **Lop 2 - IPC Wrapper (`firmware/IPC_HW/Port/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `firmware/IPC_HW/Port/include/Port_Ipc.h`
   - `firmware/IPC_HW/Port/src/Port_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`firmware/IP-MCAL/Port/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `firmware/IP-MCAL/Port/include/Port_VersionInfo.h`
   - `firmware/IP-MCAL/Port/include/Port_Types.h`
   - `firmware/IP-MCAL/Port/include/Port.h`
   - `firmware/IP-MCAL/Port/src/Port.c`
4. **Generated Config (`firmware/Config/Port/` — dac thu cho STM32F407VG):**
   - `firmware/Config/Port/include/Port_Cfg.h`
   - `firmware/firmware/Config/Port/src/Port_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `PORT_MODULE_ID = 124U`.
- **API chuan (IP-MCAL):** Port_Init (0x00), Port_SetPinDirection (0x01), Port_RefreshPortDirection (0x02), Port_GetVersionInfo (0x03), Port_SetPinMode (0x04) + 7 ma loi DET (0x0A..0x10).
- **Phan cung (STM32F407VG_IP):** Cau hinh RCC_AHB1ENR, MODER, OTYPER, OSPEEDR, PUPDR, AFRL/AFRH, BSRR; chong glitch [SWS_Port_00055]; bao ve SWD PA13/PA14. firmware/Config/Port/src/Port_PBcfg.c cau hinh san 4 LED PD12..PD15 va nut PA0.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
