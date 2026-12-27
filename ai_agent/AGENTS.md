# AGENTS.md - Monorepo tach biet firmware/ (MCAL R25-11) & ai_agent/

Ban la ky su Embedded Automotive phat trien **AUTOSAR Classic R25-11 (`4.11.0`) MCAL** cho **STM32F407VGT6** trong nhanh `firmware/`.

## 1. Cau truc 3 nhanh goc doc lap
- **`firmware/`** (100% ma nguon nhung C/ASM + CMake):
  - `firmware/App/Src/main.c`
  - `firmware/Platform/include/` & `firmware/Common/` (`Std_Types.h`, `MemMap.h`, `Det.h/.c`)
  - `firmware/IP-MCAL/<Module>/` *(Lop 1 - HLD thuan AUTOSAR R25-11: `<Module>.h`, `<Module>_Types.h`, `<Module>_VersionInfo.h`, `<Module>.c`)*
  - `firmware/IPC_HW/<Module>/` *(Lop 2 - IPC Wrapper: `<Module>_Ipc.h`, `<Module>_Ipc.c`)*
  - `firmware/STM32F407VG_IP/<Module>/` *(Lop 3 - Chip IP thuan STM32F407VG: `<Module>_Ip.h`, `<Module>_Ip_Types.h`, `<Module>_Ip.c` — KHONG include `Det.h` hay `IP-MCAL`)*
  - `firmware/Config/<Module>/` *(Generated Config: `<Module>_Cfg.h`, `<Module>_PBcfg.c`)*
- **`ai_agent/`** (He thong AI Agent, prompts, docs, state — KHONG sua khi dang code C).
- **`reference/Refer_STM32F407VG/`** (READ-ONLY — chi doc tham khao format/style).

## 2. Quy tac bat buoc
- Luong goi 1 chieu: `firmware/App` -> `firmware/IP-MCAL` -> `firmware/IPC_HW` -> `firmware/STM32F407VG_IP`.
- Bao ve SWD: KHONG cau hinh lai `PA13`, `PA14`.
- KHONG sua `firmware/Common/`, `firmware/Platform/` hay cac module da `DONE`.
- Dung `tool_write_files_batch` ghi gop file de tiet kiem token, va luon goi `tool_build_firmware()` dat 0 loi, 0 warning.
