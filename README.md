# led-lab — Üç kartta aynı çekirdek

Çekirdekteki iş kuralları (`core/`) üç kartta değişmeden çalışır. Nucleo ve Uno tek LED'i `Blinker` ile 500 ms'de bir yakıp söndürür; Discovery dört LED'ini `Chaser` ile sırayla yakar (koşan ışık):

| Kart | Proje | IDE | LED |
| --- | --- | --- | --- |
| Nucleo-F446RE | `boards/nucleo_f446re` | STM32CubeIDE | LD2 (yeşil), PA5 |
| STM32F4-Discovery (F407VG) | `boards/f4_discovery` | STM32CubeIDE | LD4, LD3, LD5, LD6 (PD12–PD15), koşan ışık |
| Arduino Uno (ATmega328P) | `boards/arduino_uno` | Microchip Studio | "L" LED'i, D13 = PB5 |

## Klasör yapısı

```text
led-lab/
├── core/                    Donanımdan bağımsız çekirdek (ILed.h, Blinker.h, Chaser.h)
├── adapters/
│   ├── stm32/Stm32GpioLed.h İki STM32 kartı ortak kullanır
│   └── avr/AvrPinLed.h      Arduino Uno, register seviyesi
├── boards/
│   ├── nucleo_f446re/       STM32CubeIDE projesi
│   ├── f4_discovery/        STM32CubeIDE projesi
│   └── arduino_uno/         Microchip Studio projesi
├── tests/                   PC'de çalışan birim testler (GoogleTest)
└── CMakeLists.txt           Sadece PC testleri için
```

**Önemli:** Kart projeleri `core/` ve `adapters/` klasörlerine göreli yolla (`../../core`) bakar. Bu yüzden `led-lab` klasörünün iç yapısını değiştirme; klasörün tamamını istediğin yere (ör. `C:\dev\led-lab`) taşıyabilirsin.

---

## 1. Nucleo-F446RE ve STM32F4-Discovery (STM32CubeIDE)

### Projeleri içe aktarma (bir kerelik)

1. STM32CubeIDE'yi aç, herhangi bir çalışma klasörü (workspace) seç.
2. *File → Import → General → Existing Projects into Workspace → Next*.
3. *Select root directory* kısmında `led-lab\boards` klasörünü seç. İki proje listelenir: `LedLab_NucleoF446RE` ve `LedLab_F4Discovery`.
4. **"Copy projects into workspace" kutusu İŞARETSİZ kalsın.** İşaretlenirse projeler kopyalanır, `core/` klasörüne giden göreli yollar kırılır.
5. *Finish*.

Proje ağacında `led_core` ve `led_adapters_stm32` adında, üzerinde küçük bir ok işareti olan iki klasör görürsün. Bunlar `led-lab\core` ve `led-lab\adapters\stm32` klasörlerine bağlantıdır; kopyası değildir.

### Derleme ve yükleme

1. Proje adına sağ tık → *Build Project* (ya da çekiç simgesi).
2. Kartı USB ile bağla (ST-LINK kartın üzerinde).
3. Proje adına sağ tık → *Run As → STM32 C/C++ Application*. İlk seferde açılan pencerede *OK* de.
4. Nucleo'da LED yarım saniyede bir yanıp söner. Discovery'de dört LED 150 ms aralıkla saat yönünde sırayla yanar.

Adım adım izlemek için *Debug As → STM32 C/C++ Application*.

### Projede neler var

