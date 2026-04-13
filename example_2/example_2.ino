#include <AFMotor.h>
#include <SoftwareSerial.h>

// 定義藍牙接腳：A5 為 RX (接藍牙 TX), A4 為 TX (接藍牙 RX)
SoftwareSerial bluetooth(A5, A4); 

AF_DCMotor motor(3, MOTOR12_64KHZ); // Motor connected to M3

const int TOUCH_PIN = A0; // Touch sensor SIG connected to A0

bool motorState = false;      // Current state of the motor (true = ON)
int lastTouchState = LOW;     // Previous state of the touch sensor

void setup() 
{
  bluetooth.begin(9600);   // JDY-30 預設速率通常是 9600
  Serial.begin(9600);
  pinMode(TOUCH_PIN, INPUT);
  
  
  motor.setSpeed(400);
  motor.run(RELEASE);

  bluetooth.println("Bluetooth Connected!");
}

void loop() 
{
  

  while (bluetooth.available()) 
  {
    char cmd = bluetooth.read(); // 讀取藍牙傳來的字元
    Serial.print("Received BT cmd: ");
    Serial.println(cmd);

    if (cmd == 'F') {         // Forward 前進
      motorState = true;
      motor.run(FORWARD);
      bluetooth.println("Moving Forward");
    } 
    else if (cmd == 'S') {    // Stop 停止
      motorState = false;
      motor.run(RELEASE);
      bluetooth.println("Stopped");
    }
    else if (cmd == 'B') {    // Backward 後退
      motor.run(BACKWARD);
      bluetooth.println("Moving Backward");
    }

    bluetooth.flush();
    delay(200);
  }

  int currentTouchState = digitalRead(TOUCH_PIN);

  // Check if the sensor was JUST touched (Transition from LOW to HIGH)
  if (currentTouchState == HIGH && lastTouchState == LOW) 
  {
    motorState = !motorState; // Flip the state (ON becomes OFF, OFF becomes ON)
    
    {
      Serial.println("BT is not available");

      // controlled by sensor

      if (motorState) 
      {
        Serial.println("Manually control motor: ON");
        motor.run(FORWARD);
      } else 
      {
        Serial.println("Manually control motor: OFF");
        motor.run(RELEASE);
      }
      
      // Small delay to prevent "double-triggering" from one tap
      delay(200); 
    }
  }

  // Save the current state for the next loop
  lastTouchState = currentTouchState;
}