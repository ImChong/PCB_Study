#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
SDK=${SDK:-./sdk}
if [ ! -f "$SDK/hal/Inc/stm32g4xx_hal.h" ]; then echo "Set SDK as described in README.md"; exit 2; fi
SDK=$(cd "$SDK" && pwd)
TOOL=${TOOL:-../../../build/fw/tool}
if [ -d "$TOOL/usr/bin" ]; then TOOL=$(cd "$TOOL" && pwd); export PATH="$TOOL/usr/bin:$PATH"; fi
H=$SDK/hal
D=$SDK/device
cp "$H/Inc/stm32g4xx_hal_conf_template.h" stm32g4xx_hal_conf.h
arm-none-eabi-gcc -DSTM32G431xx -DUSE_HAL_DRIVER -mcpu=cortex-m4 -mthumb -Os -ffreestanding -fno-builtin -ffunction-sections -fdata-sections -nostdlib \
 -I. -I"$H/Inc" -I"$D/Include" -I"$SDK/cmsis" -I"$TOOL/usr/include/newlib" \
 main.c "$H"/Src/stm32g4xx_hal{,_cortex,_gpio,_uart,_uart_ex,_rcc,_rcc_ex,_spi,_spi_ex,_fdcan,_dma,_pwr,_pwr_ex}.c \
 "$D"/Source/Templates/system_stm32g4xx.c "$D"/Source/Templates/gcc/startup_stm32g431xx.s \
 -Wl,--gc-sections -Tmem.ld -lgcc -o vector.elf
arm-none-eabi-size vector.elf
