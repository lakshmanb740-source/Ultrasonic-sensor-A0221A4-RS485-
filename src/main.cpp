#include <Arduino.h>
#include <SoftwareSerial.h>
 
// TX = GP4, RX = GP5
SoftwareSerial RS485(19, 18); // RX, TX
 
uint8_t READ_DISTANCE[] = {
  0x01, 0x03, 0x01, 0x01, 0x00, 0x01, 0xD4, 0x36
};
 
void setup() {
  Serial.begin(115200);
  while (!Serial);
 
  RS485.begin(9600);
 
  Serial.println("A02 RS485 Distance Sensor Started (SoftwareSerial PIO)");
}
 
void loop() {
 
  RS485.write(READ_DISTANCE, sizeof(READ_DISTANCE));
  RS485.flush();
 
  delay(120);
 
  if (RS485.available() >= 7) {
    uint8_t resp[7];
    RS485.readBytes(resp, 7);
 
    uint16_t distance_mm = (resp[3] << 8) | resp[4];
    float distance_cm = distance_mm / 10.0;
 
    Serial.print("Distance: ");
    Serial.print(distance_cm);
    Serial.println(" cm");
  } else {
    Serial.println("No response");
    while (RS485.available()) RS485.read();
  }
 
  delay(1000);
}