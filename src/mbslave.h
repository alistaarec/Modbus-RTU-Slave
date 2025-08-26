#ifndef MBSLAVE_H
#define MBSLAVE_H

#include "Arduino.h"
#include "ModbusRTUSlave.h"
#include "SoftwareSerial.h"


#define mb_baud 19200  //BAUD
#define mb_uid 10      //ID Slave Stanice
#define de_pin 2      //DE/RE Pin 
#define rx_pin 10       //RX pin
#define tx_pin 11       //TX pin
#define LED 13          //Integrovaná LED

SoftwareSerial MBserial (rx_pin, tx_pin); //RX, TX

ModbusRTUSlave modbus(MBserial, de_pin);

const uint8_t numCoils = 10;  //definice počtu Coil - cívek
bool coils[numCoils];

const uint8_t numInputRegisters = 10; //definice počtu vstupních registrů
uint16_t inputRegisters[numInputRegisters];

void modbusSetup() {
    modbus.configureCoils(coils, numCoils);
    modbus.configureInputRegisters(inputRegisters, numInputRegisters);

    MBserial.begin(mb_baud);
    modbus.begin(mb_uid, mb_baud, SERIAL_8N1);
}


void modbusLoop() {

    modbus.poll();
}

void ledInit () {
    pinMode(LED, OUTPUT);
}

void coilTest() {
    digitalWrite(LED, coils[0]);
}

void inRegTest(){
    inputRegisters[0] = random(255);
    inputRegisters[1] = random(255);
}


#endif