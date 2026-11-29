#include <Servo.h>

// Servo
Servo servo1;
Servo servo2;

// TCS3200
#define S0 2
#define S1 3
#define S2 4
#define S3 5
#define OUT 6

// LDR
#define LDR1 A1
#define LDR2 A2

#define IR0 8

// Motor
#define IN1 11
#define IN2 12

int pieceColor = -1;
bool colorRead;
void setup() {

  Serial.begin(9600);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);

  pinMode(LDR1, INPUT);
  pinMode(LDR2, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // تفعيل TCS3200
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  servo1.attach(9);
  servo2.attach(10);

  servo1.write(50);
  servo2.write(55);

  // تشغيل السير
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  pinMode(IR0, INPUT);

  Serial.println("System Started!");

}

void loop() {

  // قراءة اللون إذا لم يكن هناك قطعة مسجلة
  if (digitalRead(IR0) == LOW && pieceColor == -1) {
    // إيقاف السير
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);

    // انتظار استقرار القطعة
    delay(3000);

    // قراءة اللون
    pieceColor = readColor();

    if (pieceColor == 1)
      Serial.println("RED");
    else if (pieceColor == 2)
      Serial.println("GREEN");
    else
      Serial.println("OTHER");

    // إعادة تشغيل السير
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    // انتظار مغادرة القطعة
    while (digitalRead(IR0) == LOW)
    {
      Serial.println("Waiting for piece....");
      delay(100);
    }
      
  }

  int L1 = analogRead(LDR1);
  int L2 = analogRead(LDR2);



  // Servo 1 RED
  if (L1 > 500 && pieceColor == 1) {

    servo1.write(13);
    delay(4000);
    servo1.write(50);

    pieceColor = -1;
    colorRead = false;

    while (analogRead(LDR1) > 500)
      ;
  }

  // Servo 2
  if (L2 > 500 && pieceColor == 2) {

    servo2.write(13);
    delay(4000);
    servo2.write(55);

    pieceColor = -1;
    colorRead = false;

    while (analogRead(LDR2) > 500)
      ;
  }

  // القطع الأخرى
  if (L2 < 500 && pieceColor == 0) {

    pieceColor = -1;
    colorRead = false;

    while (analogRead(LDR2) > 500)
      ;
  }
}

//--------------------------------
/*
int readColor() {

  int red = 0, green = 0, blue = 0;
  Serial.println("reding color..");
  for (int i = 0; i < 10; i++) {

    digitalWrite(S2, LOW);
    digitalWrite(S3, LOW);
    red += pulseIn(OUT, LOW);
    Serial()
      digitalWrite(S2, HIGH);
    digitalWrite(S3, HIGH);
    green += pulseIn(OUT, LOW);

    digitalWrite(S2, LOW);
    digitalWrite(S3, HIGH);
    blue += pulseIn(OUT, LOW);
  }

  red /= 10;
  green /= 10;
  blue /= 10;
  // عدّل هذه القيم حسب المعايرة

  if (blue < green && blue < red)
    return 1;

  if (green > red && red < blue)
    return 2;

  return 0;
}
*/
int readColor() {
  // Read RED
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  int redFrequency = pulseIn(OUT, LOW);

  // Read BLUE
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  int blueFrequency = pulseIn(OUT, LOW);

  // Read GREEN
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  int greenFrequency = pulseIn(OUT, LOW);

  Serial.print("Red: ");
  Serial.print(redFrequency);

  Serial.print(" | Green: ");
  Serial.print(greenFrequency);

  Serial.print(" | Blue: ");
  Serial.println(blueFrequency);

   if (redFrequency < greenFrequency && redFrequency < blueFrequency) {

    Serial.println("RED");
    return 1;

  }

  if (blueFrequency < redFrequency && blueFrequency < greenFrequency) {

    Serial.println("BLUE");
    return 3;
  }

  if (greenFrequency < redFrequency ) {

    Serial.println("GREEN");
    return 2;
  }

  delay(300);
}
