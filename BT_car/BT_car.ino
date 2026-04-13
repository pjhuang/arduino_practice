#include <AFMotor.h>
#include <SoftwareSerial.h>

// 定義藍牙接腳：A5 為 RX (接藍牙 TX), A4 為 TX (接藍牙 RX)
SoftwareSerial bluetooth(A5, A4); 

AF_DCMotor motor1(1, MOTOR12_64KHZ); // Motor connected to M1
AF_DCMotor motor2(2, MOTOR12_64KHZ); // Motor connected to M2

// AF_DCMotor motor3(3, MOTOR12_64KHZ); // Motor connected to M1

const int TOUCH_PIN = A0; // Touch sensor SIG connected to A0

bool motorState = false;      // Current state of the motor (true = ON)
int lastTouchState = LOW;     // Previous state of the touch sensor

void setup() 
{
  bluetooth.begin(9600);   // JDY-30 預設速率通常是 9600
  Serial.begin(9600);
  pinMode(TOUCH_PIN, INPUT);
  
  motor_init();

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
      motor_forward();
      bluetooth.println("Moving Forward");
    } 
    else if (cmd == 'S') {    // Stop 停止
      motorState = false;
      motor_stop();
      bluetooth.println("Stopped");
    }
    else if (cmd == 'B') {    // Backward 後退
      motor_backward();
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
        motor_forward();
      } else 
      {
        Serial.println("Manually control motor: OFF");
        motor_stop();
      }
      
      // Small delay to prevent "double-triggering" from one tap
      delay(200); 
    }
  }

  // Save the current state for the next loop
  lastTouchState = currentTouchState;
}

void motor_init()
{
  motor1.setSpeed(400);
  motor1.run(RELEASE);

  motor2.setSpeed(400);
  motor2.run(RELEASE);

  // motor3.setSpeed(400);
  // motor3.run(RELEASE);
}

void motor_forward()
{
  motor1.setSpeed(255); //Define maximum velocity
  motor1.run(FORWARD); //rotate the motor clockwise
  motor2.setSpeed(255); //Define maximum velocity
  motor2.run(FORWARD); //rotate the motor clockwise

  // motor3.run(FORWARD); //rotate the motor clockwise
}

void motor_backward()
{
  motor1.setSpeed(255); //Define maximum velocity
  motor1.run(BACKWARD); //rotate the motor clockwise
  motor2.setSpeed(255); //Define maximum velocity
  motor2.run(BACKWARD); //rotate the motor clockwise

  // motor3.run(BACKWARD); //rotate the motor clockwise
}

void motor_leftturn()
{
  motor1.setSpeed(255); //Define maximum velocity
  motor1.run(FORWARD); //rotate the motor anti-clockwise
  motor2.setSpeed(255); //Define maximum velocity
  motor2.run(BACKWARD); //rotate the motor anti-clockwise  
}

void motor_rightturn()
{
  motor1.setSpeed(255); //Define maximum velocity
  motor1.run(BACKWARD); //rotate the motor anti-clockwise
  motor2.setSpeed(255); //Define maximum velocity
  motor2.run(FORWARD); //rotate the motor anti-clockwise  
}

void motor_stop()
{
  motor1.setSpeed(0); //Define minimum velocity
  motor1.run(RELEASE); //stop the motor when release the button
  motor2.setSpeed(0); //Define minimum velocity
  motor2.run(RELEASE); //rotate the motor clockwise

  // motor3.run(RELEASE); //stop the motor when release the button
}
