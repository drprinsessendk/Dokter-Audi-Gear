# Dokter Audi Gear

Et DIY-projekt til et digitalt gearknopsdisplay med Arduino Nano og et rundt ST7789-display. Projektet indeholder en offline designgenerator, en færdig Audi A3 6-trins firmware og en komplet opsætningsguide.

<p align="center">
  <img src="assets/AudiA3_v7_6_Animation.gif" alt="Forhåndsvisning af Audi A3 opstartsanimation og gearmønster" width="360">
</p>

GIF'en er en computersimulation af version 7.6, ikke en optagelse af den fysiske skærm.

## Funktioner

- Fælles opstartsanimation med Audi-ringene, røde buer, lyseffekter og det valgte modelnavn – uden årstal.
- Over 40 Audi-modeller samt brugerdefineret modelnavn.
- 4-, 5-, 6- og 7-trins manuelle gearmønstre, valg af bakgearsposition og layouts til automatgear.
- Redigerbare bogstaver, tal, streger, størrelser, farver og logoets placering.
- Skift mellem hvide Audi-ringe og det klassiske røde Audi-logo hvert minut.
- Lyssvejp hvert 10. sekund (rødt over ringene, hvidt over ordmærket).
- Gem/åbn JSON-design, se animationen og eksportér Arduino-kode og ZIP direkte fra generatoren.

**Bemærk:** Dette er et dekorativt, statisk gearmønster – ikke en sensor for det aktuelle gear, og ikke et system, der læser eller styrer gearkassen/CAN-bussen.

## 1. Dele

| Del | Antal | Bemærkning |
| --- | ---: | --- |
| Arduino Nano-kompatibelt mini-board | 1 | ATmega328P; den konkrete variant skal have tilsvarende pinout. |
| Rundt TFT-display | 1 | ST7789, det anvendte modul har et synligt felt på 240 × 198 px. |
| USB-datakabel | 1 | Skal passe til boardets stik og understøtte data, ikke kun opladning. |
| Forbindelsesledninger | Efter behov | Til strøm, jord og SPI-signaler. |
| Logikniveaukonverter og egnet strømforsyning | Efter behov | Ved 3,3 V-display og 5 V-Nano: brug en passende 5 V → 3,3 V løsning til SPI-signalerne. |
| Fastgørelse, isolering og kapsling | Efter behov | Til mekanisk forsvarlig montering uden at hindre gearskift. |

