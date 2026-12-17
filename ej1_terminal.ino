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
  Serial.begin(9600);
}

void loop() {
  Serial.print("Temp: ");
  Serial.print(leerTemperatura(),1);
  Serial.println(" C");
  delay(500);
}
