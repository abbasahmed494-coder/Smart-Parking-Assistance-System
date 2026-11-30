
#define TRIG_PIN 9
#define ECHO_PIN 10

#define GREEN_LED 2
#define YELLOW_LED 3
#define RED_LED 4
#define BUZZER 5

unsigned long previousBeep = 0;
bool buzzerState = false;

float distance = 0;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  pinMode(BUZZER, OUTPUT);
}

void loop() {
  // Measure distance
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    distance = 999;
  } else {
    distance = duration * 0.0343 / 2.0;
  }

  // Display distance
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Reset LEDs
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  unsigned long now = millis();

  if (distance > 100) {
    digitalWrite(GREEN_LED, HIGH);
    noTone(BUZZER);
    buzzerState = false;
  }
  else if (distance > 50) {
    digitalWrite(YELLOW_LED, HIGH);

    if (now - previousBeep >= 500) {
      previousBeep = now;
      buzzerState = !buzzerState;

      if (buzzerState) tone(BUZZER, 2000);
      else noTone(BUZZER);
    }
  }
  else if (distance > 20) {
    digitalWrite(RED_LED, HIGH);

    if (now - previousBeep >= 150) {
      previousBeep = now;
      buzzerState = !buzzerState;

      if (buzzerState) tone(BUZZER, 2500);
      else noTone(BUZZER);
    }
  }
  else {
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 3000);
    buzzerState = true;
  }

  delay(50);
}