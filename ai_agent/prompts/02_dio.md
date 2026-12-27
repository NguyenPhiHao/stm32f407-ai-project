# MODULE MCAL R25-11: DIO (Module ID 120)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `firmware/Common/`, `firmware/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Dio/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (GPIOD->IDR, GPIOD->ODR, GPIOD->BSRR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="DIODriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`firmware/STM32F407VG_IP/Dio/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `firmware/STM32F407VG_IP/Dio/include/Dio_Ip_Types.h`
   - `firmware/STM32F407VG_IP/Dio/include/Dio_Ip.h`
   - `firmware/STM32F407VG_IP/Dio/src/Dio_Ip.c`
2. **Lop 2 - IPC Wrapper (`firmware/IPC_HW/Dio/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `firmware/IPC_HW/Dio/include/Dio_Ipc.h`
   - `firmware/IPC_HW/Dio/src/Dio_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`firmware/IP-MCAL/Dio/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `firmware/IP-MCAL/Dio/include/Dio_VersionInfo.h`
   - `firmware/IP-MCAL/Dio/include/Dio_Types.h`
   - `firmware/IP-MCAL/Dio/include/Dio.h`
   - `firmware/IP-MCAL/Dio/src/Dio.c`
4. **Generated Config (`firmware/Config/Dio/` — dac thu cho STM32F407VG):**
   - `firmware/Config/Dio/include/Dio_Cfg.h`
   - `firmware/Config/Dio/src/Dio_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `DIO_MODULE_ID = 120U`.
- **API chuan (IP-MCAL):** Dio_ReadChannel, Dio_WriteChannel, Dio_ReadPort, Dio_WritePort, Dio_ReadChannelGroup, Dio_WriteChannelGroup, Dio_FlipChannel, Dio_GetVersionInfo, Dio_MaskedWritePort (co dieu kien DIO_MASKEDWRITEPORT_API) + DET (0x0A, 0x14, 0x1F, 0x20).
- **Phan cung (STM32F407VG_IP):** Doc IDR va ghi atomic bang BSRR, khong anh huong chan khac tren cung port.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
