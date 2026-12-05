#pragma once

#include <Arduino.h>
#include <ETH.h>

// For the Waveshare ESP32-S3-ETH, define MBUSINO_WAVESHARE_S3_ETH in the
// build flags (see tutorial/MBusinoNano_Waveshare), or uncomment this line.
// #define MBUSINO_WAVESHARE_S3_ETH

#ifdef MBUSINO_WAVESHARE_S3_ETH
#if !defined(CONFIG_IDF_TARGET_ESP32S3)
#error "Select ESP32S3 Dev Module for the Waveshare ESP32-S3-ETH."
#endif
constexpr char boardName[] = "Waveshare ESP32-S3-ETH";
constexpr uint8_t mbusRxPin = 16, mbusTxPin = 17;
constexpr uint8_t rgbLedPin = 21;
#define ETH_PHY_TYPE     ETH_PHY_W5500
#define ETH_PHY_ADDR     0
#define ETH_PHY_CS       14
#define ETH_PHY_IRQ      10
#define ETH_PHY_RST      9
#define ETH_PHY_SPI_HOST SPI2_HOST
#define ETH_PHY_SPI_SCK  13
#define ETH_PHY_SPI_MISO 12
#define ETH_PHY_SPI_MOSI 11
#else
#if defined(CONFIG_IDF_TARGET_ESP32S3)
#error "For the Waveshare ESP32-S3-ETH, enable MBUSINO_WAVESHARE_S3_ETH."
#endif
constexpr char boardName[] = "MBusino Nano";
constexpr uint8_t mbusRxPin = 20, mbusTxPin = 21;
// Original C3 Supermini SPI mapping. The V01 uses address 1 and SCK/MISO/MOSI 8/9/10.
#ifndef ETH_PHY_CS
#define ETH_PHY_TYPE     ETH_PHY_W5500
#define ETH_PHY_ADDR     0
#define ETH_PHY_CS       7
#define ETH_PHY_IRQ      2
#define ETH_PHY_RST      3
#define ETH_PHY_SPI_HOST SPI2_HOST
#define ETH_PHY_SPI_SCK  4
#define ETH_PHY_SPI_MISO 5
#define ETH_PHY_SPI_MOSI 6
#endif
#endif

static bool statusLedOn;

inline void writeStatusLed(bool on) {
#ifdef MBUSINO_WAVESHARE_S3_ETH
  rgbLedWrite(rgbLedPin, 0, on ? 12 : 0, 0);
#else
  digitalWrite(LED_BUILTIN, on ? LOW : HIGH);
#endif
  statusLedOn = on;
}

inline void initStatusLed() {
#ifndef MBUSINO_WAVESHARE_S3_ETH
  pinMode(LED_BUILTIN, OUTPUT);
#endif
  writeStatusLed(false);
}

inline void setStatusLed(bool on) {
  if (on != statusLedOn) {
    writeStatusLed(on);
  }
}
