

const int PIN_PWM = 11;
const int PIN_V = A0;
const float CUENTAS_POR_VOLTIO = 1024.0 / 5.00 * 10000.0 / (20000.0 + 10000.0);

volatile int refCuentas = 0;
volatile int vCuentas = 0;
volatile int duty = 0;
long integral = 0;

void aplicarDuty(int d) {
  if (d <= 0) analogWrite(PIN_PWM, 0);
  else {
    analogWrite(PIN_PWM, constrain(d, 0, 127));
  }
}
float leerVoltaje() {
  return analogRead(PIN_V) * 5.00 / 1024.0 * (20000.0 + 10000.0) / 10000.0;
}

ISR(TIMER2_COMA_vect) {
  vCuentas = analogRead(PIN_V);
  if (refCuentas == 0 || vCuentas > (int)(13.5 * (1024.0 / 5.00 * 10000.0 /(20000.0+10000.0)))) integral = 0;
  else {
    integral += refCuentas - vCuentas;
    integral = constrain(integral,0L,30 * 512);
  }
  duty = integral / 512;
  aplicarDuty(duty);
}

void fijarVoltaje(float v) {
  int c = (v < 1.0) ? 0 : (int)(constrain(v,5.0,12.0) * CUENTAS_POR_VOLTIO);
  noInterrupts();
  refCuentas = c;
  interrupts();
}

void setup() {
  TCCR2A = _BV(COM2A1)|_BV(COM2B1)|_BV(WGM21)|_BV(WGM20);
  TCCR2B = _BV(CS20);
  ICR1 = 30;
  Serial.begin(9600);
  interrupts();
  Serial.println("Escribe el voltaje deseado (5-12, 0=apagado):");
}

void loop() {
  static unsigned long ultimo = 0;
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n');
    s.trim();
    s.replace(',','.');
    if (s.length() > 0) fijarVoltaje(s.toFloat());
  }

  if (millis() - ultimo >= 500) {
    ultimo = millis();
    noInterrupts();
    int v = vCuentas, r = refCuentas, d = duty;
    interrupts();
    Serial.print("Pedido:");
    Serial.print(r/ CUENTAS_POR_VOLTIO, 1);
    Serial.print("V Medido:");
    Serial.print(v/ CUENTAS_POR_VOLTIO, 2);
    Serial.print("V Duty: ");
    Serial.print(d * 100.0 / (31.0), 1);
    Serial.println("%");
  }
}
