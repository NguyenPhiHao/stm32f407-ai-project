# MODULE MCAL R25-11: <MODULE> (Module ID <ID>)
## Kien truc bat buoc: MCAL/HLD-MCAL | MCAL/IPC_MCAL | MCAL/IP_MCAL | Config

## Quy tac tiet kiem token
1. KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/<Module>/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (vd: RCC->AHB1ENR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="<DocFilter>")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG/MCAL/IP_MCAL/<Module>/` — thuan STM32F407VG, KHONG include `Det.h` hay `MCAL/HLD-MCAL`):**
   - `STM32F407VG/MCAL/IP_MCAL/<Module>/include/<Module>_Ip_Types.h`
   - `STM32F407VG/MCAL/IP_MCAL/<Module>/include/<Module>_Ip.h`
   - `STM32F407VG/MCAL/IP_MCAL/<Module>/src/<Module>_Ip.c`
2. **Lop 2 - IPC Wrapper (`STM32F407VG/MCAL/IPC_MCAL/<Module>/` — cau noi giua `MCAL/HLD-MCAL` va `MCAL/IP_MCAL`):**
   - `STM32F407VG/MCAL/IPC_MCAL/<Module>/include/<Module>_Ipc.h`
   - `STM32F407VG/MCAL/IPC_MCAL/<Module>/src/<Module>_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`STM32F407VG/MCAL/HLD-MCAL/<Module>/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `STM32F407VG/MCAL/HLD-MCAL/<Module>/include/<Module>_VersionInfo.h`
   - `STM32F407VG/MCAL/HLD-MCAL/<Module>/include/<Module>_Types.h`
   - `STM32F407VG/MCAL/HLD-MCAL/<Module>/include/<Module>.h`
   - `STM32F407VG/MCAL/HLD-MCAL/<Module>/src/<Module>.c`
4. **Generated Config (`STM32F407VG/Config/<Module>/` — dac thu cho STM32F407VG):**
   - `STM32F407VG/Config/<Module>/include/<Module>_Cfg.h`
   - `STM32F407VG/Config/<Module>/src/<Module>_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `<MODULE>_MODULE_ID = <ID>U`.
- **API chuan (IP-MCAL):** Liet ke API chuan SWS R25-11 + DET
- **Phan cung (STM32F407VG_IP):** Mo ta thanh ghi RM0090

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
