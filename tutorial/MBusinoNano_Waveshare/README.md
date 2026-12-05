# MBusino Nano on Waveshare ESP32-S3-ETH

This build runs the single-meter Nano sketch on a Waveshare ESP32-S3-ETH with onboard W5500, 16 MB flash, 8 MB OPI PSRAM and a Zihatec MBMOD. The onboard WS2812 on GPIO21 blinks green in setup mode, shows the IP blink code while waiting for MQTT and lights steadily when MQTT connects. Confirm the pinout and memory on compatible boards.

## Connections

| MBMOD pin | Connect to | Function |
|---|---|---|
| 1 DVCC | ESP32 3V3 | Digital supply |
| 2 RX | ESP32 GPIO16 (UART1 RX) | MBMOD sends data to ESP32 |
| 3 TX | ESP32 GPIO17 (UART1 TX) | ESP32 sends data to MBMOD |
| 4 DGND | ESP32 GND | Digital ground |
| 5 MGND | Isolated 12 V DC adapter negative | Bus supply return |
| 6 MVCC | Isolated 12 V DC adapter positive | Bus supply |
| 7 MBUS− | One wired M-Bus meter terminal | Bus pair |
| 8 MBUS+ | Other wired M-Bus meter terminal | Bus pair |

Power the ESP32 from USB-C. Keep the two supply grounds isolated. Switch off the low-voltage supplies before changing wiring. Check the module orientation and external filter/protection components against the [Zihatec Rev A schematic, page 4](https://www.hwhardsoft.de/app/download/12389816197/Datasheet%2BMBUS%2BMaster%2BModule%2B%2BRev%2BA.pdf?t=1747249589). For a MULTICAL 402 with a wired M-Bus module, verify terminals 24 and 25 on the installed module. Leave the meter's existing power connections alone.

The onboard W5500 uses MOSI 11, MISO 12, SCK 13, CS 14, IRQ 10 and reset 9. USB uses GPIO19/20. MBusCom configures UART1 for 2400 baud, 8E1. Attach one meter for the Nano's broadcast address 254.

## Build and flash

From the repository root with Arduino CLI 1.3.1, install the same Arduino-ESP32 core as the upstream Nano build and the following libraries:

```sh
index=https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index --additional-urls "$index"
arduino-cli core install esp32:esp32@3.3.7 --additional-urls "$index"
arduino-cli lib install --no-deps 'PubSubClient@2.8.0' 'ArduinoJson@7.4.3' \
  'Async TCP@3.4.10' 'ESP Async WebServer@3.12.1' 'MBusCom@0.1.9' 'MBusinoLib@0.11.0'

board='esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,USBMode=hwcdc,CDCOnBoot=cdc,PartitionScheme=app3M_fat9M_16MB'
arduino-cli compile -b "$board" --build-property 'compiler.cpp.extra_flags=-DMBUSINO_WAVESHARE_S3_ETH' \
  --output-dir /tmp/mbusino-waveshare src/MBusinoNano
arduino-cli board list
# Replace PORT with the board's USB serial port.
arduino-cli upload -b "$board" -p PORT --input-dir /tmp/mbusino-waveshare src/MBusinoNano
arduino-cli monitor -p PORT --config baudrate=115200
```

For Arduino IDE 2, enable the commented Waveshare define in `src/MBusinoNano/boardConfig.h`. Select **ESP32S3 Dev Module**, 240 MHz, 16 MB flash, OPI PSRAM, Hardware CDC and JTAG, USB CDC On Boot enabled, and **16M Flash (3MB APP/9.9MB FATFS)**. This partition table has two 3 MiB OTA slots. Install it over USB on the first flash. For USB recovery, hold BOOT, tap RESET, release BOOT, and select the download port. See [Waveshare's Arduino guide](https://docs.waveshare.com/ESP32-S3-ETH/Development-Environment-Setup-Arduino).

For the original C3 Nano, leave the Waveshare define unset and compile with `arduino-cli compile -b esp32:esp32:makergo_c3_supermini src/MBusinoNano`. The upstream Nano web-flasher image targets the C3. For subsequent Waveshare web updates, upload the S3 application file `MBusinoNano.ino.bin`. ArduinoOTA uses the upstream default password `mbusino`.

## Hardware checks

1. Start with only USB and Ethernet. Verify the board identification and W5500 DHCP address over USB. Open the configuration UI at that address. Verify setup/IP blink behavior and the steady LED after MQTT connects.
2. With Wi-Fi configured, remove and restore Ethernet. Check transport recovery, DHCP and the automatic/forced 10 Mbps link modes in the serial log.
3. With the MBMOD and one meter connected, use **Poll now** at `/mbus` while MQTT is connected. Look for a valid telegram and compare the decoded energy and temperature units and values with the meter. Check `/mbus.json`, MQTT topics and Home Assistant discovery after a power cycle.
4. Exercise the web updater and ArduinoOTA using the S3 application image. Verify the device reboots, retains its settings and polls the meter again after each update.

Build verification on the 1.3.4 source (base commit `fc07a81`): both the Waveshare S3 and original MakerGo C3 targets compiled with the versions above. The S3 application image was 1,252,336 bytes and fits each 3,145,728-byte OTA slot. The hardware checks above are pending.
