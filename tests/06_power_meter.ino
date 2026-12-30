#include <Wire.h>              // I2C bus (SDA/SCL), shared by the OLED and INA219
#include <Adafruit_GFX.h>      // Text and graphics helper for the OLED
#include <Adafruit_SSD1306.h>  // OLED driver
#include <Adafruit_INA219.h>   // INA219 current/voltage sensor driver

Adafruit_SSD1306 display(128, 64, &Wire, -1);  // 128x64 OLED on I2C, no reset pin
Adafruit_INA219 ina219;                        // INA219 at address 0x40

const int TEMP_PIN = 34;                       // MCP9701 output on P34
const int FAN_PIN  = 25;                       // Transistor base (through the 1k) on P25
const float TEMP_OFFSET = -6.0;                // Rough fix: the sensor read about 6 C high
const float ON_RISE  = 2.0;                    // Fan turns ON at 2 C above the starting temp
const float OFF_RISE = 1.0;                    // Fan turns OFF at 1 C above the starting temp

float startTemp = 0;                           // Temperature when the board starts up
bool fanOn = false;                            // Remembers if the fan is on

float readTemp() {                             // Reads the temperature in Celsius
  long sum = 0;                                // Running total
  for (int i = 0; i < 64; i++) {               // Take 64 readings
    sum += analogReadMilliVolts(TEMP_PIN);     // Add each one, in millivolts
    delay(1);                                  // Tiny pause between readings
  }
  return (sum / 64.0 - 400) / 19.5 + TEMP_OFFSET;  // Average, convert to C, apply the fix
}

void setup() {
  pinMode(FAN_PIN, OUTPUT);                    // P25 controls the fan
  digitalWrite(FAN_PIN, LOW);                  // Start with the fan off
  delay(1000);                                 // Let the OLED and INA219 finish powering up
  Serial.begin(115200);                        // Serial Monitor at 115200
  Wire.begin(21, 22);                          // SDA = P21, SCL = P22
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);   // Turn on the OLED at 0x3C
  display.setTextColor(SSD1306_WHITE);         // White text
  if (!ina219.begin()) {                       // If the INA219 didn't answer
    Serial.println("INA219 not found");        // Say so on the Serial Monitor
    display.clearDisplay();                    // Clear the screen
    display.setCursor(0, 0);                   // Start at the top left
    display.println("INA219 not found");       // Write the error
    display.display();                         // Show it
    while (true) delay(10);                    // Stop here until the wiring is fixed
  }
  startTemp = readTemp();                      // Save the room temperature as the baseline
}

void loop() {
  float volts = ina219.getBusVoltage_V();      // Voltage going to the device
  float mA    = ina219.getCurrent_mA();        // Current the device is using
  float mW    = volts * mA;                    // Power = voltage x current
  float tempC = readTemp();                    // Current temperature

  if (tempC >= startTemp + ON_RISE)  fanOn = true;   // Got warm: turn the fan on
  if (tempC <= startTemp + OFF_RISE) fanOn = false;  // Cooled down: turn it off
  digitalWrite(FAN_PIN, fanOn ? HIGH : LOW);   // Send that decision to the transistor

  display.clearDisplay();                      // Erase the old numbers
  display.setCursor(0, 0);                     // Start at the top left
  display.print("Voltage: "); display.print(volts, 2); display.println(" V");
  display.print("Current: "); display.print(mA, 0);    display.println(" mA");
  display.print("Power:   "); display.print(mW, 0);    display.println(" mW");
  display.print("Temp:    "); display.print(tempC, 1); display.println(" C");
  display.print("Fan:     "); display.println(fanOn ? "ON" : "OFF");
  display.display();                           // Send it all to the screen

  Serial.print(tempC); Serial.println(fanOn ? " C, fan ON" : " C, fan OFF");  // Log it
  delay(500);                                  // Update about twice a second
}
