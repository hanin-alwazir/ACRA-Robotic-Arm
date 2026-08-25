/*
     ACRA - Arduino Controlled Robotic Arm

   Reference:
   DIY Arduino Robot Arm Smartphone Control
   How To Mechatronics

   Modified for ACRA robotic arm:
   - Reduced servo movement speed for smoother arm motion
*/

#include <SoftwareSerial.h>
#include <Servo.h>

Servo servo01;
Servo servo02;
Servo servo03;
Servo servo04;
Servo servo05;
Servo servo06;

SoftwareSerial Bluetooth(3, 4); // Arduino(RX, TX) - HC-05 Bluetooth (TX, RX)

int servo1Pos, servo2Pos, servo3Pos, servo4Pos, servo5Pos, servo6Pos;
int servo1PPos, servo2PPos, servo3PPos, servo4PPos, servo5PPos, servo6PPos;

int servo01SP[50], servo02SP[50], servo03SP[50],
    servo04SP[50], servo05SP[50], servo06SP[50];

// Modified: slower automatic movement
int speedDelay = 30;

int index = 0;
String dataIn = "";

void setup() {

  servo01.attach(5);
  servo02.attach(6);
  servo03.attach(7);
  servo04.attach(8);
  servo05.attach(9);
  servo06.attach(10);

  Bluetooth.begin(38400);
  Bluetooth.setTimeout(1);

  delay(20);

  // Initial positions
  servo1PPos = 90;
  servo01.write(servo1PPos);

  servo2PPos = 150;
  servo02.write(servo2PPos);

  servo3PPos = 35;
  servo03.write(servo3PPos);

  servo4PPos = 140;
  servo04.write(servo4PPos);

  servo5PPos = 85;
  servo05.write(servo5PPos);

  servo6PPos = 80;
  servo06.write(servo6PPos);
}

void loop() {

  if (Bluetooth.available() > 0) {

    dataIn = Bluetooth.readString();

    // SERVO 1
    if (dataIn.startsWith("s1")) {

      String dataInS = dataIn.substring(2, dataIn.length());
      servo1Pos = dataInS.toInt();

      if (servo1PPos > servo1Pos) {
        for (int j = servo1PPos; j >= servo1Pos; j--) {
          servo01.write(j);
          delay(30);   // Modified from 20 -> 30
        }
      }

      if (servo1PPos < servo1Pos) {
        for (int j = servo1PPos; j <= servo1Pos; j++) {
          servo01.write(j);
          delay(30);   // Modified from 20 -> 30
        }
      }

      servo1PPos = servo1Pos;
    }


    // SERVO 2
    if (dataIn.startsWith("s2")) {

      String dataInS = dataIn.substring(2, dataIn.length());
      servo2Pos = dataInS.toInt();

      if (servo2PPos > servo2Pos) {
        for (int j = servo2PPos; j >= servo2Pos; j--) {
          servo02.write(j);
          delay(60);   // Modified from 50 -> 60
        }
      }

      if (servo2PPos < servo2Pos) {
        for (int j = servo2PPos; j <= servo2Pos; j++) {
          servo02.write(j);
          delay(60);
        }
      }

      servo2PPos = servo2Pos;
    }


    // SERVO 3
    if (dataIn.startsWith("s3")) {

      String dataInS = dataIn.substring(2, dataIn.length());
      servo3Pos = dataInS.toInt();

      if (servo3PPos > servo3Pos) {
        for (int j = servo3PPos; j >= servo3Pos; j--) {
          servo03.write(j);
          delay(40);   // Modified from 30 -> 40
        }
      }

      if (servo3PPos < servo3Pos) {
        for (int j = servo3PPos; j <= servo3Pos; j++) {
          servo03.write(j);
          delay(40);
        }
      }

      servo3PPos = servo3Pos;
    }


    // SERVO 4
    if (dataIn.startsWith("s4")) {

      String dataInS = dataIn.substring(2, dataIn.length());
      servo4Pos = dataInS.toInt();

      if (servo4PPos > servo4Pos) {
        for (int j = servo4PPos; j >= servo4Pos; j--) {
          servo04.write(j);
          delay(40);
        }
      }

      if (servo4PPos < servo4Pos) {
        for (int j = servo4PPos; j <= servo4Pos; j++) {
          servo04.write(j);
          delay(40);
        }
      }

      servo4PPos = servo4Pos;
    }


    // SERVO 5
    if (dataIn.startsWith("s5")) {

      String dataInS = dataIn.substring(2, dataIn.length());
      servo5Pos = dataInS.toInt();

      if (servo5PPos > servo5Pos) {
        for (int j = servo5PPos; j >= servo5Pos; j--) {
          servo05.write(j);
          delay(40);
        }
      }

      if (servo5PPos < servo5Pos) {
        for (int j = servo5PPos; j <= servo5Pos; j++) {
          servo05.write(j);
          delay(40);
        }
      }

      servo5PPos = servo5Pos;
    }


    // SERVO 6
    if (dataIn.startsWith("s6")) {

      String dataInS = dataIn.substring(2, dataIn.length());
      servo6Pos = dataInS.toInt();

      if (servo6PPos > servo6Pos) {
        for (int j = servo6PPos; j >= servo6Pos; j--) {
          servo06.write(j);
          delay(40);
        }
      }

      if (servo6PPos < servo6Pos) {
        for (int j = servo6PPos; j <= servo6Pos; j++) {
          servo06.write(j);
          delay(40);
        }
      }

      servo6PPos = servo6Pos;
    }


    // SAVE POSITION
    if (dataIn.startsWith("SAVE")) {

      servo01SP[index] = servo1PPos;
      servo02SP[index] = servo2PPos;
      servo03SP[index] = servo3PPos;
      servo04SP[index] = servo4PPos;
      servo05SP[index] = servo5PPos;
      servo06SP[index] = servo6PPos;

      index++;
    }


    // RUN SAVED MOVEMENTS
    if (dataIn.startsWith("RUN")) {
      runservo();
    }


    // RESET
    if (dataIn == "RESET") {

      memset(servo01SP, 0, sizeof(servo01SP));
      memset(servo02SP, 0, sizeof(servo02SP));
      memset(servo03SP, 0, sizeof(servo03SP));
      memset(servo04SP, 0, sizeof(servo04SP));
      memset(servo05SP, 0, sizeof(servo05SP));
      memset(servo06SP, 0, sizeof(servo06SP));

      index = 0;
    }
  }
}


