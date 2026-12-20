//***********************
// Měření napětí baterií
//***********************
void read_batt()
{
  static uint32_t tx_batt_timer = 0;   // Časovač pro pravidelné měření baterie vysílače (100 ms)
  static uint8_t low_batt_counter = 0; // Počítadlo po sobě jdoucích nízkých měření
  
  // Měření napětí vysílače každých 100 ms (odfiltruje náhodný šum ADC a krátké proudové špičky)
  if (millis() - tx_batt_timer >= 100)
  {
    tx_batt_timer = millis();
    
    // Výpočet limitní hodnoty ADC pro baterii vysílače
    uint16_t limit_tx_batt = (1024.0 / TX_BATTERY_VOLTAGE) * TX_MONITORED_VOLTAGE;
    
    // Uzamkne alarm až při 20 po sobě jdoucích nízkých měřeních (20 × 100 ms = 2 sekundy pod mezí)
    if ((uint16_t)analogRead(PIN_BATTERY) <= limit_tx_batt)
    {
      if (low_batt_counter < 20) low_batt_counter++;
      else low_batt_flag_tx = true;
    }
    else low_batt_counter = 0;
  }
  
  // Kontrola napětí baterie A1 přijímače (hodnota je již vyhlazená EMA filtrem v přijímači)
  uint8_t limit_rx_batt_A1 = (256.0 / RX_BATTERY_VOLTAGE_A1) * RX_MONITORED_VOLTAGE_A1;
  
  // Pokud napětí A1 přijímače klesne, uzamkneme stav vybité baterie
  if (rx_telemetry_data.batt_A1 <= limit_rx_batt_A1)
  {
    low_batt_flag_rx = true;
  }
  
  // Kontrola napětí baterie A2 přijímače (pokud není A2 aktivní, přijímač posílá 255)
  uint8_t limit_rx_batt_A2 = (256.0 / RX_BATTERY_VOLTAGE_A2) * RX_MONITORED_VOLTAGE_A2;
  
  // Pokud napětí A2 přijímače klesne, uzamkneme stav vybité baterie
  if (rx_telemetry_data.batt_A2 <= limit_rx_batt_A2)
  {
    low_batt_flag_rx = true;
  }
}
