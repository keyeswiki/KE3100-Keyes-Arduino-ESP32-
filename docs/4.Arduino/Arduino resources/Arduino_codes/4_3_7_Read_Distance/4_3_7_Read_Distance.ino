const int trigPin = 14;
const int echoPin = 13;

float readSensorData();

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.println("Ultrasonic sensor:");  
}

void loop() {
  float distance = readSensorData();
  Serial.print("distance: ");
  Serial.print(distance);   
  Serial.println(" cm");
  delay(100);
}

float readSensorData() {
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  unsigned long microsecond = pulseIn(echoPin, HIGH);
  float distance = microsecond / 29.00 / 2;
  return distance;
}