#include <Wire.h>
#include <ESP32Servo.h>
// #include <LiquidCrystal_I2C.h>

// LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo servo;

const int channel = 2;

int trig = 17;
int echo = 16; 

int led_R = 32;
int led_G = 25;
int led_Y = 33;

int buzzer = 18;

long duration;
float distance; 
const float sound_of_speed = 0.0343; 

// #define PIN_RS 0x01  // P0
// #define PIN_RW 0x02  // P1
// #define PIN_EN 0x04  // P2
// #define PIN_BACKLIGHT 0x08  // P3

// #define I2C_ADDR 0x27

// void lcdSendNibble(uint8_t data, uint8_t mode) {
//   uint8_t dataToSend = data | mode | PIN_BACKLIGHT;
  
//   // Enable HIGH
//   Wire.beginTransmission(I2C_ADDR);
//   Wire.write(dataToSend | PIN_EN);
//   Wire.endTransmission();
//   delayMicroseconds(1);

//   // Enable LOW
//   Wire.beginTransmission(I2C_ADDR);
//   Wire.write(dataToSend & ~PIN_EN);
//   Wire.endTransmission();
//   delayMicroseconds(50);
// }


// void lcdSendByte(uint8_t value, uint8_t mode) {
//   // Kirim 4 bit tinggi
//   Wire.beginTransmission(I2C_ADDR);
//   lcdSendNibble(value & 0xF0, mode);

//   // Kirim 4 bit rendah
//   Wire.beginTransmission(I2C_ADDR);
//   lcdSendNibble((value << 4) & 0xF0, mode);
// }

// void lcdCommand(uint8_t cmd) {
//   lcdSendByte(cmd, 0); // mode = 0 untuk command
// }

// void lcdData(uint8_t data) {
//   lcdSendByte(data, PIN_RS); // mode = RS untuk data
// }

// void lcdInit() {
//   delay(50); // Tunggu LCD siap setelah power on

//   // Kirim 0x30 tiga kali untuk set 8-bit mode
//   lcdSendNibble(0x30, 0);
//   delay(5);
//   lcdSendNibble(0x30, 0);
//   delayMicroseconds(100);
//   lcdSendNibble(0x30, 0);
//   delayMicroseconds(100);

//   // Set ke 4-bit mode
//   lcdSendNibble(0x20, 0);
//   delayMicroseconds(100);

//   // Atur mode dan konfigurasi
//   lcdCommand(0x28); // 4-bit, 2 line, 5x8 dots
//   lcdCommand(0x0C); // Display ON, Cursor OFF
//   lcdCommand(0x01); // Clear display
//   delay(2);
//   lcdCommand(0x06); 
// }

// void lcdSetCursor(uint8_t col, uint8_t row) {
//   uint8_t rowOffsets[] = {0x00, 0x40, 0x14, 0x54};
//   lcdCommand(0x80 | (col + rowOffsets[row]));
// }

// void lcdPrint(const char *str) {
//   while (*str) {
//     lcdData(*str++);
//   }
// }

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(led_R, OUTPUT);
  pinMode(led_G, OUTPUT);
  pinMode(led_Y, OUTPUT);

  pinMode(buzzer, OUTPUT);

  servo.setPeriodHertz(50);
  servo.attach(23);

  // Wire.begin(21, 22);
  // Serial.println("Scanning I2C devices...");

  // // lcd.init();
  // // lcd.backlight();

  // // lcd.setCursor(0, 0);
  // // lcd.print("Distance Meter");
  // // delay(2000); 
  // // lcd.clear();

  // Wire.setClock(50000);  

  // lcdInit();
  // lcdSetCursor(0, 0);
  // lcdPrint("Halo, Dunia!");
  
  // lcdSetCursor(0, 1);
  // lcdPrint("Tanpa Library");

  // byte error, address;
  // int nDevices = 0;

  // for(address = 1; address < 127; address++ ) {
  //   Wire.beginTransmission(address);
  //   error = Wire.endTransmission();

  //   if (error == 0) {
  //     Serial.print("I2C device found at 0x");
  //     Serial.println(address, HEX);
  //     nDevices++;
  //   }
  // }
  
  // if (nDevices == 0)
  //   Serial.println("No I2C devices found\n");
  // else
  //   Serial.println("Done scanning\n");
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH);

  distance = (duration * sound_of_speed) / 2;

  if (distance <= 10) {
    digitalWrite(led_R, HIGH);
    digitalWrite(led_G, HIGH);
    digitalWrite(led_Y, HIGH);
    digitalWrite(buzzer, HIGH);
  }
  else if (distance <= 20 && distance > 10) {
    digitalWrite(led_R, LOW);
    digitalWrite(led_G, HIGH);
    digitalWrite(led_Y, HIGH);
    digitalWrite(buzzer, LOW);
  }
  else {
    digitalWrite(led_R, LOW);
    digitalWrite(led_G, HIGH);
    digitalWrite(led_Y, LOW);
    digitalWrite(buzzer, LOW);
  }

  Serial.print("Distance : ");
  Serial.println(distance);

  // lcd.setCursor(0, 0);
  // lcd.print("Distance:");

  // lcd.setCursor(0, 1);
  // lcd.print(distance);
  // lcd.print(" cm   "); 

  // lcdSetCursor(0, 0);
  // lcdPrint("Distance:      "); // Bersihkan area sebelumnya

  // lcdSetCursor(10, 0);
  // if (distance < 0) {
  //   lcdPrint("Err");
  // } else {
  //   char buffer[6];
  //   dtostrf(distance, 4, 1, buffer); // Format 4 digit, 1 decimal
  //   lcdPrint(buffer);
  // }

  // lcdSetCursor(0, 1);
  // lcdPrint("Unit: cm");

  servo.write(180);
  delay(1000);
  servo.write(0);
  // delay(1000);
}
