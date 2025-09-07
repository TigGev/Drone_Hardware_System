// // S E N D E R //
// ///////////////////////////////////////////////////////////////////////////////////////////////////
#include <SPI.h>
#include <RF24.h>
#include <nRF24L01.h>
#include <stdio.h>
#include <printf.h>
RF24 radio(12, 13);
// const uint64_t address = 0xF0F0F0F0E1LL;
byte address[6] = "00001";
// int received;
int motor_pin = A8;
int x = A3;
int y = A4;
struct Data {
  int32_t elev;
  int32_t left;
  int32_t right;
  int32_t throttle;
};

  float takeAngle(int read_val) { //tail Up - Down
    const float mid = 60;
    const float high = 120;
    if (read_val <= 506) {
      return (read_val / 506.0) * mid;  // 0–521 → 0–60°
    }
    return mid + ((read_val - 506.0) / (1023.0 - 506.0)) * (high - mid);  // 521–1023 → 60–120°
  }
  
  int manageThrottle(int th) {
    int pwm = map(th, 513, 1023, 1000, 2000);
    pwm = constrain(pwm, 1000, 2000);
    return pwm;
  }

void setup() {
    Serial.begin(115200);
    printf_begin();

    bool a = radio.begin();
    delay(3000);
    if (!a) {
      Serial.println("NRF NOT FOUND!");
      radio.printDetails();
      while (1);
    } 
    else {
      Serial.println("NRF FOUND OK!");
    }
    
    radio.setDataRate(RF24_1MBPS);
    radio.setPALevel(RF24_PA_MIN);
    radio.setCRCLength(RF24_CRC_16);
    radio.setAutoAck(true);
    radio.setRetries(15, 15);
    radio.setChannel(0x60);
    radio.openWritingPipe(address);
    radio.stopListening();
    radio.printDetails();  
}

Data data;

void loop() {
  int motor = analogRead(motor_pin); // correct value is  -> (1023 - motor)
  int32_t elev = analogRead(x);
  int ail = analogRead(y);
  // Serial.print("Motor - ");
  // Serial.print(motor);
  // Serial.print(" elevator - ");
  // Serial.print(elev);
  // Serial.print(" ailerons - ");
  // Serial.println(ail2);
  data.elev = takeAngle(elev);
  data.left = takeAngle(ail);
  data.right = data.left;
  data.throttle = manageThrottle(1023 - motor);
  Serial.print("Throttle: ");
  Serial.println(data.throttle);
  bool ok = radio.write(&data, sizeof(data));

  if (ok) {
    Serial.println("    Sent successfully");
  } else {
    Serial.println("     Send failed");
  }

  delay(20);
}

