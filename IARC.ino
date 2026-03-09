#include <LiquidCrystal_I2C.h>
#include <QTRSensors.h>
#include "Adafruit_VL53L0X.h"
#include "Adafruit_MPU6050.h"
#include "analogWrite.h"

const int ML_PWM = 18; const int ML_DIR = 5;
const int MR_PWM = 19; const int MR_DIR = 17;
const int sensorCount = 8;

int sensorValues[sensorCount];

int currentState = 0;
int currentSpeed = 150;

int KP = 25;
int KI = 0;
int KD = 10;
int pastError = 0;


QTRSensors qtr;
LiquidCrystal_I2C display(0x27 , 16 , 2);
Adafruit_VL53L0X sensorTOF = Adafruit_VL53L0X();
Adafruit_MPU6050 gyro = Adafruit_MPU6050();

void setup() {
  display.init();
  display.backlight();
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){13, 12, 14, 27, 26, 25, 33, 32},  sensorCount);

  pinMode(ML_PWM , OUTPUT);
  pinMode(MR_PWM , OUTPUT);
  
  if (!sensorTOF.begin()) { 
    Serial.println("TIME OF FLIGHT SENSOR FAILED.")
    while (1);
  }

  if (!gyro.begin()) { 
    Serial.println("GYROSCOPE FAILED.")
    while (1);
  }  
  calibrateBot();
  display.setCursor(0, 0);
  display.print("BOT IS READY.");


}


void loop() {

  VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);
  if ( measure < 150 ){
    stopBot();
    return;
  }

  uint16_t position = qtr.readLineBlack(sensorValues);
  if (sensorValues[0] > 800 && sensorValues[7] > 800){
    handleNode(sensorValues);
  }
  else{
    followLine(position , currentSpeed);
  }

}


void stopBot(){
  driveForward(0,0);
  rotateAngle(180);
  return;
}



void handleNode(uint8_t position){

  int c = sensorValues[0];
  int d = sensorValues[7];
  
  driveForwardFixed(30);

   // CURRENTLY TRIES TO MOVE +3CM 

  int a = sensorValues[0];
  int b = sensorvalues[7];

  driveForwardFixed(30);  

  int decimal = (a * 8) + (b * 4) + (c * 2) + d ;
  display.setCursor(0,0);
  display.print("LED NODE DECIMAL VALUE" );
  display.print(decimal);
  processNodeLogic(decimal);

}



void processNodeLogic(int x ){
  if (currentState  == 0){
    int limit = (float) x / 5;
    currentSpeed = map(limit , 0 , 3 , 0 , 255);
    currentState = 1;
  }

  if (currentState == 1  && x == 0){
    currentSpeed = 200;
    currentState = 2;
  }

  if (currentState = 2){
    int angle = x * 10;
    rotateAngle(angle);
    currentState = 3;
  }
}


void driveForward(int leftSpeed, int rightSpeed){
  digitalWrite(ML_DIR, leftSpeed > 0 ? HIGH : LOW);
  analogWrite(ML_PWM, abs(leftSpeed));
  digitalWrite(MR_DIR, rightSpeed > 0 > HIGH: LOW);
  analogWrite(MR_PWM, abs(rightSpeed));
}

void rotateAngle(int angle){

}


void followLine(int speed){
 
}
