#include <Servo.h>

Servo moto;

const int servoPin = 3;
const int sensorPin = 7;
const int motorPin1 = 12;
const int motorPin2 = 13;

int cm = 0;


long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);

  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);

  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(triggerPin, LOW);

  pinMode(echoPin, INPUT);

  return pulseIn(echoPin, HIGH, 30000);
}

void setup()
{
  moto.attach(servoPin);
  moto.write(90);

  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);

  Serial.begin(9600);

  stopMotors();
  delay(1000);
}

void loop()
{
  // الحركة للأمام لمدة 30 ثانية
  moveForDuration(true, 30000);

  stopMotors();
  delay(1000);

  // الحركة للخلف لمدة 60 ثانية
  moveForDuration(false, 60000);

  stopMotors();
  delay(1000);

  // تبديل اتجاه الحركة لمدة 60 ثانية
  // 5 ثوان أمام + 5 ثوان خلف × 6
  for (int i = 0; i < 6; i++)
  {
    moveForDuration(true, 5000);
    moveForDuration(false, 5000);
  }

  stopMotors();

  // يمنع تكرار التسلسل
  while (true)
  {
    checkObstacle();
    delay(100);
  }
}

void moveForDuration(bool forwardDirection, unsigned long duration)
{
  unsigned long startTime = millis();

  while (millis() - startTime < duration)
  {
    cm = getDistance();

    Serial.print("Distance: ");
    Serial.print(cm);
    Serial.println(" cm");

    if (cm <= 10)
    {
      avoidObstacle();
    }
    else
    {
      if (forwardDirection)
      {
        moveForward();
      }
      else
      {
        moveBackward();
      }
    }

    delay(50);
  }
}

int getDistance()
{
  long duration = readUltrasonicDistance(sensorPin, sensorPin);

  if (duration == 0)
  {
    return 400;
  }

  return duration * 0.01723;
}

void checkObstacle()
{
  cm = getDistance();

  Serial.print("Distance: ");
  Serial.print(cm);
  Serial.println(" cm");

  if (cm <= 10)
  {
    avoidObstacle();
  }
}

void avoidObstacle()
{
  stopMotors();
  delay(300);

  moto.write(0);
  delay(700);

  moto.write(180);
  delay(700);

  moto.write(90);
  delay(500);

  moveBackward();
  delay(1000);

  stopMotors();
}

void moveForward()
{
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
}

void moveBackward()
{
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, HIGH);
}

void stopMotors()
{
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
}
