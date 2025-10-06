#include <SoftwareSerial.h>

// pins for communication with msp430
SoftwareSerial msp430(2, 3);  // rx on pin 2, tx on pin 3

void setup() {
  // initialize serial ports
  Serial.begin(9600);      // usb to pc
  msp430.begin(9600);      // pins 2,3 to msp
  
  // nano built-in led
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  
  // initial menu
  Serial.println("=================================");
  Serial.println("Arduino Nano - Bridge MSP430/PC");
  Serial.println("=================================");
  Serial.println("Commands:");
  Serial.println("- HOLA");
  Serial.println("- LED");
  Serial.println("- TEMP");
  Serial.println("=================================");
}

void loop() {
  // check if something was typed in the monitor
  if (Serial.available() > 0) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();
    
    if(comando.length() > 0) {
      msp430.println(comando);   // send to msp
      Serial.print(">>> ");
      Serial.println(comando);   // echo back
    }
  }
  
  // check if msp sent something back
  if (msp430.available() > 0) {
    char respuesta = msp430.read();
    Serial.print(respuesta);     // display in monitor
  }
}
