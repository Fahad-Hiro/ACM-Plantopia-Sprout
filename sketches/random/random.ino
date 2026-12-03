/*
  Sprout Workshop - Pattern 4: Random Dance
  Board : ESP32-C3 Super Mini (Arduino ESP32 core 3.x)
  Servo : 360 continuous-rotation servo (FS90R / MG90S-360 / SG90-360)

  Wiring:
    Servo RED    -> 5V
    Servo BROWN  -> GND
    Servo ORANGE -> GPIO 4  (signal)
*/

// ---------------- Settings you can change ----------------
const int SERVO_PIN = 4;     // signal pin
const int LED_PIN   = 8;     // on-board blue LED (active LOW)
int STOP_US = 1500;          // pulse that makes the servo stand still.
                             // If it creeps when it should stop, try 1480..1520.
// ---------------------------------------------------------

// speed: -100 (full one way) .. 0 (stop) .. +100 (full other way)
void setSpeed(int speed) {
  speed = constrain(speed, -100, 100);
  int us = STOP_US + speed * 5;                 // 1000..2000 us
  uint32_t duty = (uint32_t)us * 16383UL / 20000UL;  // 50 Hz, 14-bit
  ledcWrite(SERVO_PIN, duty);
}

// Smoothly change speed from 'from' to 'to' over 'ms' milliseconds
void ramp(int from, int to, int ms) {
  const int steps = 25;
  for (int i = 0; i <= steps; i++) {
    setSpeed(from + (to - from) * i / steps);
    delay(ms / steps);
  }
}

// Blink the LED 'n' times so students can see which pattern is loaded
void blinkPatternNumber(int n) {
  for (int i = 0; i < n; i++) {
    digitalWrite(LED_PIN, LOW);  delay(200);
    digitalWrite(LED_PIN, HIGH); delay(200);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  ledcAttach(SERVO_PIN, 50, 14);   // 50 Hz servo signal, 14-bit resolution
  setSpeed(0);
  delay(500);
  blinkPatternNumber(4);
  Serial.println("Sprout pattern 4: Random Dance");
  randomSeed(esp_random());
}

// Pattern 4: random speed, random direction, random timing.
int currentSpeed = 0;

void loop() {
  int nextSpeed;
  if (random(0, 5) == 0) {
    nextSpeed = 0;                       // sometimes stop and "think"
  } else {
    nextSpeed = random(-70, 71);
  }
  ramp(currentSpeed, nextSpeed, random(150, 500));
  currentSpeed = nextSpeed;
  delay(random(300, 1500));
}
