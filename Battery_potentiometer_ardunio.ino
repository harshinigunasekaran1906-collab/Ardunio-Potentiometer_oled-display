#include <U8g2lib.h>
#include <Wire.h>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

#define BATTERY_PIN A0
#define POT_PIN     A1

float readBatteryStable(void)
{
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(BATTERY_PIN);
    delay(2);
  }
  return (sum / 10.0) * 5.0 / 1023.0;
}

void setup(void)
{
  Serial.begin(9600);
  oled.begin();
}

void loop(void)
{
  float batteryVoltage = readBatteryStable();

  int pot_adc = analogRead(POT_PIN);
  float potVoltage = pot_adc * 5.0 / 1023.0;

  Serial.print("Battery: ");
  Serial.print(batteryVoltage, 2);
  Serial.print(" V | Pot: ");
  Serial.print(potVoltage, 2);
  Serial.println("V");

oled.firstPage();
  do {
   
    oled.setFont(u8g2_font_ncenB08_tr);    // MEDIUM
    oled.drawStr(0, 14, "Battery Voltage");

    oled.setFont(u8g2_font_ncenB08_tr);    // SMALL
    char batBuf[10];
    dtostrf(batteryVoltage, 4, 2, batBuf);
    oled.drawStr(0, 26, batBuf);
    oled.drawStr(45, 26,"V");

  
    oled.setFont(u8g2_font_ncenB08_tr);    // MEDIUM
    oled.drawStr(0, 44, "Pot Voltage");

    oled.setFont(u8g2_font_ncenB08_tr);    // SMALL
    char potBuf[10];
    dtostrf(potVoltage, 4, 2, potBuf);
    oled.drawStr(0, 56, potBuf);
    oled.drawStr(45, 56,"V");

  } while (oled.nextPage());

  delay(300);
}