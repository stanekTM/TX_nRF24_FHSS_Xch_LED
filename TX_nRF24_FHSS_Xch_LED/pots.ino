//*********************
// Čtení potenciometrů
//*********************
void read_pots()
{
  for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
  {
    uint16_t raw_pots = analogRead(pot_pins[i]);
    
    // Výpočet mapování s ohledem na mrtvou zónu (DEAD_ZONE)
    if (raw_pots < (mid_pots_calib[i] - DEAD_ZONE))
    {
      pots_value[i] = map(raw_pots, min_pots_calib[i], mid_pots_calib[i] - DEAD_ZONE, MIN_CONTROL_VAL, MID_CONTROL_VAL);
    }
    else if (raw_pots > (mid_pots_calib[i] + DEAD_ZONE))
    {
      pots_value[i] = map(raw_pots, mid_pots_calib[i] + DEAD_ZONE, max_pots_calib[i], MID_CONTROL_VAL, MAX_CONTROL_VAL);
    }
    
    // Aplikace reverzace kanálu
    if (reverse[i] == 1) pots_value[i] = (MIN_CONTROL_VAL + MAX_CONTROL_VAL) - pots_value[i];
    
    // Ochrana proti šumu a hodnotám mimo rozsah 1000 až 2000
    tx_data.rc_data[i] = constrain(pots_value[i], MIN_CONTROL_VAL, MAX_CONTROL_VAL);
  }
}

//******************************************
// Kalibrovat nebo reverzovat potenciometry
//******************************************
void calibrate_reverse_pots()
{
  // Kalibrační smyčka při držení tlačítka
  while (digitalRead(PIN_BTN_CALIB_FS) == LOW)
  {
    calibrate = false;
    
    for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
    {
      uint16_t raw_pots = analogRead(pot_pins[i]);
      
      if (raw_pots < min_pots_calib[i]) min_pots_calib[i] = raw_pots;
      
      if (raw_pots > max_pots_calib[i]) max_pots_calib[i] = raw_pots;
      
      mid_pots_calib[i] = raw_pots;
    }
  }
  
  // Po uvolnění tlačítka uložíme data do EEPROM
  if (!calibrate)
  {
    for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
    {
      // Zprůměrování středu ze 16 vzorků v okamžiku uvolnění tlačítka (odstraní náhodný šum ADC)
      uint32_t sum = 0;
      for (uint8_t s = 0; s < 16; s++)
      {
        sum += analogRead(pot_pins[i]);
      }
      mid_pots_calib[i] = sum / 16;
      
      // Uložení kalibrace potenciometrů do EEPROM (každý zabírá 6 bajtů: 3x uint16_t po 2 bajtech)
      EEPROM.put(i * 6,     min_pots_calib[i]); // adresy: 0,  6, 12, 18, 24, 30, 36
      EEPROM.put(i * 6 + 2, mid_pots_calib[i]); // adresy: 2,  8, 14, 20, 26, 32, 38
      EEPROM.put(i * 6 + 4, max_pots_calib[i]); // adresy: 4, 10, 16, 22, 28, 34, 40
    }
    calibrate = true;
  }
  
  // Čtení dat z EEPROM
  for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
  {
    // Načtení kalibrace potenciometrů z EEPROM (každý zabírá 6 bajtů: 3x uint16_t po 2 bajtech)
    EEPROM.get(i * 6,     min_pots_calib[i]); // adresy: 0,  6, 12, 18, 24, 30, 36
    EEPROM.get(i * 6 + 2, mid_pots_calib[i]); // adresy: 2,  8, 14, 20, 26, 32, 38
    EEPROM.get(i * 6 + 4, max_pots_calib[i]); // adresy: 4, 10, 16, 22, 28, 34, 40
    
    // Načtení nastavení reverzu z EEPROM (bitová maska & 1 zajistí hodnotu 0 nebo 1)
    reverse[i] = EEPROM.read(i + 42) & 1; // adresy: 42, 43, 44, 45, 46, 47, 48
  }
  
  // Kontrola reverzace pák při startu (krajní poloha) a uložení do EEPROM
  for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
  {
    pots_value[i] = map(analogRead(pot_pins[i]), min_pots_calib[i], max_pots_calib[i], MIN_CONTROL_VAL, MAX_CONTROL_VAL);
    
    if (pots_value[i] < MIN_CONTROL_VAL + 50 || pots_value[i] > MAX_CONTROL_VAL - 50)
    {
      // Přepnutí stavu reverzu (0 <-> 1) a jeho uložení do EEPROM
      reverse[i] ^= B00000001;
      EEPROM.update(i + 42, reverse[i]); // adresy: 42, 43, 44, 45, 46, 47, 48
    }
  }
}
