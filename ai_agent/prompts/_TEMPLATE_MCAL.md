# MODULE MCAL R25-11: <MODULE> (Module ID <ID>)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `firmware/Common/`, `firmware/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/<Module>/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (vd: RCC->AHB1ENR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="<DocFilter>")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`firmware/STM32F407VG_IP/<Module>/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `firmware/STM32F407VG_IP/<Module>/include/<Module>_Ip_Types.h`
   - `firmware/STM32F407VG_IP/<Module>/include/<Module>_Ip.h`
   - `firmware/STM32F407VG_IP/<Module>/src/<Module>_Ip.c`
2. **Lop 2 - IPC Wrapper (`firmware/IPC_HW/<Module>/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `firmware/IPC_HW/<Module>/include/<Module>_Ipc.h`
   - `firmware/IPC_HW/<Module>/src/<Module>_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`firmware/IP-MCAL/<Module>/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `firmware/IP-MCAL/<Module>/include/<Module>_VersionInfo.h`
   - `firmware/IP-MCAL/<Module>/include/<Module>_Types.h`
   - `firmware/IP-MCAL/<Module>/include/<Module>.h`
   - `firmware/IP-MCAL/<Module>/src/<Module>.c`
4. **Generated Config (`firmware/Config/<Module>/` — dac thu cho STM32F407VG):**
   - `firmware/Config/<Module>/include/<Module>_Cfg.h`
   - `firmware/Config/<Module>/src/<Module>_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `<MODULE>_MODULE_ID = <ID>U`.
- **API chuan (IP-MCAL):** Liet ke API chuan SWS R25-11 + DET
- **Phan cung (STM32F407VG_IP):** Mo ta thanh ghi RM0090

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
