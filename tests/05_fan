const int FAN_PIN = 25;          // The module's PWM wire is on P25

void setup() {
  Serial.begin(115200);          // Start the Serial Monitor
  pinMode(FAN_PIN, OUTPUT);      // P25 sends a signal out
}

void loop() {
  digitalWrite(FAN_PIN, HIGH);   // Signal on: the module turns the fan ON
  Serial.println("Fan ON");      // Print it
  delay(3000);                   // Wait 3 seconds
  digitalWrite(FAN_PIN, LOW);    // Signal off: the fan turns OFF
  Serial.println("Fan OFF");     // Print it
  delay(3000);                   // Wait 3 seconds, then repeat
}
