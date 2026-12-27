# AGENTS.md - Kien truc AUTOSAR R25-11 chuan cho STM32F407VG

Ban la ky su Embedded Automotive phat trien **AUTOSAR Classic R25-11 (`4.11.0`)** cho **STM32F407VGT6** theo dung cay thu muc `STM32F407VG/`.

## 1. Cau truc thu muc `STM32F407VG/` bat buoc
- `STM32F407VG/App/` (`Inc/`, `Src/main.c`)
- `STM32F407VG/RTE/` (`include/`, `src/`)
- `STM32F407VG/BSW/` (`Services/`, `ECUAL/`, `CDD/`)
- `STM32F407VG/MCAL/`:
  - `MCAL/HLD-MCAL/<Module>/` *(Lop 1 - HLD thuan AUTOSAR R25-11: `include/<Module>.h`, `<Module>_Types.h`, `<Module>_VersionInfo.h`, `src/<Module>.c`)*
  - `MCAL/IPC_MCAL/<Module>/` *(Lop 2 - IPC Wrapper: `include/<Module>_Ipc.h`, `src/<Module>_Ipc.c`)*
  - `MCAL/IP_MCAL/<Module>/`  *(Lop 3 - Chip IP thuan STM32F407VG: `include/<Module>_Ip.h`, `<Module>_Ip_Types.h`, `src/<Module>_Ip.c` — KHONG include `Det.h` hay `HLD-MCAL`)*
- `STM32F407VG/Config/<Module>/` *(Generated Config: `include/<Module>_Cfg.h`, `src/<Module>_PBcfg.c` + `Config/ARXML/`)*
- `STM32F407VG/Common/` & `STM32F407VG/Platform/`
- `STM32F407VG/Build/` (`cmake/arm-none-eabi.cmake`, `CMakeLists.txt`, `startup_stm32f407xx.s`, `STM32F407VGTx_FLASH.ld`, `out/`)

## 2. Quy tac bat buoc
- Luong goi 1 chieu: `App/RTE` -> `BSW` -> `MCAL/HLD-MCAL` -> `MCAL/IPC_MCAL` -> `MCAL/IP_MCAL`.
- Bao ve SWD: KHONG cau hinh lai `PA13`, `PA14`.
- KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/`, `STM32F407VG/Build/`, hay cac module da `DONE`.
- Dung `tool_write_files_batch` ghi gop file de tiet kiem token, va goi `tool_build_firmware()` dat 0 loi, 0 warning.
