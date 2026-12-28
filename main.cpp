#include <Wire.h>
#include<Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int trig=16;
const int echo=17;
const int buzzer=18;

float duration;
float water_level;
float tank_size=355;
int water_levelp;
int percent;
int pst_percent=0;
Adafruit_SSD1306 oled(128,64,&Wire,-1);


void show_statusoled(){
  if(percent == pst_percent){
    return;
  }
  else{
    if(0<=water_levelp && water_levelp<20){
      oled.clearDisplay();
      oled.setCursor(0,0);
      oled.print("WATER LEVEL: ");
      oled.print(water_levelp);
      oled.print("%");
      oled.setCursor(0, 10);
      oled.print("EMPTY");
    }
    else if(20<=water_levelp && water_levelp<45){
      oled.clearDisplay();
      oled.setCursor(0,0);
      oled.print("WATER LEVEL: ");
      oled.print(water_levelp);
      oled.print("%");
      oled.setCursor(0, 10);
      oled.print("LOW");
    }
    else if(45<=water_levelp && water_levelp<80){
      oled.clearDisplay();
      oled.setCursor(0,0);
      oled.print("WATER LEVEL: ");
      oled.print(water_levelp);
      oled.print("%");
      oled.setCursor(0, 10);
      oled.print("NORMAL");
    }
    else if(80<=water_levelp && water_levelp<90){
      oled.clearDisplay();
      oled.setCursor(0,0);
      oled.print("WATER LEVEL: ");
      oled.print(water_levelp);
      oled.print("%");
      oled.setCursor(0, 10);
      oled.print("ALMOST FULL");
    }
    else if(90<=water_levelp && water_levelp<97){
      oled.clearDisplay();
      oled.setCursor(0,0);
      oled.print("WATER LEVEL: ");
      oled.print(water_levelp);
      oled.print("%");
      oled.setCursor(0, 10);
      oled.print("FULL");
    }
    else if(97<=water_levelp){
      oled.clearDisplay();
      oled.setCursor(0,0);
      oled.print("WATER LEVEL: ");
      oled.print(water_levelp);
      oled.print("%");
      oled.setCursor(0, 10);
      oled.print("!!OVERFLOW!!");
    }
    oled.display();
  }
}


void buzz_tone(){
  if(0<=water_levelp && water_levelp<20){
    for(int i=0;i<2;i++){
      ledcWriteTone(buzzer,0);
      delayMicroseconds(10);
      ledcWriteTone(buzzer,1000);
      delay(50);
      ledcWriteTone(buzzer,1100);
      delay(50);
      ledcWriteTone(buzzer,1200);
      delay(50);
      ledcWriteTone(buzzer,0);
    }
    delay(500);
  }
  else if(20<=water_levelp && water_levelp<45){
    ledcWriteTone(buzzer,0);
  }
  else if(45<=water_levelp && water_levelp<80){
    ledcWriteTone(buzzer,0);
  }
  else if(80<=water_levelp && water_levelp<90){
    ledcWriteTone(buzzer,0);
  }
  else if(90<=water_levelp && water_levelp<97){
    for(int i=0;i<2;i++){
      ledcWriteTone(buzzer,0);
      delayMicroseconds(10);
      ledcWriteTone(buzzer,1200);
      delay(50);
      ledcWriteTone(buzzer,1100);
      delay(50);
      ledcWriteTone(buzzer,1000);
      delay(50);
      ledcWriteTone(buzzer,0);
    }
    delay(500);
  }
  else if(97<=water_levelp){
    ledcWriteTone(buzzer,0);
    delayMicroseconds(10);
    ledcWriteTone(buzzer,500);
    delay(100);
    ledcWriteTone(buzzer,0);
    delay(100);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  ledcAttach(buzzer,2000,8);
  lcd.init();
  lcd.backlight();
  if(!oled.begin(SSD1306_SWITCHCAPVCC,0x3c)){
    Serial.println("OLED NOT FOUND");
    while(true);
  }
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
}

void loop() {
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  duration=pulseIn(echo,HIGH);
  water_level=(duration*0.034)/2;
  water_levelp=(water_level/tank_size)*100;
  percent = water_levelp;
  Serial.println(water_level);
  Serial.print(water_levelp);
  Serial.println("%");

  show_statusoled();
  buzz_tone();
  
  pst_percent = water_levelp;
}