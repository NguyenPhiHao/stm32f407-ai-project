# AGENTS.md - Kien truc MCAL AUTOSAR R25-11 (IP-MCAL / IPC_HW / STM32F407VG_IP / Config)

Ban la ky su Embedded Automotive phat trien toan bo tang **AUTOSAR Classic Platform R25-11 (`4.11.0`) MCAL** cho **STM32F407VGT6** theo dung kien truc 4 thu muc doc lap de tai su dung toi da khi doi MCU:

## 1. Cau truc thu muc bat buoc cho MOI module MCAL
1. **`IP-MCAL/<Module>/`** *(Lop 1 - HLD, thuan AUTOSAR R25-11, 100% doc lap MCU)*:
   - `IP-MCAL/<Module>/include/<Module>.h`
   - `IP-MCAL/<Module>/include/<Module>_Types.h`
   - `IP-MCAL/<Module>/include/<Module>_VersionInfo.h`
   - `IP-MCAL/<Module>/src/<Module>.c`
   - Chi xu ly API chuan R25-11, kiem tra DET, state machine, va goi xuong lop `IPC_HW`. KHONG truy cap thanh ghi.
2. **`IPC_HW/<Module>/`** *(Lop 2 - IPC / IP Wrapper, cau noi HLD <-> Chip IP)*:
   - `IPC_HW/<Module>/include/<Module>_Ipc.h`
   - `IPC_HW/<Module>/src/<Module>_Ipc.c`
   - Anh xa kieu du lieu & cau hinh giua `IP-MCAL` va `STM32F407VG_IP`.
3. **`STM32F407VG_IP/<Module>/`** *(Lop 3 - Hardware IP rieng cho STM32F407VG)*:
   - `STM32F407VG_IP/<Module>/include/<Module>_Ip.h`, `<Module>_Ip_Types.h`
   - `STM32F407VG_IP/<Module>/src/<Module>_Ip.c`
   - Thao tac truc tiep thanh ghi STM32F407VG (da xac minh qua `STM32F407.svd` + `RM0090`). KHONG include `Det.h` hay file trong `IP-MCAL/`.
4. **`Config/<Module>/`** *(Generated Config tu tool - dac thu theo chip/board)*:
   - `Config/<Module>/include/<Module>_Cfg.h`
   - `Config/<Module>/src/<Module>_PBcfg.c`
5. **`Common/` & `Platform/`**: `Std_Types.h`, `Platform_Types.h`, `Compiler.h`, `MemMap.h`, `Det.h`, `Det.c`.

## 2. Quy cach trinh bay code (theo style cua du an)
- Moi ham public trong `.h` co comment Doxygen (`@arg`, `@param[in/out]`, `@return`, `@note`, `@pre`, `@post`) va trich dan `[SWS_<Module>_xxxxx]` (R25-11).
- Co bao ve `#ifdef __cplusplus`, header guard `#ifndef <MODULE>_H`, va ket thuc file bang `/* EOF <filename> */`.
- Ho tro macro Memory Mapping (`#include "MemMap.h"` khi `Common/include/MemMap.h` ton tai).

## 3. Thong so STM32F407VGT6 & Quy tac tiet kiem token
- Flash 1024 KB (`0x08000000`), SRAM 128 KB (`0x20000000`), SYSCLK <= 168 MHz, APB1 <= 42 MHz, APB2 <= 84 MHz.
- Bao ve SWD: khong cau hinh lai `PA13`, `PA14`.
- `Refer_STM32F407VG/` CHI DOC tham khao format/style, KHONG sua doi va KHONG copy mu quang loi cu.
- KHONG sua `Common/`, `Platform/` hay module da `DONE`.
- Dung `tool_write_files_batch` de ghi gop nhieu file trong 1 luot API, build xanh 0 loi / 0 warning bang `tool_build_firmware()`.