De to oprindelige produktlinks fra projektet:
- [AliExpress – produkt 1](https://www.aliexpress.com/item/1005006258472043.html)
- [AliExpress – produkt 2](https://www.aliexpress.com/item/1005009644474209.html)

Produktvarianter kan ændres. Kontrollér controller, signalniveauer, stik og pinmærkning før køb. Linkene er oprindelige projekthenvisninger, ikke bekræftede aktuelle tilbud.

## 2. Tilslutning

Afbryd USB-strømmen, før du forbinder eller ændrer ledninger. Følg mærkningen på dit konkrete board og display, ikke farven på kablerne.

| Displayets signal | Arduino Nano | Funktion |
| --- | --- | --- |
| GND | GND | Fælles jord |
| VCC / VIN | Modullets specificerede forsyning | Se producentens specifikationer |
| SCL / SCK / CLK | D13 | SPI clock |
| SDA / SDI / MOSI | D11 | SPI data |
| RES / RST | D8 | Reset |
| DC / A0 / RS | D9 | Data/kommando |
| CS | D10 | Chip select |
| BL / BLK / LED | Efter modulets specifikation | Baggrundslys, hvis separat pin |

```mermaid
flowchart LR
  USB["USB-strøm 5 V"] --> Nano["Arduino Nano"]
  Nano -->|"D13 SCK · D11 MOSI · D8 RST · D9 DC · D10 CS"| Level["Niveautilpasning hvis påkrævet"]
  Level --> TFT["ST7789 TFT"]
  Nano -->|"Fælles GND"| TFT
  Supply["Forsyning i henhold til displayets datablad"] --> TFT
```

Den klassiske Nano anvender 5 V-logik; mange TFT-moduler arbejder ved 3,3 V, mens nogle breakout-boards har indbygget regulering og niveautilpasning. **Antag ikke, at dit display er 5 V-tolerant**. En 3,3 V-strømudgang gør ikke de øvrige Nano-signaler til 3,3 V. Hvis specifikationerne ikke kan fastslås, få modulet identificeret før tilslutning. Brug ikke en almindelig digital pin som strømforsyning til baggrundslys.

Reference: [Arduino Nano – dokumentation og pinout](https://docs.arduino.cc/hardware/nano/). [Adafruit ST7789 breakout – eksempel på modulafhængige pin- og strømkrav](https://learn.adafruit.com/adafruit-1-14-240x135-color-tft-breakout/pinouts).

## 3. Installer Arduino IDE

1. Hent [Arduino IDE 2](https://www.arduino.cc/en/software) og installer den.
2. Tilslut Nano med USB-datakablet.
3. Åbn **Boards Manager**, søg efter `Arduino AVR Boards`, og installer pakken.
4. Åbn **Library Manager** (bogikonet), og installer:
   - **Adafruit GFX Library**
   - **Adafruit ST7735 and ST7789 Library**
   - **Adafruit BusIO** (installeres ofte som afhængighed)
5. Under **Tools → Board → Arduino AVR Boards** vælger du **Arduino Nano**.
6. Vælg **Tools → Processor → ATmega328P**.
7. Vælg den korrekte COM-port under **Tools → Port** (COM3 var porten på udviklingens PC; din kan være anderledes).
8. Hvis boardet kræver en USB-seriel driver, identificér chippen først (f.eks. CH340/CH341 eller FTDI), og hent driveren fra producenten: [WCH](https://www.wch.cn/downloads/CH341SER_EXE.html) / [FTDI](https://ftdichip.com/drivers/vcp-drivers/). Installer ikke en tilfældig driver.

## 4. Test displayet

Download projektet via **Code → Download ZIP**, udpak hele arkivet, og åbn [DisplayTest_v3.ino](tools/DisplayTest_v3/DisplayTest_v3.ino) fra den tilhørende mappe. Tryk **Upload**.

Testen viser først rød, grøn og blå og derefter TOP, BUN og et stort 3-tal. Det er kun en test, ikke selve gearknopsdesignet.

På den anvendte displayvariant fungerer disse indstillinger:

```cpp
Adafruit_ST7789 tft(10, 9, 8);
tft.init(240, 320);
tft.setRotation(2);
```

Selv om displayets synlige felt er 240 × 198, adresseres controlleren her som 240 × 320 for korrekt visning. Andre panelvarianter kan kræve anden rotation eller offset.

## 5. Vælg dit design

### Brug generatoren

1. Udpak det downloadede repository.
2. Åbn [Dokter_Audi_Gear.html](generator/Dokter_Audi_Gear.html) lokalt i din browser. Programmet kræver ikke en server eller internetadgang.
3. Vælg Audi-model og gearkasse.
4. Klik og træk bogstaver, tal eller logo på forhåndsvisningen. Justér koordinater, størrelse, stregtykkelse og farve i højre panel. Brug piletaster for finplacering.
5. Kontrollér, at gearmønsteret svarer til din bil. Automatiske layouts er skabeloner, ikke modelspecifikke fabriksdata.
6. Afspil opstarten, prøv logoskift og lyssvejp, og indstil eventuelt intervallerne.
7. Gem eventuelt dit projekt som JSON til senere ændringer.
8. Vælg **Eksportér Arduino ZIP**; udpak denne nye ZIP.
9. Åbn den genererede `.ino` i Arduino IDE fra mappen med samme navn som sketchen.

### Brug det færdige A3-design

Åbn [AudiA3_Gear_v7_6.ino](firmware/AudiA3_Gear_v7_6/AudiA3_Gear_v7_6.ino) direkte, hvis du vil bruge det oprindelige manuelle 6-trins gearmønster med bakgear øverst til venstre.

## 6. Upload

1. Kontrollér board, processor og COM-port som i trin 3.
2. Tryk **Verify** (flueben) for at kompilere.
3. Tryk **Upload** (pil mod højre).
4. Vent på beskeden **Done uploading**.
5. Displayet skal nu afspille opstarten og vise gearmønsteret. Vent et minut for at se logoskift og ca. 10 sekunder for at se lyssvejp.

Koden gemmer logoer i flash-hukommelsen som bitmaps, så en ekstra `AudiLogos.h` ikke er nødvendig. Kompilér hver genereret variant, før den uploades; meget store eller mange elementer kan overskride Nanoens flash-hukommelse.

## 7. Montering i bilen

Test projektet ved skrivebordet med USB først. Brug en egnet, beskyttet USB-strømkilde til bilen, og tilslut aldrig et 5 V-board eller et TFT-modul direkte til bilens 12 V-system. En permanent bilinstallation bør vurderes af en kvalificeret fagperson. Sørg for, at ledninger og kapsling ikke kan genere gearskift, bakgearslås, betjening, airbags eller andre sikkerhedsfunktioner. Der medfølger ikke en mekanisk monteringsmodel, og der er ingen forbindelse til bilens elektronik eller gearkasse.

## Fejlfinding

| Problem | Løsning |
| --- | --- |
| Ingen COM-port | Prøv et USB-datakabel og en anden USB-port. Identificér USB-seriel chippen, og installer om nødvendigt den korrekte driver. |
| Upload: programmer is not responding | Kontrollér porten, luk Serial Monitor, og prøv **ATmega328P (Old Bootloader)**. |
| `Adafruit_ST7789 does not name a type` | Installér Adafruit-bibliotekerne, og åbn den komplette sketch. Den skal begynde med de korrekte `#include`-linjer. |
| `AudiLogos.h: No such file or directory` | Brug den aktuelle firmware eller den samlede genererede `.ino`. De indeholder logoerne direkte. |
| Hvid/sort skærm eller farvestøj | Afbryd USB og kontrollér strøm, signalniveauer, jord, pinout og forbindelser. Kør displaytesten igen. |
| Kun en del af billedet vises | Brug displaytestens init/rotation. Kontrollér, om din skærm er den samme variant. |
| Tekst er pixeleret | Brug generatorens glatte bitmaps og undgå unødvendig forstørrelse. |

## Filer

| Fil | Beskrivelse |
| --- | --- |
| [Generator](generator/Dokter_Audi_Gear.html) | Lokal HTML-app |
| [Firmware v7.6](firmware/AudiA3_Gear_v7_6/AudiA3_Gear_v7_6.ino) | Færdig Arduino A3-sketch |
| [Displaytest](tools/DisplayTest_v3/DisplayTest_v3.ino) | Farve- og orienteringstest |
| [Animation](assets/AudiA3_v7_6_Animation.gif) | Simuleret opstart og logoskift |

## Status og rettigheder

Projektet er udviklet til den afprøvede Nano/ST7789-kombination. Generatorens eksport og animationslogik er testet med simulerede displaykald; alle modeller, strømforsyninger og installationer er ikke afprøvet fysisk. Forhåndsvisningen er vejledende.

Dette er et uofficielt hobbyprojekt, som ikke er tilknyttet eller godkendt af Audi. Audi-navnet og logoerne tilhører deres respektive rettighedshavere. Der er ikke tildelt en særskilt licens til tredjepartslogoerne.
