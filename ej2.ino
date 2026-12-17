// Ejercicio 2: fuente boost.
// Escribe en el monitor serie (9600) el ciclo de trabajo en %, de 0 a 30.

const int PIN_PWM = 11;         // a la puerta del MOSFET
const int PIN_V = A0;           // voltaje de salida, dividido entre 3

float leerVoltaje() {
  float voltios = analogRead(PIN_V) * 5.0 / 1024.0;   // lectura -> voltios
  return voltios * 3.0;                               // R1 y R2 lo dividen entre 3 (10000+20000)/10000
}

void setup() {
  pinMode(PIN_PWM, OUTPUT);
  TCCR2A = _BV(COM2A1) | _BV(COM2B1) | _BV(WGM21) | _BV(WGM20);   // PWM en pines 3 y 11
  TCCR2B = _BV(CS20);                                             // no prescaling
  Serial.begin(9600);
  Serial.setTimeout(100);
  Serial.println("Escribe el ciclo de trabajo en % (0-30):");
}

void loop() {
  // 1. Leer el porcentaje que se escribe en el teclado
  if (Serial.available()) {
    String texto = Serial.readStringUntil('\n');
    texto.trim();
    if (texto.length() > 0) {
      int porcentaje = constrain(texto.toInt(), 0, 30);
      analogWrite(PIN_PWM, porcentaje * 255L / 100);     // 255 seria el 100 %
      Serial.print("Ciclo de trabajo: ");
      Serial.println(porcentaje);
    }
  }

  // 2. Si hay demasiado voltaje, apagar
  if (leerVoltaje() > 13.5) {
    analogWrite(PIN_PWM, 0);
    Serial.println("CORTE: voltaje demasiado alto");
    delay(500);
  }

  // 3. Mostrar el voltaje dos veces por segundo
  static unsigned long ultimo = 0;
  if (millis() - ultimo >= 500) {
    ultimo = millis();
    Serial.print("Voltaje: ");
    Serial.println(leerVoltaje(), 1);
  }
}
