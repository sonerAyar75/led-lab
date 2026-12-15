# Komut satirindan derleme (istege bagli). CubeIDE bu dosyayi KULLANMAZ.
# CubeIDE'nin Debug ayarlariyla ayni bayraklar. Kullanim: make
TARGET  = LedLab_NucleoF446RE
PREFIX  = arm-none-eabi-
CC      = $(PREFIX)gcc
CXX     = $(PREFIX)g++
SIZE    = $(PREFIX)size
OBJCOPY = $(PREFIX)objcopy
BUILD   = build

CPU   = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
DEFS  = -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx
INCS  = -ICore/Inc -IDrivers/STM32F4xx_HAL_Driver/Inc -IDrivers/STM32F4xx_HAL_Driver/Inc/Legacy -IDrivers/CMSIS/Device/ST/STM32F4xx/Include -IDrivers/CMSIS/Include -I../../core -I../../adapters/stm32
COMMON = $(CPU) $(DEFS) $(INCS) -g3 -O0 -ffunction-sections -fdata-sections -Wall --specs=nano.specs
CFLAGS   = $(COMMON) -std=gnu11
CXXFLAGS = $(COMMON) -std=gnu++17 -fno-exceptions -fno-rtti -fno-use-cxa-atexit -fno-threadsafe-statics
LDFLAGS  = $(CPU) -TSTM32F446RETX_FLASH.ld --specs=nosys.specs --specs=nano.specs -Wl,-Map=$(BUILD)/$(TARGET).map \
           -Wl,--gc-sections -static -Wl,--start-group -lc -lm -lstdc++ -lsupc++ -Wl,--end-group

C_SRC   = $(wildcard Core/Src/*.c) $(wildcard Drivers/STM32F4xx_HAL_Driver/Src/*.c)
CXX_SRC = $(wildcard Core/Src/*.cpp)
ASM_SRC = $(wildcard Core/Startup/*.s)
OBJ = $(addprefix $(BUILD)/,$(C_SRC:.c=.o) $(CXX_SRC:.cpp=.o) $(ASM_SRC:.s=.o))

all: $(BUILD)/$(TARGET).hex

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(CPU) -g3 -x assembler-with-cpp -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJ)
	$(CXX) $^ $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
