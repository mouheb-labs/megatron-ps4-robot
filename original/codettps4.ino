#include <PS4Controller.h>
#include "BTS7960.h"

const uint8_t EN1 = 13;
const uint8_t L_PWM1 = 25;
const uint8_t R_PWM1 = 26;
const uint8_t EN2 = 16;
const uint8_t L_PWM2 =32 ;
const uint8_t R_PWM2 =33;

BTS7960 motorController1(EN1, L_PWM1, R_PWM1);
BTS7960 motorController2(EN2, L_PWM2, R_PWM2);

const float maxSpeed = 255;
const float reducedSpeed = maxSpeed * 0.8; 
const float reducedSpeed1 = maxSpeed * 0.7;  

float currentSpeed = maxSpeed; 

void setup() 
{
  Serial.begin(115200); 
  PS4.begin("XX:XX:XX:XX:XX:XX"); 
}


void stopp() {
  motorController1.Stop();
  motorController2.Stop();
}

void droit(float vitesse) {
  motorController1.TurnRight(vitesse);
  motorController2.TurnRight(vitesse);
}

void gauche(float vitesse) {
  motorController1.TurnLeft(vitesse);
  motorController2.TurnLeft(vitesse);
}

void UP_RIGHT(float vitesse) {
    motorController1.TurnRight(vitesse);
  motorController2.Stop();

}

void UP_LEFT(float vitesse) {
   motorController2.TurnLeft(vitesse);
  motorController1.Stop();
}

void DOWN_LEFT(float vitesse) {
  motorController1.TurnLeft(vitesse);
  motorController2.Stop();
}

void DOWN_RIGHT(float vitesse) {
  motorController2.TurnRight(vitesse);
  motorController1.Stop();
}

void forward(float vitesse) {
  motorController1.TurnRight(vitesse);
  motorController2.TurnLeft(vitesse);
}

void backward(float vitesse) {
  motorController2.TurnRight(vitesse);
  motorController1.TurnLeft(vitesse);
}

void loop() 
{
  if (PS4.isConnected()) 
  {

   
      if (PS4.R2()) {
      currentSpeed = reducedSpeed1;
      Serial.println("Vitesse réduite à 60%");
    }
    if (PS4.L2()) {
      currentSpeed = maxSpeed;
      Serial.println("Vitesse maximale rétablie");
    }

   
    if (PS4.Square()) {
      if (currentSpeed<255){
         if (currentSpeed>200){
       UP_RIGHT(1.1*currentSpeed);
      }
      else{
        UP_RIGHT(1.4*currentSpeed);
      }
      }
      else {
        UP_RIGHT(0.8*currentSpeed);
      }
      Serial.println("Up Right");
    } 
    else if (PS4.Circle() ) {

       if (currentSpeed<255){
         if (currentSpeed>200){
       UP_LEFT(1.1*currentSpeed);
      }
      else{
        UP_LEFT(1.4*currentSpeed);
      }
      }
      else {
        UP_LEFT(0.8*currentSpeed);
      }
      Serial.println("Up left");
    }
    else if (PS4.Cross() && PS4.Right()) {
     if (currentSpeed<255){
         if (currentSpeed>200){
       DOWN_RIGHT(1.1*currentSpeed);
      }
      else{
        DOWN_RIGHT(1.4*currentSpeed);
      }
      }
      else {
        DOWN_RIGHT(currentSpeed);
      }
      Serial.println("DOWN_RIGHT");
    }
    else if (PS4.Cross() && PS4.Left()) {
     if (currentSpeed<255){
         if (currentSpeed>200){
       DOWN_LEFT(1.1*currentSpeed);
      }
      else{
        DOWN_LEFT(1.4*currentSpeed);
      }
      }
      else {
        DOWN_LEFT(currentSpeed);
      }
      Serial.println("DOWN_LEFT");
    }

    else if (PS4.Left()) {
      droit(currentSpeed);
      Serial.println("Droit");
    }
    else if (PS4.Right()) {
      gauche(currentSpeed);
      Serial.println("Gauche");
    }
    else if (PS4.Cross()) {
      backward(currentSpeed);
      Serial.println("Avance");
    }
    else if (PS4.Triangle()) {
     forward(currentSpeed);
      Serial.println("Recule");
    }
    else {
      stopp();
      Serial.println("Stop");
    }
  }
}