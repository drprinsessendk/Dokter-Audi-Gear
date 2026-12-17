# Dokter Audi Gear

A DIY digital gear knob display project using an Arduino Nano and a round ST7789 TFT display. The project includes an offline design generator, ready-to-use firmware for the Audi A3 six-speed manual gearbox, and a complete installation guide.

<p align="center">
  <img src="assets/AudiA3_v7_6_Animation.gif" alt="Preview of the Audi A3 startup animation and gear pattern" width="360">
</p>

The GIF is a computer simulation of version 7.6, not a recording of the physical display.

## Features

- A shared startup animation featuring the Audi rings, red arcs, light effects, and the selected model name, without a model year.
- More than 40 Audi models, plus custom model names.
- Four-, five-, six-, and seven-speed manual gear patterns, selectable reverse gear positions, and automatic transmission layouts.
- Editable letters, numbers, lines, sizes, colors, and logo position.
- Automatic switching between white Audi rings and the classic red Audi wordmark every minute.
- Light sweep every 10 seconds (red across the rings and white across the wordmark).
- Save and open JSON designs, preview the animation, and export Arduino code or a ZIP directly from the generator.

**Note:** This is a decorative, static gear pattern. It does not detect the currently selected gear or read or control the transmission or CAN bus.

## 1. Required components

| Component | Quantity | Notes |
| --- | ---: | --- |
| Arduino Nano-compatible mini board | 1 | ATmega328P; the specific board must have a compatible pinout. |
| Round TFT display | 1 | ST7789; the display used in this project has a visible area of 240 × 198 pixels. |
| USB data cable | 1 | Must fit the board and support data transfer, not just charging. |
| Jumper wires | As needed | For power, ground, and SPI signals. |
| Logic-level conversion and suitable power supply | As needed | For a 3.3 V display and 5 V Nano, use an appropriate 5 V to 3.3 V solution for the SPI signals. |
| Mounting hardware, insulation, and enclosure | As needed | For secure mounting without interfering with gear selection. |

The two original product links used for this project:

