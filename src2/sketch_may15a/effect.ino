    void rainbow_fade() 
    {         //-m2-FADE ALL LEDS THROUGH HSV RAINBOW
              ihue++;
              if (ihue > 255) 
              {
                ihue = 0;
              }
              for (int idex = 0 ; idex < NUM_LEDS_2; idex++ ) 
              {
                leds1[idex] = CHSV(ihue, 255, BRIGHTNESS_VERTICAL_LEGS);
                leds2[idex] = CHSV(ihue, 255, BRIGHTNESS_VERTICAL_LEGS);
              }
              FastLED.show();
              delay(20);
    }

    //Крутящая радуга #3
    void rainbow_loop(int ThisStep) 
    {                        //-m3-LOOP HSV RAINBOW
      idex++;
      ihue = ihue + ThisStep;
      if (idex >= NUM_LEDS_2) 
      {
        idex = 0;
      }
      if (ihue > 255) 
      {
        ihue = 0;
      }
      leds1[idex] = CHSV(ihue, 255, BRIGHTNESS_VERTICAL_LEGS);
      leds2[idex] = CHSV(ihue, 255, BRIGHTNESS_VERTICAL_LEGS);
      
      FastLED.show();
      delay(17);
    }
    
    //Случайная смена цветов №4
    void random_burst() 
    {                         
        idex = random(0, NUM_LEDS_2);
        ihue = random(0, 255);
        leds1[idex] = CHSV(ihue, 255, BRIGHTNESS_VERTICAL_LEGS);
        leds2[idex] = CHSV(ihue, 255, BRIGHTNESS_VERTICAL_LEGS);
        FastLED.show();
        //delay(20);
    }


    //Бегающий светодиод №5
    void color_bounce(int color) 
    {                       
        if (bouncedirection == 0) 
        {
          idex = idex + 1;
          if (idex == NUM_LEDS_2) 
          {
              bouncedirection = 1;
              idex = idex - 1;
          }
        }
        if (bouncedirection == 1) 
        {
          idex = idex - 1;
          if (idex == 0) 
          {
            bouncedirection = 0;
          }
        }
        for (int i = 0; i < NUM_LEDS_2; i++ ) 
        {
          if (i == idex) 
          {
            leds1[i] = CHSV(color, 255, BRIGHTNESS_VERTICAL_LEGS);
            leds2[i] = CHSV(color, 255, BRIGHTNESS_VERTICAL_LEGS);
          }
          else 
          {
            leds1[i] = CHSV(0, 0, 0);
            leds2[i] = CHSV(0, 0, 0);
          }
        }
        FastLED.show();
        //delay(20);
}

//-m6-BOUNCE COLOR (SIMPLE MULTI-LED FADE)
void color_bounceFADE(int color) 
{                    
  if (bouncedirection == 0) 
  {
    idex = idex + 1;
    if (idex == NUM_LEDS_2) 
    {
      bouncedirection = 1;
      idex = idex - 1;
    }
  }
  if (bouncedirection == 1) 
  {
    idex = idex - 1;
    if (idex == 0) 
    {
      bouncedirection = 0;
    }
  }
  
  int iL1 = adjacent_cw(idex);
  int iL2 = adjacent_cw(iL1);
  int iL3 = adjacent_cw(iL2);
  int iR1 = adjacent_ccw(idex);
  int iR2 = adjacent_ccw(iR1);
  int iR3 = adjacent_ccw(iR2);
  
  for (int i = 0; i < NUM_LEDS_2; i++ ) 
  {
    if (i == idex) 
    {
      leds1[i] = CHSV(color, 255, 255);
      leds2[i] = CHSV(color, 255, 255);
    }
    else if (i == iL1) 
    {
      leds1[i] = CHSV(color, 255, 150);
      leds2[i] = CHSV(color, 255, 150);
    }
    else if (i == iL2) 
    {
      leds1[i] = CHSV(color, 255, 80);
      leds2[i] = CHSV(color, 255, 80);
    }
    else if (i == iL3) 
    {
      leds1[i] = CHSV(color, 255, 20);
      leds2[i] = CHSV(color, 255, 20);
    }
    else if (i == iR1) 
    {
      leds1[i] = CHSV(color, 255, 150);
      leds2[i] = CHSV(color, 255, 150);
    }
    else if (i == iR2) 
    {
      leds1[i] = CHSV(color, 255, 80);
      leds2[i] = CHSV(color, 255, 80);
    }
    else if (i == iR3) 
    {
      leds1[i] = CHSV(color, 255, 20);
      leds2[i] = CHSV(color, 255, 20);
    }
    else 
    {
      leds1[i] = CHSV(0, 0, 0);
      leds2[i] = CHSV(0, 0, 0);
    }
  }
  FastLED.show();
  //delay(40);
}

