#include<Arduino.h>
#define TRIG 9
#define ECHO 10
#define BUZZ 8
#define BTN 7
#define THR 30

unsigned long last_sos=0;
int sos_on=0;

long get_dist(){
  long sum=0;
  int cnt=0;
  for(int i=0;i<3;i++){
    digitalWrite(TRIG,LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG,HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG,LOW);
    long d=pulseIn(ECHO,HIGH,25000);
    if(d>0){
      long cm=(d*343)/20000;
      if(cm>=3&&cm<=400){sum+=cm;cnt++;}
    }
    delay(15);
  }
  return cnt?sum/cnt:-1;
}

void alert_buzz(long cm){
  if(cm>0&&cm<=THR){
    int gap=map(cm,3,THR,40,220);
    tone(BUZZ,2400);
    delay(50);
    noTone(BUZZ);
    delay(gap);
  }else{
    noTone(BUZZ);
  }
}

void check_sos(long cm){
  if(digitalRead(BTN)==LOW){
    unsigned long now=millis();
    if(now-last_sos>250){
      last_sos=now;
      sos_on=!sos_on;
      Serial.print("{\"event\":\"SOS_ALERT\",\"status\":");
      Serial.print(sos_on?"\"ACTIVE\"":"\"CLEARED\"");
      Serial.print(",\"distance_cm\":");
      Serial.print(cm);
      Serial.println("}");
      for(int i=0;i<3;i++){
        tone(BUZZ,3200,100);
        delay(140);
      }
    }
  }
}

void setup(){
  pinMode(TRIG,OUTPUT);
  pinMode(ECHO,INPUT);
  pinMode(BUZZ,OUTPUT);
  pinMode(BTN,INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("{\"status\":\"VISIONGUARD_READY\",\"mode\":\"HW\"}");
}

void loop(){
  long cm=get_dist();
  check_sos(cm);
  alert_buzz(cm);
  Serial.print("{\"distance_cm\":");
  Serial.print(cm);
  Serial.print(",\"obstacle\":");
  Serial.print((cm>0&&cm<=THR)?"true":"false");
  Serial.println("}");
  delay(150);
}
