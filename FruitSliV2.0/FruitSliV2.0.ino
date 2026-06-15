#include <AccelStepper.h>

// Pusher Stepper
#define pusher_DIR  9
#define pusher_PUL  8
AccelStepper pusher_stepper(AccelStepper::DRIVER, pusher_PUL, pusher_DIR);
#define l1  10
#define l2  11
#define maxPush   1300
#define pushConst 1220
int objLen=0;

// Slider Stepper
#define slider_DIR  3
#define slider_PUL  2
AccelStepper slider_stepper(AccelStepper::DRIVER, slider_PUL, slider_DIR);
#define l3  A0
#define slider_lim  850  

// Cutter Stepper
#define cutter_DIR 5
#define cutter_PUL 4
AccelStepper cutter_stepper(AccelStepper::DRIVER, cutter_PUL, cutter_DIR);
#define l4  A1 
#define cutter_lim  500

// Hopper Stepper
#define hopper_DIR 7
#define hopper_PUL 6
AccelStepper hopper_stepper(AccelStepper::DRIVER, hopper_PUL, hopper_DIR);
#define l5  A2

#define proxySen A4   
#define stepEn 13

void setup() {
  // put your setup code here, to run once:
  pinMode(l1, INPUT_PULLUP);  pinMode(l2, INPUT_PULLUP); 
  pinMode(l3, INPUT_PULLUP);  
  pinMode(l4, INPUT_PULLUP);
  pinMode(l5, INPUT_PULLUP);
  pinMode(proxySen, INPUT); 
  pinMode(stepEn  , OUTPUT);

  // digitalWrite(stepEn, HIGH);

  Serial.begin(115200); Serial.println();
  Serial.println("Fruit Slicer Ready V3.0.0.!!");
  allhoming();
  pusher_stepper.disableOutputs();
}

void loop() {
  // put your main code here, to run repeatedly:
  hopperUpDown();
}

void hopperUpDown(){
  hopper_stepper.setMaxSpeed(100);  hopper_stepper.setAcceleration(100);
  hopper_stepper.moveTo(-70);
  while(hopper_stepper.distanceToGo() != 0){
    detObj();
    hopper_stepper.run();
  }
  Serial.print("Hopper Up ");
  delay(100);


  hopper_stepper.moveTo(0);
  while(hopper_stepper.distanceToGo()!=0){
    detObj();
    hopper_stepper.run();
  }
  Serial.println("Hopper Up!!!");
  delay(100);

  // hopper_stepper.setMaxSpeed(150);  hopper_stepper.setSpeed(150);
  // while(digitalRead(l5) == HIGH){
  //   detObj();
  //   hopper_stepper.runSpeed();
  // }
  // hopper_stepper.stop();
  // Serial.print("Hopper Down ");
  // delay(100);
}

void detObj(){
  if(digitalRead(proxySen) == LOW){      
    Serial.println("\nObject Detected !!!");
    delay(500);
    pusher_stepper.setMaxSpeed(1000);   pusher_stepper.setAcceleration(200);  // Pusher Move
    pusher_stepper.moveTo(maxPush);     Serial.print("Pusher Move !!!  ");
    while(pusher_stepper.distanceToGo() !=  0){
      pusher_stepper.run();
      if(digitalRead(l2)  == LOW){  
        pusher_stepper.stop();          Serial.print(" Cut Fruit !!!  ");
        int pusher_step   = pusher_stepper.currentPosition(); Serial.print("  Stop At Step: "); Serial.println(pusher_step);
        objLen  = (pushConst -  pusher_step)*0.1;
        Serial.print("Fruit avg Size: "); Serial.print(objLen);  Serial.println("mm.");
        break;
      }
    }
  
    slider_stepper.setMaxSpeed(500);    slider_stepper.setAcceleration(500);  // Slider Move
    int calStep = ((objLen/2)-22)*25;
    if(calStep < slider_lim){
      slider_stepper.moveTo(calStep);   Serial.print("Slider Move !!! Reach To Step: "); Serial.println(calStep);   
      while(slider_stepper.distanceToGo()!=0){
        slider_stepper.run();
      }
    }

    cutter_stepper.setMaxSpeed(200);    cutter_stepper.setAcceleration(200);   //Cutter Move
    cutter_stepper.moveTo(cutter_lim);  Serial.print("Cutter Move !!! Reach To Step: "); Serial.print(cutter_lim);
    while(cutter_stepper.distanceToGo()!=0){
      cutter_stepper.run();
    }
    cutter_stepper.setMaxSpeed(-200);     cutter_stepper.setSpeed(-200);	Serial.print(" Cutter Move !!!  ");
    while(digitalRead(l4) == HIGH){
      cutter_stepper.runSpeed();
    }
    cutter_stepper.setCurrentPosition(0); cutter_stepper.stop();          Serial.println("Homing Done");

    pusher_stepper.moveTo(maxPush);     Serial.print("Pusher Forward to End  !!!   ");  //Pusher Move
    while(pusher_stepper.distanceToGo()!=0){
      pusher_stepper.run();
    }
    delay(500);   
    pusher_stepper.setMaxSpeed(-1000);    pusher_stepper.setSpeed(-500);	Serial.print("  Pusher Home !!!   ");
    while(digitalRead(l1) == HIGH){
      pusher_stepper.runSpeed();
    }
    pusher_stepper.stop();              pusher_stepper.setCurrentPosition(0); Serial.println("Homing Done");
  }
}

void allhoming(){
  pusher_stepper.setEnablePin(stepEn);    // All Stepper Enable are Common So..
  pusher_stepper.disableOutputs();        // Enable Stepper Movement

  pusher_stepper.setMaxSpeed(-1000);    pusher_stepper.setSpeed(-500);	Serial.print("Pusher Move !");
  while(digitalRead(l1) == HIGH){
    pusher_stepper.runSpeed();
  }
  pusher_stepper.setCurrentPosition(0); pusher_stepper.stop();          Serial.println("  Homing Done");
  
  slider_stepper.setMaxSpeed(-200);     slider_stepper.setSpeed(-200);  Serial.print("Slider Move !");
  while(digitalRead(l3) == HIGH){
    slider_stepper.runSpeed();
  }
  slider_stepper.setCurrentPosition(0); slider_stepper.stop();          Serial.println("  Homing Done");

  hopper_stepper.setMaxSpeed(120);      hopper_stepper.setSpeed(120);	  Serial.print("Hopper Move !");
  while(digitalRead(l5) == HIGH){
    hopper_stepper.runSpeed();
  }
  hopper_stepper.setCurrentPosition(0); hopper_stepper.stop();          Serial.println("  Homing Done");

  cutter_stepper.setMaxSpeed(-200);     cutter_stepper.setSpeed(-200);	Serial.print("Cutter Move !");
  while(digitalRead(l4) == HIGH){
    cutter_stepper.runSpeed();
  }
  cutter_stepper.setCurrentPosition(0); cutter_stepper.stop();          Serial.println("  Homing Done");

  pusher_stepper.enableOutputs();
}