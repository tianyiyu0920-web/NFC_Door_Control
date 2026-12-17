TARGET := nfc_pn532
CROSS_COMPILE := arm-none-eabi-

CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
OBJDUMP := $(CROSS_COMPILE)objdump
SIZE := $(CROSS_COMPILE)size

INCDIRS := 	projects \
			core \
			bsp/clk \
			bsp/timer \
			bsp/oled_i2c \
			bsp/led \
			bsp/key \
			bsp/flash_interal \
			bsp/spi_pn532 \
			bsp/boot \
			bsp/key_organize \
			bsp/iwdg \
			cmsis \
			driver \
			driver/stm32_hal/Inc

SRCDIRS :=	projects \
			core \
			bsp/clk \
			bsp/timer \
			bsp/oled_i2c \
			bsp/led \
			bsp/key \
			bsp/flash_interal \
			bsp/spi_pn532 \
			bsp/boot \
			bsp/key_organize \
			bsp/iwdg \
			driver \
			driver/stm32_hal/Src

INCLUDE := $(patsubst %, -I %,$(INCDIRS))

SFILES := $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.s))
CFILES := $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))

SFILESNODIR := $(notdir $(SFILES))
CFILESNODIR := $(notdir $(CFILES))

SOBJSNODIR := $(SFILESNODIR:.s=.o)
COBJSNODIR := $(CFILESNODIR:.c=.o)

SOBJS	:= $(addprefix objs/, $(SOBJSNODIR))
COBJS	:= $(addprefix objs/, $(COBJSNODIR))

OBJS   := $(SOBJS) $(COBJS)

VPATH := $(SRCDIRS)

MCU := -mcpu=cortex-m3 -mthumb
DEFS := -DSTM32F103xB
CFLAGS := $(MCU) $(DEFS) $(INCLUDE) -Wall -O0 -g -ffunction-sections -fdata-sections
ASFLAGS := $(MCU) -Wall -g
LDFLAGS := $(MCU) -TSTM32F103.ld -nostdlib -Wl,--gc-sections -Wl,-Map=$(TARGET).map

.PHONY:all
all: $(TARGET).elf

$(TARGET).elf:$(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^
	$(OBJCOPY) -O binary -S $@ $(TARGET).bin
	$(OBJDUMP) -D $@ > $(TARGET).dis
	$(SIZE) $@

$(SOBJS): objs/%.o: %.s
	$(CC) $(ASFLAGS) -c -o $@ $<

$(COBJS): objs/%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

.PHONY: clean
.PHONY: flash
clean:
	rm -rf $(OBJS) $(TARGET).elf $(TARGET).bin $(TARGET).dis $(TARGET).map

flash:
	STM32_Programmer_CLI -c port=SWD -w $(TARGET).bin 0x08000000 -v -rst