//Пульсация №7
void pulse_one_color_all(int color) 
{              
  if (bouncedirection == 0) 
  {
    ibright++;
    if (ibright >= BRIGHTNESS_VERTICAL_LEGS) 
    {
      bouncedirection = 1;
    }
  }
  if (bouncedirection == 1) 
  {
    ibright = ibright - 1;
    if (ibright <= 50) 
    {
      bouncedirection = 0;
    }
  }
  for (int idex = 0 ; idex < NUM_LEDS_2; idex++ ) 
  {
    leds1[idex] = CHSV(color, 255, ibright);
    leds2[idex] = CHSV(color, 255, ibright);
  }
  FastLED.show();
  delay(1);
}

void confety()
{
   fadeToBlackBy(leds1, NUM_LEDS_1, 2);
    for (int i = 0; i < 8; i++) {
      leds1[beatsin16(i + 7, 0, NUM_LEDS_1 - 1)] |= CHSV(baza+=16, 200, 255);
      leds2[beatsin16(i + 7, 0, NUM_LEDS_1 - 1)] |= CHSV(baza+=16, 200, 255);
    }
    FastLED.setBrightness(BRIGHTNESS_VERTICAL_LEGS);
    FastLED.show();
    delay(20);
}

void rainbow()
{
   for (int i = 0; i < NUM_LEDS_1; i++) 
    {
      leds1[i] = CHSV(baza+ i * 5, 255, 255);
      leds2[i] = CHSV(baza+ i * 5, 255, 255);
    }
    baza++;
    FastLED.setBrightness(BRIGHTNESS_VERTICAL_LEGS);
    FastLED.show();
    DELAY_MS = 20;
}
void fire()
{
         // Массив для хранения "температуры" каждого светодиода
        static byte heat[NUM_LEDS_1];
        
        // Шаг 1: Охлаждаем каждый пиксель
        for(int i = 0; i < NUM_LEDS_1; i++) {
          heat[i] = qsub8(heat[i], random8(0, ((COOLING * 10) / NUM_LEDS_1) + 10));
        }
        
        // Шаг 2: Распространяем тепло ВВЕРХ (от 38-го к 1-му)
        for(int k = 3; k < NUM_LEDS_1 - 2; k++) {
          heat[k] = (heat[k + 1] + heat[k + 2] + heat[k + 2]) / 3;
        }
        
        // Шаг 3: Добавляем новые искры ВВЕРХУ (в конце ленты)
        if(random8() < SPARKING) {
          int y = NUM_LEDS_1 - 1 - random8(7);  // Искры в верхних 7 светодиодах
          heat[y] = qadd8(heat[y], random8(160,255));
        }
        
        // Шаг 4: Преобразуем тепло в цвет
        for(int j = 0; j < NUM_LEDS_1; j++) {
          // Получаем цвет из палитры в зависимости от температуры
          byte colorindex = scale8(heat[j], 240);
          leds1[j] = ColorFromPalette(firePalette, colorindex);
          leds2[j] = ColorFromPalette(firePalette, colorindex);
        }

        FastLED.show();
        FastLED.setBrightness(BRIGHTNESS_VERTICAL_LEGS);
        FastLED.delay(2500 / FRAMES_PER_SECOND);
}
