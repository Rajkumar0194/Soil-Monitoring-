#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <ModbusMaster.h>
#include <SoftwareSerial.h>

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27,16,2);

// ---------------- DHT ----------------
#define DHTPIN 2
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ---------------- SOIL ----------------
#define SOIL_PIN A0

// ---------------- RELAY ----------------
#define RELAY_PIN 3

// ---------------- BUZZER ----------------
#define BUZZER_PIN 9

// ---------------- COLOR SENSOR ----------------
#define S0 4
#define S1 5
#define S2 6
#define S3 7
#define COLOR_OUT 8

// ---------------- MAX485 ----------------
#define MAX485_DE_RE 12

SoftwareSerial rs485(10,11); // RO, DI
ModbusMaster node;

// ---------------- VARIABLES ----------------
float temperature;
float humidity;
int moisture;

uint16_t nitrogen;
uint16_t phosphorus;
uint16_t potassium;

int redValue;
int greenValue;
int blueValue;

String detectedColor="Unknown";

unsigned long lcdTimer=0;
bool screenToggle=false;

// ------------ BUZZER FUNCTION ------------
void beep(int times){
  for(int i=0;i<times;i++){
    digitalWrite(BUZZER_PIN,HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN,LOW);
    delay(200);
  }
}

// ------------ RS485 CONTROL ------------
void preTransmission(){
digitalWrite(MAX485_DE_RE,HIGH);
}

void postTransmission(){
digitalWrite(MAX485_DE_RE,LOW);
}

void setup(){

Serial.begin(9600);

pinMode(RELAY_PIN,OUTPUT);
pinMode(BUZZER_PIN,OUTPUT);

pinMode(S0,OUTPUT);
pinMode(S1,OUTPUT);
pinMode(S2,OUTPUT);
pinMode(S3,OUTPUT);
pinMode(COLOR_OUT,INPUT);

digitalWrite(S0,HIGH);
digitalWrite(S1,LOW);

pinMode(MAX485_DE_RE,OUTPUT);
digitalWrite(MAX485_DE_RE,LOW);

dht.begin();

lcd.init();
lcd.backlight();
lcd.print("Smart Soil");
delay(2000);
lcd.clear();

rs485.begin(9600);

node.begin(1,rs485);
node.preTransmission(preTransmission);
node.postTransmission(postTransmission);
}

void loop(){

// -------- DHT --------
temperature=dht.readTemperature();
humidity=dht.readHumidity();

if(isnan(temperature)) temperature=0;
if(isnan(humidity)) humidity=0;

// -------- SOIL --------
moisture=analogRead(SOIL_PIN);

// -------- RELAY CONTROL --------
if(moisture<500){
digitalWrite(RELAY_PIN,HIGH);
beep(2); // 🔊 Soil dry → 2 beeps
}
else{
digitalWrite(RELAY_PIN,LOW);
}

// -------- NPK SENSOR --------
uint8_t result=node.readHoldingRegisters(0x0000,3);

if(result==node.ku8MBSuccess){
nitrogen=node.getResponseBuffer(0);
phosphorus=node.getResponseBuffer(1);
potassium=node.getResponseBuffer(2);
}

// -------- COLOR SENSOR --------
digitalWrite(S2,LOW);
digitalWrite(S3,LOW);
redValue=pulseIn(COLOR_OUT,LOW);

digitalWrite(S2,HIGH);
digitalWrite(S3,HIGH);
greenValue=pulseIn(COLOR_OUT,LOW);

digitalWrite(S2,LOW);
digitalWrite(S3,HIGH);
blueValue=pulseIn(COLOR_OUT,LOW);

// -------- COLOR LOGIC --------
if(redValue<greenValue && redValue<blueValue)
detectedColor="Red";

else if(greenValue<redValue && greenValue<blueValue)
detectedColor="Green";

else if(blueValue<redValue && blueValue<greenValue)
detectedColor="Blue";

else
detectedColor="Unknown";

// -------- LCD DISPLAY --------
if(millis()-lcdTimer>3000){

lcdTimer=millis();
screenToggle=!screenToggle;

lcd.clear();

if(!screenToggle){

lcd.setCursor(0,0);
lcd.print("N:");
lcd.print(nitrogen);
lcd.print(" P:");
lcd.print(phosphorus);

lcd.setCursor(0,1);
lcd.print("K:");
lcd.print(potassium);
lcd.print(" ");
lcd.print(detectedColor);

}
else{

lcd.setCursor(0,0);
lcd.print("T:");
lcd.print(temperature);
lcd.print("C H:");
lcd.print(humidity);

lcd.setCursor(0,1);
lcd.print("M:");
lcd.print(moisture);

}
}

// -------- SERIAL TO ESP32 --------
Serial.print(temperature);
Serial.print(",");

Serial.print(humidity);
Serial.print(",");

Serial.print(moisture);
Serial.print(",");

Serial.print(nitrogen);
Serial.print(",");

Serial.print(phosphorus);
Serial.print(",");

Serial.print(potassium);
Serial.print(",");

Serial.println(detectedColor);

beep(1); // 🔊 Data sent → 1 beep

delay(2000);
}