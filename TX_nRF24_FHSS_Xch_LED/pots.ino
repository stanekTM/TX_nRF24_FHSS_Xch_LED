//*********************
// Čtení potenciometrů
//*********************
void read_pots()
{
  for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
  {
    // Oříznutí ADC hodnoty na kalibrovaný rozsah
    uint16_t raw_val = constrain((uint16_t)analogRead(pot_pins[i]), min_pots_calib[i], max_pots_calib[i]);
    
    // Převod analogové hodnoty na RC pulz s ohledem na mrtvou zónu (DEAD_ZONE)
    if (raw_val < (mid_pots_calib[i] - DEAD_ZONE))
    {
      pots_value[i] = map(raw_val, min_pots_calib[i], mid_pots_calib[i] - DEAD_ZONE, MIN_CONTROL_VAL, MID_CONTROL_VAL);
    }
    else if (raw_val > (mid_pots_calib[i] + DEAD_ZONE))
    {
      pots_value[i] = map(raw_val, mid_pots_calib[i] + DEAD_ZONE, max_pots_calib[i], MID_CONTROL_VAL, MAX_CONTROL_VAL);
    }
    else
    {
      pots_value[i] = MID_CONTROL_VAL;
    }
    
    // Aplikace reverzace kanálu
    if (reverse[i] == 1) pots_value[i] = (MIN_CONTROL_VAL + MAX_CONTROL_VAL) - pots_value[i];
    
    // Ochrana proti šumu a hodnotám mimo rozsah 1000 až 2000
    tx_data.rc_data[i] = constrain(pots_value[i], (uint16_t)MIN_CONTROL_VAL, (uint16_t)MAX_CONTROL_VAL);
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
    calibrate_flag = false;
    
    for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
    {
      uint16_t raw_val = analogRead(pot_pins[i]);
      
      // Hledání MIN výchylek
      if (raw_val < min_pots_calib[i]) min_pots_calib[i] = raw_val;
      
      // Hledání MAX výchylek
      if (raw_val > max_pots_calib[i]) max_pots_calib[i] = raw_val;
    }
  }
  
  // Po uvolnění tlačítka uložíme data do EEPROM
  if (!calibrate_flag)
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
      
      // Uložení hodnot kalibrace potenciometrů do EEPROM (každý zabírá 6 bajtů: 3x uint16_t po 2 bajtech)
      EEPROM.put(CALIB_EEPROM_ADDR + (i * CALIB_CHANNEL_SIZE) + 0, min_pots_calib[i]); // adresy: 0,  6, 12, 18, 24, 30, 36
      EEPROM.put(CALIB_EEPROM_ADDR + (i * CALIB_CHANNEL_SIZE) + 2, mid_pots_calib[i]); // adresy: 2,  8, 14, 20, 26, 32, 38
      EEPROM.put(CALIB_EEPROM_ADDR + (i * CALIB_CHANNEL_SIZE) + 4, max_pots_calib[i]); // adresy: 4, 10, 16, 22, 28, 34, 40

    }
    calibrate_flag = true;
  }
  
  // Čtení dat z EEPROM
  for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
  {
    // Načtení kalibrace potenciometrů z EEPROM (každý zabírá 6 bajtů: 3x uint16_t po 2 bajtech)
    EEPROM.get(CALIB_EEPROM_ADDR + (i * CALIB_CHANNEL_SIZE) + 0, min_pots_calib[i]); // adresy: 0,  6, 12, 18, 24, 30, 36
    EEPROM.get(CALIB_EEPROM_ADDR + (i * CALIB_CHANNEL_SIZE) + 2, mid_pots_calib[i]); // adresy: 2,  8, 14, 20, 26, 32, 38
    EEPROM.get(CALIB_EEPROM_ADDR + (i * CALIB_CHANNEL_SIZE) + 4, max_pots_calib[i]); // adresy: 4, 10, 16, 22, 28, 34, 40
    
    // Pojistka pro prázdnou EEPROM (hodnota 65535 na novém čipu)
    if (min_pots_calib[i] >= max_pots_calib[i])
    {
      min_pots_calib[i] = 0;
      mid_pots_calib[i] = 512;
      max_pots_calib[i] = 1023;
    }
    
    // Načtení nastavení reverzu z EEPROM (bitová maska & 1 zajistí hodnotu 0 nebo 1)
    reverse[i] = EEPROM.read(REV_EEPROM_ADDR + i) & 1; // adresy: 42, 43, 44, 45, 46, 47, 48
  }
  
  // Kontrola reverzace pák při startu (krajní poloha) a uložení do EEPROM
  for (uint8_t i = 0; i < NUM_RC_CHANNELS; i++)
  {
    // Přečtení aktuální polohy páky a oříznutí na kalibrovaný rozsah (prevence podtečení uint16_t vlivem šumu ADC)
    uint16_t raw_val = constrain((uint16_t)analogRead(pot_pins[i]), min_pots_calib[i], max_pots_calib[i]);
    
    // Přepočet kalibrované hodnoty ADC na standardní RC rozsah (1000 až 2000) pro vyhodnocení krajní polohy
    pots_value[i] = map(raw_val, min_pots_calib[i], max_pots_calib[i], MIN_CONTROL_VAL, MAX_CONTROL_VAL);
    
    if (pots_value[i] < MIN_CONTROL_VAL + 50 || pots_value[i] > MAX_CONTROL_VAL - 50)
    {
      // Přepnutí stavu reverzu (0 <-> 1) a jeho uložení do EEPROM
      reverse[i] ^= B00000001;
      EEPROM.update(REV_EEPROM_ADDR + i, reverse[i]); // adresy: 42, 43, 44, 45, 46, 47, 48
    }
  }
}
