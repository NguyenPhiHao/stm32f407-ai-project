# MODULE MCAL R25-11: <MODULE> (Module ID <ID>)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `Common/`, `Platform/` va cac module da `DONE`.
2. Neu `Refer_STM32F407VG/IP-MCAL/<Module>/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (vd: RCC->AHB1ENR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="<DocFilter>")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG_IP/<Module>/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `STM32F407VG_IP/<Module>/include/<Module>_Ip_Types.h`
   - `STM32F407VG_IP/<Module>/include/<Module>_Ip.h`
   - `STM32F407VG_IP/<Module>/src/<Module>_Ip.c`
2. **Lop 2 - IPC Wrapper (`IPC_HW/<Module>/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `IPC_HW/<Module>/include/<Module>_Ipc.h`
   - `IPC_HW/<Module>/src/<Module>_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`IP-MCAL/<Module>/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `IP-MCAL/<Module>/include/<Module>_VersionInfo.h`
   - `IP-MCAL/<Module>/include/<Module>_Types.h`
   - `IP-MCAL/<Module>/include/<Module>.h`
   - `IP-MCAL/<Module>/src/<Module>.c`
4. **Generated Config (`Config/<Module>/` — dac thu cho STM32F407VG):**
   - `Config/<Module>/include/<Module>_Cfg.h`
   - `Config/<Module>/src/<Module>_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `<MODULE>_MODULE_ID = <ID>U`.
- **API chuan (IP-MCAL):** Liet ke API chuan SWS R25-11 + DET
- **Phan cung (STM32F407VG_IP):** Mo ta thanh ghi RM0090

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
