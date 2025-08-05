#include <Stepper.h>

const int stepsPerRevolution = 1700;

// Creates an instance of stepper class
// Pins entered in sequence IN1-IN3-IN2-IN4 for proper step sequence
Stepper myStepper = Stepper(stepsPerRevolution, 8, 10, 9, 11);
int RainSensor = 4;
bool RainDetected = LOW;
int sensorValue = 0;

void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(15);
  pinMode(RainSensor, INPUT);
}

void loop() {
  
  sensorValue = digitalRead(RainSensor);  
  Serial.println("Rain Sensor Value: " + String(sensorValue));

  if (sensorValue == 1 && RainDetected == LOW) {
    // Rotate CW slowly at 5 RPM
    Serial.println("clockwise");
    myStepper.step(stepsPerRevolution);
    RainDetected = HIGH;
    delay(1000);
  }
  else if (sensorValue == 0 && RainDetected == HIGH){
    // Rotate CCW quickly at 10 RPM
    Serial.println("counterclockwise");
    myStepper.step(-stepsPerRevolution);
    RainDetected = LOW;
    delay(1000);
  }

}


