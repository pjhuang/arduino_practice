#include <AFMotor.h>
#include <SoftwareSerial.h>

// 定義藍牙接腳：A5 為 RX (接藍牙 TX), A4 為 TX (接藍牙 RX)
SoftwareSerial bluetooth(A5, A4); 

AF_DCMotor motor1(1); // 馬達連接在 M1

void setup() {
  bluetooth.begin(9600);   // JDY-30 預設速率通常是 9600
  Serial.begin(9600);      // 用於電腦序列埠監控
  
  motor1.setSpeed(200);    // 設定馬達速度 (0-255)
  motor1.run(RELEASE);
  
  bluetooth.println("Bluetooth Connected!");
}

void loop() {
  if (bluetooth.available()) 
  {
    char cmd = bluetooth.read(); // 讀取藍牙傳來的字元
    Serial.print("Received: ");
    Serial.println(cmd);

    if (cmd == 'F') {         // Forward 前進
      motor1.run(FORWARD);
      bluetooth.println("Moving Forward");
    } 
    else if (cmd == 'S') {    // Stop 停止
      motor1.run(RELEASE);
      bluetooth.println("Stopped");
    }
    else if (cmd == 'B') {    // Backward 後退
      motor1.run(BACKWARD);
      bluetooth.println("Moving Backward");
    }
  }
}