- [AliExpress – product 1](https://www.aliexpress.com/item/1005006258472043.html)
- [AliExpress – product 2](https://www.aliexpress.com/item/1005009644474209.html)

Product variants may change. Check the controller, signal voltage, connector, and pin labels before purchasing. These are the original project references, not verified current offers.

## 2. Wiring

Disconnect USB power before connecting or changing any wires. Follow the markings on your specific board and display rather than relying on wire colors.

| Display signal | Arduino Nano | Function |
| --- | --- | --- |
| GND | GND | Common ground |
| VCC / VIN | Module's specified power supply | Consult the manufacturer's specifications |
| SCL / SCK / CLK | D13 | SPI clock |
| SDA / SDI / MOSI | D11 | SPI data |
| RES / RST | D8 | Reset |
| DC / A0 / RS | D9 | Data/command |
| CS | D10 | Chip select |
| BL / BLK / LED | As specified by the module | Backlight, if a separate pin is present |

```mermaid
flowchart LR
  USB["5 V USB power"] --> Nano["Arduino Nano"]
  Nano -->|"D13 SCK · D11 MOSI · D8 RST · D9 DC · D10 CS"| Level["Logic-level conversion if required"]
  Level --> TFT["ST7789 TFT"]
  Nano -->|"Common GND"| TFT
  Supply["Power supply per display datasheet"] --> TFT
```

The classic Nano uses 5 V logic. Many TFT modules operate at 3.3 V, while some breakout boards include built-in voltage regulation and logic-level conversion. **Do not assume your display is 5 V-tolerant.** A 3.3 V power output does not make the Nano's other signals 3.3 V. If the specifications are unclear, have the module identified before connecting it. Do not use an ordinary digital pin as a backlight power supply.

References: [Arduino Nano – documentation and pinout](https://docs.arduino.cc/hardware/nano/). [Adafruit ST7789 breakout – example of module-specific pin and power requirements](https://learn.adafruit.com/adafruit-1-14-240x135-color-tft-breakout/pinouts).

## 3. Install Arduino IDE

1. Download and install [Arduino IDE 2](https://www.arduino.cc/en/software).
2. Connect the Nano using a USB data cable.
3. Open **Boards Manager**, search for `Arduino AVR Boards`, and install the package.
4. Open **Library Manager** (the books icon) and install:
   - **Adafruit GFX Library**
   - **Adafruit ST7735 and ST7789 Library**
   - **Adafruit BusIO** (often installed automatically as a dependency)
5. Select **Tools → Board → Arduino AVR Boards → Arduino Nano**.
6. Select **Tools → Processor → ATmega328P**.
7. Select the correct COM port under **Tools → Port** (COM3 was used on the development PC; yours may differ).
8. If the board requires a USB-to-serial driver, identify the chip first (e.g. CH340/CH341 or FTDI) and download the driver from its manufacturer: [WCH](https://www.wch.cn/downloads/CH341SER_EXE.html) / [FTDI](https://ftdichip.com/drivers/vcp-drivers/). Do not install an arbitrary driver.

## 4. Test the display

Download the project using **Code → Download ZIP**, extract the entire archive, and open [DisplayTest_v3.ino](tools/DisplayTest_v3/DisplayTest_v3.ino) from its folder. Click **Upload**.

The test first displays red, green, and blue, followed by TOP, BOT, and a large number 3. This is only a display test, not the finished gear knob design.

The following settings work for the display variant used in this project:

```cpp
Adafruit_ST7789 tft(10, 9, 8);
tft.init(240, 320);
tft.setRotation(2);
```

Although the visible display area is 240 × 198, the controller is addressed as 240 × 320 here to obtain the correct image. Other panel variants may require different rotation or offset settings.

## 5. Choose your design

### Use the generator

1. Extract the downloaded repository.
2. Open [Dokter_Audi_Gear.html](generator/Dokter_Audi_Gear.html) locally in your browser. The app does not require a server or an internet connection.
3. Select an Audi model and transmission.
4. Click and drag letters, numbers, or the logo in the preview. Adjust coordinates, size, line thickness, and color in the right-hand panel. Use the arrow keys for precise placement.
5. Check that the gear pattern matches your vehicle. Automatic layouts are templates, not model-specific factory specifications.
6. Play the startup animation, try switching logos and the light sweep, and adjust their intervals if desired.
7. Optionally save your project as JSON for future editing.
8. Select **Export Arduino ZIP** and extract the newly generated ZIP.
9. Open the generated `.ino` in Arduino IDE from the folder with the same name as the sketch.

### Use the ready-made A3 design

Open [AudiA3_Gear_v7_6.ino](firmware/AudiA3_Gear_v7_6/AudiA3_Gear_v7_6.ino) directly if you want the original six-speed manual gear pattern with reverse in the upper-left corner.

## 6. Upload the firmware

1. Check the board, processor, and COM port as described in step 3.
2. Click **Verify** (checkmark) to compile the sketch.
3. Click **Upload** (right arrow).
4. Wait for the **Done uploading** message.
5. The display should now play the startup animation and show the gear pattern. Wait a minute to see the logo change and approximately 10 seconds to see the light sweep.

The code stores logos in flash memory as bitmaps, so a separate `AudiLogos.h` file is not required. Compile each generated variant before uploading it; very large or numerous elements may exceed the Nano's flash memory.

## 7. Vehicle installation

Test the project on a workbench using USB first. Use a suitable protected automotive USB power source, and never connect a 5 V board or TFT module directly to the vehicle's 12 V system. A permanent vehicle installation should be assessed by a qualified professional. Make sure wiring and the enclosure cannot interfere with gear selection, reverse lockout, controls, airbags, or other safety functions. A mechanical mounting model is not included, and the project does not connect to the vehicle's electronics or transmission.

## Troubleshooting

| Problem | Solution |
| --- | --- |
| No COM port | Try a USB data cable and another USB port. Identify the USB-to-serial chip and install the appropriate driver if needed. |
| Upload: programmer is not responding | Check the port, close Serial Monitor, and try **ATmega328P (Old Bootloader)**. |
| `Adafruit_ST7789 does not name a type` | Install the Adafruit libraries and open the complete sketch. It must start with the correct `#include` lines. |
| `AudiLogos.h: No such file or directory` | Use the current firmware or the complete generated `.ino` file. Both contain the logos directly. |
| White/black screen or color noise | Disconnect USB and check power, signal voltage, ground, pinout, and connections. Run the display test again. |
| Only part of the image is visible | Use the display test's initialization and rotation settings. Check if your display is the same variant. |
| Text appears pixelated | Use the generator's smooth bitmaps and avoid unnecessary enlargement. |

## Project files

| File | Description |
| --- | --- |
| [Generator](generator/Dokter_Audi_Gear.html) | Local HTML app |
| [Firmware v7.6](firmware/AudiA3_Gear_v7_6/AudiA3_Gear_v7_6.ino) | Ready-to-use Arduino A3 sketch |
| [Display test](tools/DisplayTest_v3/DisplayTest_v3.ino) | Color and orientation test |
| [Animation](assets/AudiA3_v7_6_Animation.gif) | Simulated startup and logo switching |

## Project status and rights

The project was developed for the tested Nano/ST7789 combination. The generator's export and animation logic were tested with simulated display calls; not all models, power supplies, or installations have been physically tested. The preview is illustrative.

This is an unofficial hobby project and is not affiliated with or endorsed by Audi. The Audi name and logos belong to their respective rights holders. No separate license has been granted for the third-party logos.

## Acknowledgements

A special thank you to **upir** for inspiring this project. His video [I found PERFECT display](https://www.youtube.com/watch?v=pbqgrv5YSf0) introduced the idea of using a round LCD display with an Arduino for a custom gear knob. That inspiration led to the Audi-themed design, startup animations, and configurable gear pattern generator in this project.

Thank you for sharing your creativity and knowledge with the DIY community!