// AUTOMATIC MODE
void runservo() {

  while (dataIn != "RESET") {

    for (int i = 0; i <= index - 2; i++) {

      if (Bluetooth.available() > 0) {

        dataIn = Bluetooth.readString();

        if (dataIn == "PAUSE") {

          while (dataIn != "RUN") {

            if (Bluetooth.available() > 0) {

              dataIn = Bluetooth.readString();

              if (dataIn == "RESET") {
                break;
              }
            }
          }
        }


        if (dataIn.startsWith("ss")) {

          String dataInS = dataIn.substring(2, dataIn.length());

          speedDelay = dataInS.toInt();
        }
      }


      // SERVO 1
      if (servo01SP[i] > servo01SP[i + 1]) {

        for (int j = servo01SP[i]; j >= servo01SP[i + 1]; j--) {
          servo01.write(j);
          delay(speedDelay);
        }

      } else if (servo01SP[i] < servo01SP[i + 1]) {

        for (int j = servo01SP[i]; j <= servo01SP[i + 1]; j++) {
          servo01.write(j);
          delay(speedDelay);
        }
      }


      // SERVO 2
      if (servo02SP[i] > servo02SP[i + 1]) {

        for (int j = servo02SP[i]; j >= servo02SP[i + 1]; j--) {
          servo02.write(j);
          delay(speedDelay);
        }

      } else if (servo02SP[i] < servo02SP[i + 1]) {

        for (int j = servo02SP[i]; j <= servo02SP[i + 1]; j++) {
          servo02.write(j);
          delay(speedDelay);
        }
      }


      // SERVO 3
      if (servo03SP[i] > servo03SP[i + 1]) {

        for (int j = servo03SP[i]; j >= servo03SP[i + 1]; j--) {
          servo03.write(j);
          delay(speedDelay);
        }

      } else if (servo03SP[i] < servo03SP[i + 1]) {

        for (int j = servo03SP[i]; j <= servo03SP[i + 1]; j++) {
          servo03.write(j);
          delay(speedDelay);
        }
      }


      // SERVO 4
      if (servo04SP[i] > servo04SP[i + 1]) {

        for (int j = servo04SP[i]; j >= servo04SP[i + 1]; j--) {
          servo04.write(j);
          delay(speedDelay);
        }

      } else if (servo04SP[i] < servo04SP[i + 1]) {

        for (int j = servo04SP[i]; j <= servo04SP[i + 1]; j++) {
          servo04.write(j);
          delay(speedDelay);
        }
      }


      // SERVO 5
      if (servo05SP[i] > servo05SP[i + 1]) {

        for (int j = servo05SP[i]; j >= servo05SP[i + 1]; j--) {
          servo05.write(j);
          delay(speedDelay);
        }

      } else if (servo05SP[i] < servo05SP[i + 1]) {

        for (int j = servo05SP[i]; j <= servo05SP[i + 1]; j++) {
          servo05.write(j);
          delay(speedDelay);
        }
      }


      // SERVO 6
      if (servo06SP[i] > servo06SP[i + 1]) {

        for (int j = servo06SP[i]; j >= servo06SP[i + 1]; j--) {
          servo06.write(j);
          delay(speedDelay);
        }

      } else if (servo06SP[i] < servo06SP[i + 1]) {

        for (int j = servo06SP[i]; j <= servo06SP[i + 1]; j++) {
          servo06.write(j);
          delay(speedDelay);
        }
      }
    }
  }
}