| Dosya | Görevi |
| --- | --- |
| `Core/Src/main.c` | HAL başlatma, saat ayarı, sonra `App_Run()` çağrısı. C olarak kalır. |
| `Core/Src/app.cpp` | Uygulamanın kendisi. Nucleo: bir LED + `Blinker`. Discovery: dört LED + `Chaser`. Hangi pinde kaç LED olduğunu sadece bu dosya bilir. |
| `Core/Src/stm32f4xx_it.c` | Kesmeler. `SysTick_Handler` → `HAL_IncTick()`, `HAL_GetTick()` buradan beslenir. |
| `Core/Inc/stm32f4xx_hal_conf.h` | Sadece gereken HAL modülleri açık: GPIO, RCC, PWR, FLASH, CORTEX, DMA, EXTI. |
| `Core/Startup/*.s`, `*.ld` | Başlangıç kodu ve bellek haritası (ST'nin örnek projelerinden). |
| `Drivers/` | ST HAL ve CMSIS dosyalarının gereken alt kümesi. |
| `Makefile` | İsteğe bağlı komut satırı derlemesi. CubeIDE bu dosyayı kullanmaz. |

Saat ayarları: Nucleo 180 MHz (HSI + PLL), Discovery 168 MHz (8 MHz HSE + PLL).

---

## 2. Arduino Uno (Microchip Studio)

### Açma ve derleme

1. `boards\arduino_uno\LedLabUno.atsln` dosyasına çift tıkla.
2. *Build → Build Solution* (F7). Çıktı `boards\arduino_uno\Debug\LedLabUno.hex`.

Solution Explorer'da `core` ve `adapters\avr` klasörleri görünür; içlerindeki dosyalar `led-lab\core` klasöründeki dosyaların kendisidir (bağlantı).

### Karta yükleme (avrdude ile, bir kerelik ayar)

Microchip Studio, Arduino'nun bootloader'ı üzerinden yükleme yapamaz; bunun için Arduino IDE ile gelen `avrdude` kullanılır.

1. `avrdude.exe` dosyasını bul. Arduino IDE 2 ile genelde şurada olur:
   `C:\Users\<kullanıcı>\AppData\Local\Arduino15\packages\arduino\tools\avrdude\<sürüm>\bin\avrdude.exe`
   Aynı sürüm klasöründe `etc\avrdude.conf` dosyası bulunur.
2. Microchip Studio'da *Tools → External Tools → Add*.
3. Alanları doldur:
   - **Title:** `Arduino Uno'ya yükle (COM3)`
   - **Command:** `avrdude.exe` dosyasının tam yolu
   - **Arguments:**
     ```text
     -C "<avrdude.conf tam yolu>" -p atmega328p -c arduino -P COM3 -b 115200 -U flash:w:"$(ProjectDir)Debug\$(TargetName).hex":i
     ```
   - **Use Output window** kutusunu işaretle.
4. *OK*. Artık *Tools* menüsünde bu komut var: önce derle, sonra bu komutla yükle.

COM portunu Aygıt Yöneticisi'nden ya da Arduino IDE'den öğrenebilirsin; farklıysa `COM3` yerine onu yaz.

### Komut satırından (isteğe bağlı)

`boards\arduino_uno` klasöründe: `make`, ardından `make flash PORT=COM3`. (`make`, `avr-g++` ve `avrdude` PATH'te olmalı.)

### Arduino'ya özel notlar

- `cxx_support.cpp`: avr-gcc'nin kütüphanesinde olmayan C++ destek fonksiyonları (sanal yıkıcının istediği `operator delete`). Silme; silersen bağlama hatası alırsın.
- Projede `-fpack-struct` kapalı. Microchip Studio yeni projelerde bunu açık getirir, ama referans içeren C++ sınıflarında uyarı üretir.
- `-std=gnu++14` kullanıldı; Microchip Studio'nun avr-gcc 5.4 sürümü C++17'yi tam desteklemez.

---

## 3. PC testleri (Visual Studio)

1. Visual Studio → *File → Open → Folder* → `led-lab` klasörü.
2. CMake yapılandırması kendiliğinden çalışır (ilk seferde GoogleTest indirilir, internet gerekir).
3. *Build → Build All*, sonra *Test → Test Explorer → Run All*. 12 test geçmeli (5 `Blinker`, 7 `Chaser`).

Komut satırından:

```text
cd led-lab
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

---

## Yeni bir davranış eklemek

Örnek: `Chaser` (koşan ışık).

1. Davranış bir iş kuralıysa `core/` klasörüne yeni bir sınıf olarak yazılır (`core/Chaser.h`). Sadece `ILed` arayüzünü kullanır; pin ya da port bilmez.
2. Testi `tests/` klasörüne yazılır (`tests/ChaserTests.cpp`) ve `tests/CMakeLists.txt` içindeki `add_executable` listesine eklenir.
3. Hangi kartta kullanılacaksa o kartın `app.cpp` dosyası LED'leri oluşturup sınıfa verir. Diğer kartlar etkilenmez.

`Chaser` avr-gcc ile de derlendi; Uno'ya harici LED'ler takılırsa aynı sınıf orada da kullanılabilir.

## Doğrulama durumu

| Parça | Nasıl doğrulandı | Sonuç |
| --- | --- | --- |
| PC testleri | GCC + GoogleTest 1.15.2 | 12/12 geçti |
| Nucleo-F446RE | arm-none-eabi-gcc 13.2, CubeIDE ile aynı bayraklar (`Makefile`) | Uyarısız derlendi, 8,4 KB flash |
| STM32F4-Discovery | Aynı şekilde | Uyarısız derlendi, 7,7 KB flash |
| Arduino Uno | avr-gcc 7.3, Microchip Studio ile aynı bayraklar | Uyarısız derlendi, 1,3 KB flash |
| Arduino Uno çalışma | simavr simülatörü, 3,2 saniye | PB5 tam 500 ms'de bir değişti |

Proje dosyaları (`.project`, `.cproject`, `.atsln`, `.cppproj`) bu ortamda IDE ile açılamadı. İlk açılışta IDE bir ayarı farklı yorumlarsa, en olası iki nokta ve çözümleri:

- **CubeIDE `Stm32GpioLed.h` ya da `Blinker.h` bulunamadı derse:** Proje → *Properties → C/C++ Build → Settings → MCU G++ Compiler → Include paths* listesinde `../../../core` ve `../../../adapters/stm32` satırlarının olduğunu kontrol et.
- **Microchip Studio `Blinker.h` bulunamadı derse:** Proje → *Properties → Toolchain → AVR/GNU C++ Compiler → Directories* listesinde `../../../core` ve `../../../adapters/avr` satırlarının olduğunu kontrol et.

## Lisanslar

`boards/*/Drivers` altındaki ST HAL ve CMSIS dosyaları, başlangıç kodları ve linker betikleri STMicroelectronics ve Arm'a aittir; lisans dosyaları ilgili klasörlerdedir. Geri kalan kod [MIT Lisansı](LICENSE) ile dağıtılır.
