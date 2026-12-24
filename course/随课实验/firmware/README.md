# Vector 最小固件

下载并解压[完整实验包](https://github.com/ImChong/PCB_Study/releases/download/pcb-lab-v1/PCB_Labs.zip)，在解压后的 `随课实验/firmware/` 目录运行 `bash build.sh`。如果要编译仓库里的代码，将环境变量 `SDK` 设为实验包中 `随课实验/firmware/sdk` 的绝对路径。

需要 Bash、GNU Arm Embedded GCC、Binutils 和 Newlib 头文件。可将工具链加入 PATH，或把 `TOOL` 指向含 `usr/bin` 和 `usr/include/newlib` 的工具链目录。

程序按复位默认 HSI16 设计。观察变量 checkpoint，从点灯、115200 8N1 串口回显，到 SPI 读 WHO_AM_I 和经典 CAN 帧内部环回。串口收到的实际日志才能作为结果。程序中的成功字符串只用于判定分支。内部环回不能验证收发器、线束、应答节点或 CAN FD 的外部收发。

保留了 [ST HAL](https://github.com/STMicroelectronics/stm32g4xx-hal-driver)、[ST 器件支持](https://github.com/STMicroelectronics/cmsis-device-g4) 与 [Arm CMSIS](https://github.com/ARM-software/CMSIS_5) 的原始文件头及许可。脚本仅编译链接，未附带烧录命令。本教学示例未经目标硬件验证。
