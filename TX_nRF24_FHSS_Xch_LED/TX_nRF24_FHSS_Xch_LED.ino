/*
*****************************************************************************************************
Simple RC transmitter with frequency hopping (FHSS) and telemetry (Auto-ACK Payload)
*****************************************************************************************************
Code from my repository https://github.com/stanekTM/TX_nRF24_FHSS_Xch_LED

Rapid hopping between 4 strong RF channels (12, 40, 76, 88) outside the main WiFi frequencies.
Transmission rate of 1 Mbps (for support of the newer nRF52 generation).
Constant latency / period of 4.5 ms (222 Hz).
RC channels from 2 to 7 with 16-bit resolution (1000–2000 us).
Received telemetry indicates low receiver battery voltage A1(A2) and signal loss by flashing an LED.

Support for DIY RC receivers from this repository https://github.com/stanekTM/RX_nRF24_FHSS
*****************************************************************************************************
*/

#include <RF24.h>   // Ovladač bezdrátového čipu nRF24L01+ (v1.4.11 nebo novější)
#include <SPI.h>    // Standardní knihovna Arduino
#include <EEPROM.h> // Standardní knihovna Arduino
#include "config.h"
#include "radio.h"
#include "pins.h"

// Prototypy všech funkcí z vedlejších souborů, aby je kompilátor viděl v setup() i loop()
void radio_init();
void manage_rf_link();
void read_pots();
void calibrate_reverse_pots();
void read_batt();

//***************************************
// Hlavní konfigurace systému při startu
//***************************************
void setup()
{
  Serial.begin(115200);
  
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BATTERY, INPUT);
  pinMode(PIN_BTN_CALIB_FS, INPUT_PULLUP);
  
  // Inicializace dat
  for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
  {
    tx_data.rc_data[i] = 1500;
    pots_value[i] = 1500;
    min_pots_calib[i] = 1023;
    mid_pots_calib[i] = 512;
    max_pots_calib[i] = 0;
  }
  
  // Inicializace ovladače rádia
  radio_init();
  
  // Kalibrovat nebo reverzovat potenciometry
  calibrate_reverse_pots();
  
  // Inicializace časovačů
  hop_timer = micros();
  signal_loss_timeout = millis();
  fail_safe_timer = millis();
}

//**********************************
// Hlavní opakovací smyčka programu
//**********************************
void loop()
{
  // Vysílaní a příjem telemetrických dat
  manage_rf_link();
  
  // Čtení potenciometrů
  read_pots();
  
  // Měření napětí baterií
  read_batt();
  
  //====================================
  // Funkce aktivace příznaku Fail-Safe
  //====================================
  static bool fs_btn_held = false;  // Pamatuje si, zda už tlačítko držíme
  static bool fs_triggered = false; // Pamatuje si, zda už při tomto stisku Fail-Safe proběhl
  
  if (digitalRead(PIN_BTN_CALIB_FS) == LOW)
  {
    // Při prvním stisku tlačítka uložíme čas začátku držení
    if (!fs_btn_held)
    {
      fs_btn_held = true;
      fail_safe_timer = millis();
    }
    // Pokud držíme tlačítko alespoň 2 sekundy (2000 ms) a akce ještě neproběhla, aktivujeme Fail-Safe
    else if (!fs_triggered && tx_data.fail_safe_flag == 0 && (millis() - fail_safe_timer >= 2000))
    {
      fs_triggered = true;        // Zablokuje opakované spuštění během stejného stisku
      tx_data.fail_safe_flag = 1;
      fail_safe_timer = millis(); // Spustí 2sekundový odpočet odesílání do přijímače
    }
  }
  // Po uvolnění tlačítka vynulujeme oba příznaky pro další použití
  else
  {
    fs_btn_held = false;
    fs_triggered = false;
  }
  
  // Pokud příznak Fail-Safe běží a uplynuly 2 sekundy (2000 ms), vypneme ho
  if (tx_data.fail_safe_flag == 1 && (millis() - fail_safe_timer >= 2000)) tx_data.fail_safe_flag = 0;
  
  /*
  //==============================
  // Výpis dat na sériový monitor
  //==============================
  if (millis() - serial_print_timer >= 200)
  {
    serial_print_timer = millis();
    
    if (millis() - signal_loss_timeout <= 1000) // Tiskneme data pouze pokud je model online
    {
      //Serial.print("RSSI: "); Serial.print(rx_telemetry_data.rssi);
      Serial.print(" | A1: "); Serial.print(rx_telemetry_data.batt_A1);
      Serial.print(" | A2: "); Serial.println(rx_telemetry_data.batt_A2);
    }
  }
  */
}
