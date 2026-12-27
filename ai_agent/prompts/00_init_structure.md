# PROMPT KHỞI TẠO CẤU TRÚC THƯ MỤC AUTOSAR CLASSIC R25-11 (MCAL 3 LỚP)

## Mục tiêu

Khởi tạo đầy đủ cấu trúc thư mục dự án AUTOSAR Classic Platform R25-11 cho vi điều khiển mục tiêu **`STM32F407VG`** (có thể thay tên MCU khi dùng cho dòng chip khác), tách biệt rõ ràng giữa **App / RTE / BSW / MCAL (3 lớp) / Config / Common / Platform / Build**.

## Cây thư mục bắt buộc phải tạo

```
STM32F407VG/
├── App/                              # Ứng dụng kiểm thử / Entry point (main.c)
│   ├── Inc/
│   └── Src/
├── RTE/                              # Runtime Environment (gen từ ARXML)
│   ├── include/                      # Rte.h, Rte_Type.h, Rte_Main.h
│   └── src/                          # Rte.c
├── BSW/                              # Basic Software (các tầng trên MCAL)
│   ├── Services/                     # System, Memory, Communication, Diagnostic Services
│   │   ├── Os/                       # AUTOSAR OS (Tasks, Alarms, Events, Counters)
│   │   ├── EcuM/                     # ECU State Manager (Startup / Sleep / Shutdown)
│   │   ├── BswM/                     # Basic Software Mode Manager
│   │   ├── Com/                      # Signal-based Communication
│   │   ├── PduR/                     # PDU Router
│   │   ├── CanSm/                    # CAN State Manager
│   │   ├── Dcm/                      # Diagnostic Communication Manager (UDS)
│   │   ├── Dem/                      # Diagnostic Event Manager (DTC)
│   │   └── NvM/                      # NVRAM Manager
│   ├── ECUAL/                        # ECU Abstraction Layer (cách ly sơ đồ mạch PCB)
│   │   ├── IoHwAb/                   # I/O Hardware Abstraction (gọi Port, Dio, Pwm, Adc)
│   │   ├── CanIf/                    # CAN Interface (nằm ngay trên Can MCAL)
│   │   ├── Fee/                      # Flash EEPROM Emulation (nằm trên Fls MCAL)
│   │   └── MemIf/                    # Memory Abstraction Interface
│   └── CDD/                          # Complex Device Drivers (cảm biến/IC đặc thù tốc độ cao)
├── MCAL/                             # Microcontroller Abstraction Layer (3 lớp độc lập)
│   ├── HLD-MCAL/                     # Lớp 1 (HLD): thuần AUTOSAR R25-11, độc lập MCU
│   │   └── <Module>/                 # Port, Dio, Mcu, Gpt, Pwm, Adc, Spi, Can, Fls, Wdg...
│   │       ├── include/              # <Module>.h, <Module>_Types.h, <Module>_VersionInfo.h
│   │       └── src/                  # <Module>.c
│   ├── IPC_MCAL/                     # Lớp 2 (IPC): Wrapper ánh xạ HLD <-> Chip IP
│   │   └── <Module>/
│   │       ├── include/              # <Module>_Ipc.h
│   │       └── src/                  # <Module>_Ipc.c
│   └── IP_MCAL/                      # Lớp 3 (IP): thuần thanh ghi STM32F407VG, không dính AUTOSAR
│       └── <Module>/
│           ├── include/              # <Module>_Ip.h, <Module>_Ip_Types.h
│           └── src/                  # <Module>_Ip.c
├── Config/                           # Generated Configuration (output từ EB tresos / tool gen)
│   ├── ARXML/                        # File mô tả cấu hình ECU (.arxml) làm đầu vào cho tool gen
│   └── <Module>/                     # Port, Dio, Can, CanIf, Com, Os...
│       ├── include/                  # <Module>_Cfg.h
│       └── src/                      # <Module>_PBcfg.c (hoặc <Module>_Lcfg.c)
├── Common/                           # Dùng chung toàn hệ thống (Std_Types.h, MemMap.h, Det.h/.c, ComStack_Types.h)
├── Platform/                         # Kiến trúc CPU (Platform_Types.h, Compiler.h, Compiler_Cfg.h)
└── Build/                            # Hệ thống biên dịch độc lập
    ├── cmake/                        # Toolchain file (arm-none-eabi.cmake)
    ├── CMakeLists.txt                # Build system độc lập
    ├── startup_stm32f407xx.s         # Vector table & Reset_Handler
    └── STM32F407VGTx_FLASH.ld        # Linker script

```

## Quy tắc thực thi

1. Tạo đầy đủ toàn bộ các thư mục trên; đặt file `.gitkeep` trong các thư mục đang trống (`RTE/`, `BSW/`, `Config/ARXML/`) để Git lưu giữ được cấu trúc.

2. Không ghi đè các file mã nguồn đã tồn tại trong `App/`, `MCAL/`, `Config/`, `Common/`, `Platform/`.

3. Đảm bảo `Build/CMakeLists.txt` tự động quét toàn bộ file `.c` và thư mục `include/` của cả `App`, `RTE`, `BSW`, `MCAL/{HLD-MCAL,IPC_MCAL,IP_MCAL}`, `Config`, `Common`, `Platform`.

4. Sau khi tạo xong, chạy kiểm tra biên dịch `cmake -S STM32F407VG/Build -B STM32F407VG/Build/out -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake && cmake --build STM32F407VG/Build/out` đạt **0 lỗi, 0 cảnh báo** và báo cáo lại cây thư mục kết quả.