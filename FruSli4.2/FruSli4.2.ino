#include <AccelStepper.h>
#include <Adafruit_NeoPixel.h>

//ON OFF RING
#define OF_NUM_LEDS     8  
#define OF_PIN_LED_ring A11 
#define OF_POWERBTN     A12 
int state  = LOW;
Adafruit_NeoPixel PWRRing = Adafruit_NeoPixel(OF_NUM_LEDS, OF_PIN_LED_ring, NEO_GRB + NEO_KHZ800);

//Mode Ring 
#define NUM_LEDS          12 
#define PIN_LED_ring      A8 
#define PIN_LEFT_BUTTON   A10 
#define PIN_RIGHT_BUTTON  A9 
int mode = 0;
Adafruit_NeoPixel ring    = Adafruit_NeoPixel(NUM_LEDS, PIN_LED_ring, NEO_GRB + NEO_KHZ800);

// Pusher Stepper
#define pusher_DIR  3
#define pusher_PUL  2
AccelStepper pusher_stepper(AccelStepper::DRIVER, pusher_PUL, pusher_DIR);
#define l1  A0   // no
#define l2  A1   // nc
#define maxPush   1450
#define pushConst 1220
int objLen=0;

// Slider Stepper
#define slider_DIR  5
#define slider_PUL  4
AccelStepper slider_stepper(AccelStepper::DRIVER, slider_PUL, slider_DIR);
#define l3  A2  //no
#define slider_lim  -1000  

//Hopper Motor
#define hopMotor1   10 
#define hopMotor2   11
#define hopMotor3   12
#define hopperSpeed 80
#define l4 A3  //nc

//Cutter Motor
#define cutMotor1   8 
#define cutMotor2   9

// Vibrate Stepper
#define vibrate_DIR  7
#define vibrate_PUL  6
AccelStepper vibrate_stepper(AccelStepper::DRIVER, vibrate_PUL, vibrate_DIR);

#define proxySen A4   
#define stepEn 13

void setup() {
  // put your setup code here, to run once:
  ring.begin();         ring.show();  
  PWRRing.begin();      PWRRing.show();  //PWRRing.setBrightness(50); 

  pinMode(OF_POWERBTN ,INPUT_PULLUP);
  pinMode(PIN_LEFT_BUTTON, INPUT_PULLUP); pinMode(PIN_RIGHT_BUTTON,INPUT_PULLUP);

  pinMode(l1, INPUT_PULLUP);  pinMode(l2, INPUT_PULLUP); 
  pinMode(l3, INPUT_PULLUP); 
  pinMode(hopMotor1, OUTPUT); pinMode(hopMotor2, OUTPUT); pinMode(hopMotor3, OUTPUT);  analogWrite(hopMotor3, hopperSpeed); pinMode(l4, INPUT_PULLUP);
  pinMode(cutMotor1, OUTPUT); pinMode(cutMotor2, OUTPUT); 

  pinMode(proxySen, INPUT); 
  pinMode(stepEn  , OUTPUT);

  // digitalWrite(stepEn, HIGH);

  Serial.begin(115200);   Serial.println();
  Serial.println("Fruit Slicer Ready V4.0.0.!!");

    
  for(int i = 0; i < PWRRing.numPixels(); i++){
    PWRRing.setPixelColor(i, 255, 0,  0);
    PWRRing.show();
    delay(100);
  }
 
  while (1) {
    pwrFun();
    if(state == 1 ){
      break;
    }
  }
  allhoming();
  pusher_stepper.disableOutputs();

  vibrate_stepper.setMaxSpeed(20000);   vibrate_stepper.setAcceleration(20000);
  Serial.println("SELECT MODE");
}

void loop() {
  // put your main code here, to run repeatedly:

  if(mode == 1 || mode == 2){
    Hopper_updown();
    detObj();
  }
  pwrFun(); modeFun();

}

void pwrFun(){
  if(digitalRead(A12) == LOW){
    state = !state;
    if(state == HIGH){
      for(int i = 0; i < PWRRing.numPixels(); i++){
        PWRRing.setPixelColor(i, 0, 255,  0);
        PWRRing.show();
        delay(100);
      }
    }else{
      for(int i = 0; i < PWRRing.numPixels(); i++){
        PWRRing.setPixelColor(i, 255, 0,  0);
        PWRRing.show();
        delay(100);
      }
      digitalWrite(hopMotor1, LOW);     digitalWrite(hopMotor2, LOW);
      ring.clear(); ring.show();
      mode = 0;
    }
  }
}

