# Komut satirindan derleme (istege bagli). Microchip Studio bu dosyayi KULLANMAZ.
# Kullanim: make  |  make flash PORT=COM3  |  make clean
MCU     = atmega328p
F_CPU   = 16000000UL
PORT   ?= COM3
TARGET  = LedLabUno
CXX     = avr-g++
OBJCOPY = avr-objcopy
SIZE    = avr-size
AVRDUDE = avrdude
SRC = main.cpp timer0.cpp cxx_support.cpp
OBJ = $(SRC:.cpp=.o)
INC = -I../../core -I../../adapters/avr
CXXFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu++14 \
           -fno-exceptions -fno-rtti -fno-threadsafe-statics \
           -ffunction-sections -fdata-sections -Wall -Wextra $(INC)
LDFLAGS  = -mmcu=$(MCU) -Wl,--gc-sections
all: $(TARGET).hex
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(TARGET).elf: $(OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^
	$(SIZE) $@
$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@
flash: $(TARGET).hex
	$(AVRDUDE) -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:$<:i
clean:
	-rm -f *.o *.elf *.hex
.PHONY: all flash clean
