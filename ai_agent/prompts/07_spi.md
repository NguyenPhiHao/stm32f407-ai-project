# MODULE MCAL R25-11: SPI (Module ID 83)
## Kien truc bat buoc: MCAL/HLD-MCAL | MCAL/IPC_MCAL | MCAL/IP_MCAL | Config

## Quy tac tiet kiem token
1. KHONG sua `STM32F407VG/Common/`, `STM32F407VG/Platform/` va cac module da `DONE`.
2. Neu `reference/Refer_STM32F407VG/IP-MCAL/Spi/` ton tai, co the doc nhanh 1 file `.h` de bam dung style Doxygen + `MemMap.h` (KHONG copy loi cu).
3. Tra cuu toi da 2-3 thanh ghi (SPI1->CR1, SPI1->CR2, SPI1->SR, SPI1->DR) va toi da 1-2 lan `tool_search_autosar(..., doc_filter="SPIHandlerDriver")`.
4. Dung `tool_write_files_batch` ghi gop thanh 2 dot de tiet kiem token.

## Cay file bat buoc
1. **Lop 3 - Chip IP (`STM32F407VG/MCAL/IP_MCAL/Spi/` — thuan STM32F407VG, KHONG include `Det.h` hay `MCAL/HLD-MCAL`):**
   - `STM32F407VG/MCAL/IP_MCAL/Spi/include/Spi_Ip_Types.h`
   - `STM32F407VG/MCAL/IP_MCAL/Spi/include/Spi_Ip.h`
   - `STM32F407VG/MCAL/IP_MCAL/Spi/src/Spi_Ip.c`
2. **Lop 2 - IPC Wrapper (`STM32F407VG/MCAL/IPC_MCAL/Spi/` — cau noi giua `MCAL/HLD-MCAL` va `MCAL/IP_MCAL`):**
   - `STM32F407VG/MCAL/IPC_MCAL/Spi/include/Spi_Ipc.h`
   - `STM32F407VG/MCAL/IPC_MCAL/Spi/src/Spi_Ipc.c`
3. **Lop 1 - AUTOSAR HLD (`STM32F407VG/MCAL/HLD-MCAL/Spi/` — 100% doc lap MCU, dung Doxygen + `MemMap.h`):**
   - `STM32F407VG/MCAL/HLD-MCAL/Spi/include/Spi_VersionInfo.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Spi/include/Spi_Types.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Spi/include/Spi.h`
   - `STM32F407VG/MCAL/HLD-MCAL/Spi/src/Spi.c`
4. **Generated Config (`STM32F407VG/Config/Spi/` — dac thu cho STM32F407VG):**
   - `STM32F407VG/Config/Spi/include/Spi_Cfg.h`
   - `STM32F407VG/Config/Spi/src/Spi_PBcfg.c`

## Yeu cau ky thuat (AUTOSAR R25-11 `4.11.0`)
- **Module ID:** `SPI_MODULE_ID = 83U`.
- **API chuan (IP-MCAL):** Spi_Init, Spi_DeInit, Spi_WriteIB, Spi_ReadIB, Spi_SetupEB, Spi_SyncTransmit, Spi_GetStatus, Spi_GetJobResult, Spi_GetSequenceResult, Spi_GetVersionInfo.
- **Phan cung (STM32F407VG_IP):** SPI1/SPI2 Master (MSTR=1, SSM=1, SSI=1), 4 mode CPOL/CPHA, kiem tra TXE/RXNE/BSY co timeout.

## Nghiem thu
Chay `tool_build_firmware()` dat **0 loi, 0 warning**. Tra loi ngan gon cay file 4 lop va ket qua build.