void modeFun(){
  if(digitalRead(A10) == LOW){
    if(state == HIGH){
      digitalWrite(hopMotor1, HIGH);    digitalWrite(hopMotor2, LOW);
      mode =1; // Slice + Wedge
      ring.clear();
      colorSegment(NUM_LEDS / 2, NUM_LEDS, 255, 255, 0);  
      ring.show();
    }
  }
  if(digitalRead(A9) == LOW){
    if(state == HIGH){
      digitalWrite(hopMotor1, HIGH);    digitalWrite(hopMotor2, LOW);
      mode =2;  // Wedge Only
      ring.clear();
      colorSegment(0, NUM_LEDS / 2 , 0, 255, 255);  
      ring.show(); ring.clear();
    }
  }
  if(state ==  HIGH && mode == 0){
    for(int i = 0; i < ring.numPixels(); i++){
      ring.setPixelColor(i, random(255), random(255),  random(255));
      ring.show();
      delay(50);
    }
    for(int i = 0; i < ring.numPixels() ; i++){
      ring.setPixelColor(i, 0, 0, 0, 0);
      ring.show();
      delay(50);
    }
  }
}

void Hopper_updown(){
  if(digitalRead(l4) == HIGH){
    digitalWrite(hopMotor1, LOW);     digitalWrite(hopMotor2, LOW);
    delay(300);
    digitalWrite(hopMotor1, HIGH);    digitalWrite(hopMotor2, LOW);
    delay(20);
  } 
}

void vibrate(){
  vibrate_stepper.moveTo(200);    
  while (vibrate_stepper.distanceToGo() != 0) {
    vibrate_stepper.run();
  }
  delay(100);
  
  vibrate_stepper.moveTo(0);
  while (vibrate_stepper.distanceToGo() != 0) {
    vibrate_stepper.run();
  }
  delay(100);
}

void detObj(){
  if(digitalRead(proxySen) == LOW){      
    Serial.println("\nObject Detected !!!");

    while(digitalRead(l4) == LOW);
    digitalWrite(hopMotor1, LOW); digitalWrite(hopMotor2, LOW);
    delay(100);

    if(mode == 1){
      vibrate();vibrate();vibrate();vibrate();vibrate();vibrate();
      wedge_slit();
    }else if (mode == 2){
      vibrate();vibrate();vibrate();vibrate();vibrate();vibrate();
      wedge();
    }

    delay(500);   
    pusher_stepper.setMaxSpeed(-1000);    pusher_stepper.setSpeed(-500);	Serial.print("  Pusher Home !!!   ");
    while(digitalRead(l1) == HIGH){
      pusher_stepper.runSpeed();
    }
    pusher_stepper.stop();              pusher_stepper.setCurrentPosition(0); Serial.println("Homing Done");
    digitalWrite(hopMotor1, HIGH); digitalWrite(hopMotor2, LOW);
  }
}

void  wedge_slit(){
  pusher_stepper.setMaxSpeed(1000);   pusher_stepper.setAcceleration(700);  // Pusher Move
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
  int calStep = ((objLen/2)-22)*25*-1;
  if(calStep >= slider_lim){
    slider_stepper.moveTo(calStep);   Serial.print("Slider Move !!! Reach To Step: "); Serial.println(calStep);   
    while(slider_stepper.distanceToGo()!=0){
      slider_stepper.run();
    }
  }

  digitalWrite(cutMotor1, LOW);  digitalWrite(cutMotor2, HIGH);
  delay(1000); // cut
  digitalWrite(cutMotor1, LOW);  digitalWrite(cutMotor2, LOW);
  delay(1000); // stop
  digitalWrite(cutMotor1, HIGH); digitalWrite(cutMotor2, LOW);
  delay(1000); //return
  digitalWrite(cutMotor1, LOW);  digitalWrite(cutMotor2, LOW);

  pusher_stepper.moveTo(maxPush);     Serial.print("Pusher Forward to End  !!!   ");
    pusher_stepper.run();
  }
  
}

void wedge(){
  pusher_stepper.setMaxSpeed(1000);   pusher_stepper.setAcceleration(700);  
  pusher_stepper.moveTo(maxPush);     Serial.print("Pusher Move !!!  ");
  while(pusher_stepper.distanceToGo()!=0){
    pusher_stepper.run();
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
  
  slider_stepper.setMaxSpeed(500);     slider_stepper.setSpeed(500);    Serial.print("Slider Move !");
  while(digitalRead(l3) == HIGH){
    slider_stepper.runSpeed();
  }
  slider_stepper.setCurrentPosition(0); slider_stepper.stop();          Serial.println("  Homing Done");

  digitalWrite(hopMotor1, HIGH); digitalWrite(hopMotor2, LOW);          Serial.print("Hopper Move !");
  while(digitalRead(l4) == LOW);
  digitalWrite(hopMotor1, LOW);  digitalWrite(hopMotor2, LOW);          Serial.println("  Homing Done");

  digitalWrite(cutMotor1, HIGH); digitalWrite(cutMotor2, LOW);          Serial.print("Cutter Move !");
  delay(1200);
  digitalWrite(cutMotor1, LOW);  digitalWrite(cutMotor2, LOW);          Serial.println("  Homing Done");

  pusher_stepper.enableOutputs();
}

void colorSegment(int start, int end, uint8_t r, uint8_t g, uint8_t b) {
  for (int i = start; i < end; i++) {
    ring.setPixelColor(i, ring.Color(r, g, b));
  }
  ring.show();
}