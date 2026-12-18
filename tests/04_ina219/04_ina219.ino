#include <Wire.h>              // I2C bus (SDA/SCL), shared by the OLED and INA219
#include <Adafruit_GFX.h>      // Text and graphics helper for the OLED
#include <Adafruit_SSD1306.h>  // OLED driver
#include <Adafruit_INA219.h>   // INA219 current/voltage sensor driver

Adafruit_SSD1306 display(128, 64, &Wire, -1); // 128x64 OLED on I2C, no reset pin
Adafruit_INA219 ina219;                       // INA219 at address 0x40

const int TEMP_PIN = 34;                      // MCP9701 output on P34

void setup() {
  Serial.begin(115200);                       // Serial Monitor at 115200
  Wire.begin(21, 22);                         // SDA = P21, SCL = P22
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);  // OLED on at 0x3C
  display.setTextColor(SSD1306_WHITE);        // White text
  if (!ina219.begin()) {                      // INA219 didn't answer
    Serial.println("INA219 not found");
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("INA219 not found");      // Show the error on the OLED
    display.display();
    while (true) delay(10);                   // Stop until wiring is fixed
  }
}

void loop() {
  float volts = ina219.getBusVoltage_V();     // Load voltage (V)
  float mA    = ina219.getCurrent_mA();       // Current through the shunt (mA)
  float mW    = ina219.getPower_mW();         // Power (mW)

  int tempmV  = analogReadMilliVolts(TEMP_PIN);  // MCP9701 in millivolts
  float tempC = (tempmV - 400) / 19.5;        // 400 mV at 0 C, 19.5 mV per degree

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("V: "); display.print(volts, 2); display.println(" V");
  display.print("I: "); display.print(mA, 1);    display.println(" mA");
  display.print("P: "); display.print(mW, 1);    display.println(" mW");
  display.print("T: "); display.print(tempC, 1); display.println(" C");
  display.display();                          // Push to the screen

  Serial.printf("%.2f V  %.1f mA  %.1f mW  %.1f C\n", volts, mA, mW, tempC);
  delay(500);                                 // Update twice a second
}
