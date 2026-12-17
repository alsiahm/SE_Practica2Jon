// Ejercicio 3: una interrupcion cada 1 ms mantiene el voltaje pedido.
// Escribe en el monitor serie (9600) el voltaje, de 5 a 12. Con 0 se apaga.

const int PIN_PWM = 11;         // a la puerta del MOSFET
const int PIN_V = A0;           // voltaje de salida, dividido entre 3

volatile float vPedido = 0;     // voltaje que queremos
volatile float vMedido = 0;     // voltaje que hay
float pwm = 0;                  // valor para analogWrite (0 a 127 = 0 a 50 %)

// HILO 1: se ejecuta solo, cada 1 ms
void controlarVoltaje() {
  vMedido = analogRead(PIN_V) * 5.0 / 1024.0 * 3.0;   // R1 y R2 dividen entre 3 (20000 + 10000) / 10000 = 3

  if (vPedido < 5 || vMedido > 13.5) {
    pwm = 0;                                       // apagado o demasiado voltaje
  } else {
    pwm = pwm + 0.05 * (vPedido - vMedido);        // falta: sube; sobra: baja
    pwm = constrain(pwm, 0, 127);                  // como maximo, el 50 %
  }
  analogWrite(PIN_PWM, (int)pwm);
}

// El Timer1 salta cada 1 ms y llama al control del voltaje
ISR(TIMER1_COMPA_vect) {
  controlarVoltaje();
}

void setup() {
  pinMode(PIN_PWM, OUTPUT);
  TCCR2A = _BV(COM2A1) | _BV(COM2B1) | _BV(WGM21) | _BV(WGM20);   // PWM en pines 3 y 11
  TCCR2B = _BV(CS20);                                             // no prescaling
  Serial.begin(9600);
  Serial.setTimeout(100);
  Serial.println("Escribe el voltaje deseado (5-12, 0 = apagado):");

  TCCR1A = 0;                // Timer1: interrupcion cada 1 ms
  TCCR1B = 0b00001011;       // cuenta 250000 veces por segundo
  OCR1A = 249;               // 250 cuentas = 1 ms
  TIMSK1 = 0b00000010;       // activa la interrupcion
}

// HILO 2: programa principal
void loop() {
  if (Serial.available()) {
    String texto = Serial.readStringUntil('\n');
    texto.trim();
    if (texto.length() > 0) {
      float v = constrain(texto.toFloat(), 0, 12);
      noInterrupts();                   // que no interrumpa a medio escribir
      vPedido = v;
      interrupts();
    }
  }

  noInterrupts();
  float medido = vMedido;
  interrupts();
  Serial.print("Pedido: ");
  Serial.print(vPedido, 1);
  Serial.print("  Medido: ");
  Serial.println(medido, 1);
  delay(500);
}
