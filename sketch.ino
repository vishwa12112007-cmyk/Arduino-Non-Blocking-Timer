#define LDR_PIN A0
#define LED_PIN 8

volatile unsigned long timerTicks = 0;

unsigned long previousSensorRead = 0;
unsigned long previousReport = 0;

int sensorValue = 0;
const int threshold = 500;

// Timer1 interrupt: every 1 millisecond
ISR(TIMER1_COMPA_vect) {
  timerTicks++;
}

// Configure Timer1
void setupTimer1() {
  cli();

  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  OCR1A = 249;

  TCCR1B |= (1 << WGM12);
  TCCR1B |= (1 << CS11) | (1 << CS10);

  TIMSK1 |= (1 << OCIE1A);

  sei();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);

  setupTimer1();

  Serial.println("Non-Blocking System Started");
}

void loop() {

  unsigned long currentTime;

  // Safely read timer counter
  noInterrupts();
  currentTime = timerTicks;
  interrupts();

  // Task 1: Read LDR every 100 ms
  if (currentTime - previousSensorRead >= 100) {

    previousSensorRead = currentTime;

    sensorValue = analogRead(LDR_PIN);

    // LED control
    if (sensorValue <=105) {
      digitalWrite(LED_PIN, HIGH);
    }
    else {
      digitalWrite(LED_PIN, LOW);
    }
  }

  // Task 2: Print status every 1000 ms
  if (currentTime - previousReport >= 1000) {

    previousReport = currentTime;

    Serial.print("Sensor Value: ");
    Serial.println(sensorValue);

    Serial.print("LED Status: ");

    if (sensorValue > threshold) {
      Serial.println("ON");
    }
    else {
      Serial.println("OFF");
    }
  }
}
