#ifndef __pins_h__
#define __pins_h__

#include <Arduino.h>
#include <stdint.h>

// Select analog pins for reading the potentiometers (max. 7)
const uint8_t pot_pins[] = {A0, A1, /*A2, A3, A4, A5, A6*/};

// Status LED pin
#define PIN_LED           6

// Calibration or Fail-Safe button pin
#define PIN_BTN_CALIB_FS  4

// Analog pin for battery reading
#define PIN_BATTERY       A7

// Pins for nRF24L01+
#define PIN_CE            9
#define PIN_CSN           10
//          MOSI          11 Hardware SPI
//          MISO          12 Hardware SPI
//          SCK           13 Hardware SPI

/*
*************************************************************************************************
Přehled pinů ATmega328P/PB
*************************************************************************************************
PD0 - D0  PWM ATmega328PB (Timer 3 - RX serial, knihovna Servo dalších 12 kanálů)
PD1 - D1  PWM ATmega328PB (Timer 4 - TX serial)
PD2 - D2  PWM ATmega328PB (Timer 3 - knihovna Servo dalších 12 kanálů, sdílený pin na Timeru 4)
PD3 - D3  PWM             (Timer 2)
PD4 - D4
PD5 - D5  PWM             (Timer 0 - funkce delay, millis, micros a delayMicroseconds)
PD6 - D6  PWM             (Timer 0 - funkce delay, millis, micros a delayMicroseconds)
PD7 - D7
PB0 - D8
PB1 - D9  PWM             (Timer 1 - knihovna Servo do 12 kanálů)
PB2 - D10 PWM             (Timer 1 - knihovna Servo do 12 kanálů)
PB3 - D11 PWM MOSI        (Timer 2)
PB4 - D12     MISO
PB5 - D13     SCK
PC0 - D14/A0
PC1 - D15/A1
PC2 - D16/A2
PC3 - D17/A3
PC4 - D18/A4  SDA
PC5 - D19/A5  SCL
PB6 - D20     XTAL1
PB7 - D21     XTAL2
PC6 - D22     RESET
PE0 - D23     ATmega328PB
PE1 - D24     ATmega328PB
PE2 - D25/A6  ATmega328PB
PE3 - D26/A7  ATmega328PB
ADC6   -  A6
ADC7   -  A7
*************************************************************************************************
*/

#endif // Konec __pins_h__
