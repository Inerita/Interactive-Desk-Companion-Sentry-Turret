#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Define the screen width and height for the oled 
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define OLED_ADDR 0x3C

#define SERVO_CHANNEL 0
#define SERVO_MIN_PULSE 150
#define SERVO_MAX_PULSE 600 
Adafruit_PWMServoDriver pwm;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void showStatus(const char* line1, const char* line2) {
display.clearDisplay();
display.setTextSize(1);
display.setTextColor(SSD1306_WHITE);
display.setCursor(0, 10);
display.println(line1);
display.display();

}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Wire.begin();
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found (check 0x3C / 0x3D and SDA/SCL)");
  }
  else {
    showStatus("Sentry turret test", "OLED + PCA9685 OK");
  }

  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(50); // the standard 50Hz analog servos 
  delay(500);

}

void loop() {
  // put your main code here, to run repeatedly:
  showStatus("Servo Sweep", "Pos: MIN");
  pwm.setPWM(SERVO_CHANNEL, 0, SERVO_MIN_PULSE);
  delay(1000);

  showStatus("Servo Sweep", "Pos: MID");
  pwm.setPWM(SERVO_CHANNEL, 0, (SERVO_MIN_PULSE + SERVO_MAX_PULSE) / 2);
  delay(1000);

  showStatus("Servo Sweep", "Pos: MAX");
  pwm.setPWM(SERVO_CHANNEL, 0, SERVO_MAX_PULSE);
  delay(1000);
}
// quick check
