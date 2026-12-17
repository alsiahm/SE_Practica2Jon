

const int PIN_PWM = 11;
const int PIN_V = A0;

float leerVoltaje() {
  return analogRead(PIN_V) * 5.00 / 1024.0 * (20000.0 + 10000.0) / 10000.0;
}

void setup() {
  digitalWrite(PIN_PWM, LOW);
  pinMode(PIN_PWM, OUTPUT);
  TCCR2A = _BV(COM2A1)|_BV(COM2B1)|_BV(WGM21)|_BV(WGM20);
  TCCR2B = _BV(CS20);
  ICR1 = 639;
  Serial.begin(9600);
  Serial.setTimeout(100);
  Serial.println("Escribe el ciclo de trabajo en % (0-30):");
}

void loop() {
  static unsigned long ultimo = 0;
  float v = leerVoltaje();
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n');
    s.trim();
    if (s.length() > 0) {
      float porcentaje = constrain(s.toFloat(), 0.0, 30.0);
      if (porcentaje <= 0) {
        analogWrite(PIN_PWM, 0);
        digitalWrite(PIN_PWM,LOW);
      } else {
        int duty = (int)(porcentaje / 100.0 * 255.0);
        analogWrite(PIN_PWM, duty);
      }
      Serial.print("Ciclo de trabajo:");
      Serial.print(porcentaje, 1);
      Serial.print('\n');
    }
  }
  if (millis() - ultimo >= 500) {
    ultimo = millis();
    Serial.print("Vout = ");
    Serial.println(v, 2);
  }
}
