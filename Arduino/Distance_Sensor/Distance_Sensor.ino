#include <Wire.h>
#include <WireData.h>

const int trigPin = 10;
const int echoPin = 9;
const int myAddress = 0x08;

float duration, distance;

void setup() {
  Wire.begin(myAddress);
  Wire.onRequest(i2cRequest);
  Wire.onReceive(i2cReceive);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop(){

//i2cRequest();
//Serial.println("Loop: ");
//delay(100);
  
}

void i2cReceive(int n){
  Serial.println("distance");
  while(Wire.available()){
    byte cmd = Wire.read();
  }
  }

void i2cRequest(){
  Serial.println("Loop: ");
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(25);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = (duration*.0343)/2;
  uint8_t* ptr = (uint8_t*) &distance;
  Wire.write(ptr,4);
  Serial.print("Distance: ");
  Serial.println(distance);
  //wireWriteData(distance);

}
