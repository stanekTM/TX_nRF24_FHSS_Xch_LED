#ifndef __config_h__
#define __config_h__

#include <Arduino.h>
#include <stdint.h>
#include "pins.h"

// Setting the transmitter and receiver battery alarm for the status LED
#define TX_BATTERY_VOLTAGE    4.2  // Set the maximum rated voltage for the transmitter battery
#define TX_MONITORED_VOLTAGE  3.45 // Set the minimum voltage for the transmitter battery alarm

#define RX_BATTERY_VOLTAGE    4.2  // Set the maximum rated voltage A1 or A2 for the receiver battery
#define RX_MONITORED_VOLTAGE  3.45 // Set the minimum voltage A1 or A2 for the receiver battery alarm

//*********************************
// Other configurations, variables
//*********************************
// Control range (1000 to 2000 us)
#define MIN_CONTROL_VAL  1000
#define MID_CONTROL_VAL  1500
#define MAX_CONTROL_VAL  2000

// The middle dead zone eliminates random ADC noise (depending on the centering quality of the RC gimbals)
#define DEAD_ZONE  10

// Při změně počtu pinů automaticky spočítá RC kanály
const uint8_t NUM_RC_CHANNELS = sizeof(pot_pins) / sizeof(pot_pins[0]);

// Čtení a kalibrace potenciometrů
uint16_t pots_value[NUM_RC_CHANNELS];     // Aktuální přečtené hodnoty z potenciometrů
uint16_t min_pots_calib[NUM_RC_CHANNELS]; // Uložené minimální kalibrační hodnoty
uint16_t mid_pots_calib[NUM_RC_CHANNELS]; // Uložené středové kalibrační hodnoty
uint16_t max_pots_calib[NUM_RC_CHANNELS]; // Uložené maximální kalibrační hodnoty
uint8_t  reverse[NUM_RC_CHANNELS];        // Nastavení reverzu kanálu (0 = normální, 1 = obrácený)

// Časovač příznaku Fail-Safe
uint32_t fail_safe_timer = 0;

// Časovač pro neblokující tisk do PC
uint32_t serial_print_timer = 0;

// Měření baterií
bool low_batt_flag_tx = false; // Příznak vybité baterie vysílače
bool low_batt_flag_rx = false; // Příznak vybité baterie A1 a A2 přijímače

// Kontrola stavu pro zahájení procesu kalibrace
bool calibrate_flag = true;

// Definice paměti EEPROM
#define CALIB_EEPROM_ADDR       0 // Počáteční adresa pro uložení kalibrace potenciometrů (adresy 0 až 41)
#define CALIB_CHANNEL_SIZE      6 // Velikost kalibračních dat na 1 kanál (3x uint16_t = 6 bajtů)
#define EEPROM_MAX_RC_CHANNELS  7 // Maximální počet RC kanálů rezervovaných v EEPROM
#define REV_EEPROM_ADDR (CALIB_EEPROM_ADDR + (EEPROM_MAX_RC_CHANNELS * CALIB_CHANNEL_SIZE)) // Navazuje za kalibraci (adresy 42 až 48)

#endif // Konec __config_h__
