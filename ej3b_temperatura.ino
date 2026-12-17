// Segundo ejercicio 3: algoritmo de control de temperatura.
// Escribe en el monitor serie (9600) la temperatura deseada, de 10 a 45.

const int PIN_PWM = 11;         // a la puerta del MOSFET
const int PIN_V = A0;           // voltaje de salida, dividido entre 3  (20000 + 10000) / 10000 = 3
const int PIN_TEMP = A1;        // temperatura (salida del LM324)

const float K = 6.0;            // voltios por cada grado que sobra
float tDeseada = 25.0;

volatile float vPedido = 0;     // voltaje que queremos
volatile float vMedido = 0;     // voltaje que hay
float pwm = 0;                  // valor para analogWrite (0 a 127 = 0 a 50 %)

// HILO 1: cada 1 ms mantiene el voltaje pedido (igual que en el primer 3)
void controlarVoltaje() {
  vMedido = analogRead(PIN_V) * 5.0 / 1024.0 * 3.0;   // R1 y R2 dividen entre 3
  if (vPedido < 5 || vMedido > 13.5) {
    pwm = 0;
  } else {
    pwm = pwm + 0.05 * (vPedido - vMedido);
    pwm = constrain(pwm, 0, 127);
  }
  analogWrite(PIN_PWM, (int)pwm);
}

float leerTemperatura() {
  noInterrupts();                        // que la interrupcion no corte la lectura
  int lectura = analogRead(PIN_TEMP);
  interrupts();
  float voltios = lectura * 5.0 / 1024.0;
  return voltios / 0.101;                // 0.101 V por cada grado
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
  TCCR1A = 0;                // Timer1: interrupcion cada 1 ms
  TCCR1B = 0b00001011;       // cuenta 250000 veces por segundo
  OCR1A = 249;               // 250 cuentas = 1 ms
  TIMSK1 = 0b00000010;       // activa la interrupcion
  Serial.println("Escribe la temperatura deseada (10-45):");
}

// HILO 2: programa principal
void loop() {
  // 1. Leer la temperatura deseada del teclado
  if (Serial.available()) {
    String texto = Serial.readStringUntil('\n');
    texto.trim();
    if (texto.length() > 0) tDeseada = constrain(texto.toFloat(), 10, 45);
  }

  // 2. Medir y calcular el voltaje: V = K * error
  float t = leerTemperatura();
  float v = constrain(K * (t - tDeseada), 0, 12);

  // 3. Pasar el voltaje al control de la fuente
  noInterrupts();
  vPedido = v;
  float medido = vMedido;
  interrupts();

  Serial.print("T: ");          Serial.print(t, 1);
  Serial.print("  Deseada: ");  Serial.print(tDeseada, 1);
  Serial.print("  Pedido: ");   Serial.print(v, 1);
  Serial.print(" V  Medido: "); Serial.print(medido, 1);
  Serial.println(" V");
  delay(500);
}
