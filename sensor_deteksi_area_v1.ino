int ledRed = 12;
int ledBlue = 8;
int buzzer = 7;
int ledGreen = 5;
int ledWhite = 9;
int clearButton = 10;

//SENSOR
int trig = 2;
int echo = 4;

float duration, distance;

unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL = 100; //membaca 100mils (10x/detik)

unsigned long lastToggleBlink = 0;
bool blinkState = false;

// Batas maksimal sensor yang masih dianggap "valid" (HC-SR04 akurat sampai ~300-400cm,
// di atas itu biasanya noise). Sesuaikan kalau perlu.
const float MAX_VALID_DISTANCE = 300.0;

enum Zone { ZONE_NONE, ZONE_NEAR, ZONE_MID, ZONE_FAR };
Zone currentZone = ZONE_NONE;

//interval kedip
const unsigned long BLINK_NEAR = 50;
const unsigned long BLINK_MID = 700;
const unsigned long BLINK_FAR = 1000;
const unsigned long BLINK_NORMALLY = 2000;

void setup() {
  Serial.begin(9600);
  
  // put your setup code here, to run once:
  pinMode(clearButton, INPUT_PULLUP);
  pinMode(ledRed, OUTPUT);
  pinMode(ledBlue,OUTPUT);
  pinMode(ledGreen,OUTPUT);
  pinMode(ledWhite, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

}

float bacaSensorNya() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 25000);

  if (duration == 0){
    ///0 = timeout, gak ada echo yang balik dalam waktu 26000 microseconds maka dianggap tidak terdeteksi
    return -1;
  }

  float rangeDetect = duration * 0.034 / 2;
  return rangeDetect;
}

void loop(){

  if (!digitalRead(clearButton)) {
    while (true) {
      noTone(buzzer);
      digitalWrite(ledRed, LOW);
      digitalWrite(ledBlue, LOW);
      digitalWrite(ledGreen, LOW);
    }  
  }

  unsigned long now = millis();

  //baca sensor tiap sensor interval, tanpa delay.
  if (now - lastSensorRead >= SENSOR_INTERVAL){

    lastSensorRead = now; //lakukan update pada lastSensorRead (update data terakhir)
    float baca = bacaSensorNya();

    if (baca > 0 && baca <= MAX_VALID_DISTANCE) {
      distance = baca;

      if (distance < 100){
        currentZone = ZONE_NEAR;  
      } else if (distance < 200){
        currentZone = ZONE_MID;
      } else {
        currentZone = ZONE_FAR;
      }

      Serial.print("Terdeteksi: ");
      Serial.print(distance);
      Serial.println(" cm");

    
    } else { //selain di atas, berati tidak ada object yangg valid.

        currentZone = ZONE_NONE;
        Serial.println(" Gak ada objek terdeteksi");
    }
      
  }
  
  //Update untuk aksi
  switch (currentZone) {
    case ZONE_NEAR:
      digitalWrite(ledBlue, LOW);
      handleBlink(ledRed, BLINK_NEAR, now);
      tone(buzzer, 1000);
      break;
      
    case ZONE_MID:
      digitalWrite(ledRed, LOW);
      handleBlink(ledBlue, BLINK_MID, now);
      (blinkState) ? tone(buzzer, 2000) : noTone(buzzer);
      break;
      
    case ZONE_FAR:
      digitalWrite(ledBlue, LOW);
      handleBlink(ledGreen, BLINK_FAR, now);
      (blinkState) ? tone(buzzer, 1000) : noTone(buzzer);
      break;
      
    case ZONE_NONE:
      handleBlink(ledWhite, BLINK_NORMALLY, now);
      digitalWrite(ledRed, LOW);
      digitalWrite(ledBlue, LOW);
      digitalWrite(ledGreen, LOW);
      noTone(buzzer);
      break;
  }
   
}

// Kedipin LED tertentu dengan interval tertentu, tanpa delay()
void handleBlink(int pin, unsigned long interval, unsigned long now){

  if (now - lastToggleBlink >= interval) {

    lastToggleBlink = now; //update informasi
    blinkState = !blinkState;
    digitalWrite(pin, blinkState ? HIGH : LOW);
        
  }

  
}

//void loop() {
//  // put your main code here, to run repeatedly:
//   digitalWrite(trig, LOW);
//   delayMicroseconds(2); //delay off untuk mastiin pin dalam kaeadaan low dulu.
//   digitalWrite(trig, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(trig, LOW);
//
//   duration = pulseIn(echo, HIGH);
//   distance = duration * 0.034 / 2;
//
//   
//
//   if (distance < 100 && distance > 0) {
//      digitalWrite(ledRed, HIGH);
//      delay(50);
//      digitalWrite(ledRed, LOW);
//      delay(50);
//
//      tone(buzzer, 1000);
//    } else if (distance < 200 && distance > 0) {
//        digitalWrite(ledBlue, HIGH);
//        delay(700);
//        digitalWrite(ledBlue, LOW);
//        delay(700);
//  
//        tone(buzzer, 2000);
//        delay(100);
//        noTone(buzzer);
//        delay(100);
//      } else if (distance > 200 && distance < 335) {
//          digitalWrite(ledGreen, HIGH);
//          delay(1000);
//          digitalWrite(ledGreen, LOW);
//          delay(1000);
//    
//          tone(buzzer, 1000);
//          delay(100);
//          noTone(buzzer);
//          delay(700);
//        } else {
//            noTone(buzzer);
//            digitalWrite(ledRed, LOW);
//          }
//
//   Serial.print("Terdeteksi: ");
//   Serial.print(distance);
//   Serial.println(" cm");
//   

   
