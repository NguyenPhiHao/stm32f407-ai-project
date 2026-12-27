# MODULE MCAL R25-11: CAN (Module ID 80)
## Kien truc bat buoc: IP-MCAL / IPC_HW / STM32F407VG_IP / Config

## Quy tac tiet kiem token
1. KHONG sua `firmware/Common/`, `firmware/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Can/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (CAN1->MCR, CAN1->MSR, CAN1->BTR, CAN1->TSR, CAN1->RF0R) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="CANDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`firmware/STM32F407VG_IP/Can/` — thuan STM32F407VG, KHONG include `Det.h` hay `IP-MCAL`):**
   - `firmware/STM32F407VG_IP/Can/include/Can_Ip_Types.h`
   - `firmware/STM32F407VG_IP/Can/include/Can_Ip.h`
   - `firmware/STM32F407VG_IP/Can/src/Can_Ip.c`
2. **Lop 2 - IPC Wrapper (`firmware/IPC_HW/Can/` — cau noi giua `IP-MCAL` va `STM32F407VG_IP`):**
   - `firmware/IPC_HW/Can/include/Can_Ipc.h`
   - `firmware/IPC_HW/Can/src/Can_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`firmware/IP-MCAL/Can/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `firmware/IP-MCAL/Can/include/Can_VersionInfo.h`
   - `firmware/IP-MCAL/Can/include/Can_Types.h`
   - `firmware/IP-MCAL/Can/include/Can.h`
   - `firmware/IP-MCAL/Can/src/Can.c`
4. **Generated Config (`firmware/Config/Can/` — dac thu cho STM32F407VG):**
   - `firmware/Config/Can/include/Can_Cfg.h`
   - `firmware/Config/Can/src/Can_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `CAN_MODULE_ID = 80U`.
- **API chuan (IP-MCAL):** Can_Init, Can_DeInit, Can_GetVersionInfo, Can_SetControllerMode, Can_DisableControllerInterrupts, Can_EnableControllerInterrupts, Can_Write, Can_MainFunction_Write, Can_MainFunction_Read, Can_MainFunction_BusOff, Can_MainFunction_Mode.
- **Phan cung (STM32F407VG_IP):** bxCAN CAN1 tren APB1 42MHz, INRQ/INAK & SLEEP/SLAK co timeout, BTR 500kbps, filter bank 0 -> FIFO0.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
