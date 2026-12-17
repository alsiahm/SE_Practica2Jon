#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0X27, 16, 2);
const float VCC = 5;
const float RF= 9100.0;
const float RG = 1000.0;
const float GANANCIA = 10;

float leerTemperatura() {
  long suma = 0;
  for (int i= 0; i< 64; i++) suma += analogRead(A0);
  return (suma/64.0) * VCC / 1024 / GANANCIA / 0.010;
}

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Temp:");
  Serial.begin(9600);
}

void loop() {
  lcd.setCursor(0,1);
  lcd.print(leerTemperatura(),1);
  lcd.print(" C ");
  delay(500);
}
