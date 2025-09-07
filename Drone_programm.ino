#include <ESP32Servo.h>
#include <SPI.h>
#include <RF24.h>
#include <nRF24L01.h>
#include <stdio.h>
#include <printf.h>

Servo elevator;
Servo aileron1;   
Servo aileron2;   
Servo esc;         
RF24 radio(17, 5); 
const uint64_t address = 0xF0F0F0F0E1LL;

struct Data {
  int32_t elev;
  int32_t left;
  int32_t right;
  int32_t throttle;
};

int esc_pin = 13;
int elevator_pin = 12;
int aileron1_pin = 13;
int aileron2_pin = 14;



void manageDevices(int elevator_val, int leftAil, int rightAil, int motor_val) {
      elevator.write(elevator_val);
      aileron1.write(leftAil);
      aileron2.write(rightAil);
      esc.writeMicroseconds(motor_val);
}

void setup() {
    Serial.begin(115200);
    printf_begin();
    bool a = radio.begin();
    delay(3000);
    if (!a) {
     Serial.println("NRF NOT FOUND!");
     while (1);
    }
    else {
      Serial.println("NRF FOUND OK!");
      radio.printDetails();
    }
    radio.setDataRate(RF24_1MBPS);
    radio.setPALevel(RF24_PA_MIN);
    radio.setCRCLength(RF24_CRC_16);
    radio.setAutoAck(false);
    radio.setChannel(0x60);
    radio.openReadingPipe(1, address);
    radio.startListening();
    radio.printDetails();

    elevator.attach(elevator_pin);
    aileron1.attach(aileron1_pin);
    aileron2.attach(aileron2_pin);

    //ESC initialization
    Serial.println("ESC initialization");
    // esc.setPeriodHertz(50);
    esc.attach(esc_pin, 1000, 2000);

    esc.writeMicroseconds(2000);
    delay(4000);

    esc.writeMicroseconds(1000);
    delay(2000);
    Serial.println("ESC initialized");

}

Data data;

void loop() {
    if (radio.available()) {
      radio.read(&data, sizeof(data));
      Serial.print("Received: x - ");
      Serial.print(data.x);
      Serial.print(", y - ");
      Serial.print(data.y);
      Serial.print(", throttle - ");
      Serial.println(data.throttle);
      delay(200);
    }
    else {
      Serial.println("Dont Recive!!!");
    }
    manageDevices(data.elev, data.left, data.right, data.throttle);
    delay(20);
}