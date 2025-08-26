#include <Arduino.h>
#include "mbslave.h"

long timVar = 0;
long interval = 1000; 

void testFunc() { //testovací funkce

  if(millis() - timVar > interval) {

    coilTest();   //testování s integrovanou LED na první Coile
    inRegTest(); //testování registrů náhodnou hodnotou
    timVar = millis();   
  }
}

void setup() {

  ledInit();
  modbusSetup();
  
}

void loop() {
  modbusLoop();
  testFunc();
  delay(50);
}

