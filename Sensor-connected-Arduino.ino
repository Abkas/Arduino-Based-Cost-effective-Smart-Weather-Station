// TEMPERATURE SENSOR
const int tempSensorPin = A1;
float voltage;
float temperature;

// WEATHER SENSOR
int pResistor = A0;
int resistorValue = 0;

// GAS SENSOR
int gasPin = A3;
float sensorValue = 0;

// HUMIDITY SENSOR
int humiditySensor = A2;
int humiditySensorOutput = 0;

// WATER LEVEL
const int trigPin = 7;
const int echoPin = 6;
long duration;
int distance;


void setup()
{ 
  pinMode(tempSensorPin , INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);  // Initialize serial communication
  delay(100);
}

void loop()
{
  int sensorValue = analogRead(tempSensorPin);
  voltage = sensorValue * (5.0 / 1023.0);
  temperature = (voltage - 0.5) * 100.0; 

  // WEATHER CONDITION
  resistorValue = analogRead(pResistor);
  
  // GAS SENSOR
  sensorValue = analogRead(gasPin);
  int gasPercentage = map(sensorValue, 0, 720, 0, 100);
  
  // HUMIDITY SENSOR
  humiditySensorOutput = analogRead(humiditySensor);
  int humidityPercentage = map(humiditySensorOutput, 0, 1023, 0, 100);

  // RAINFALL MEASUREMENT

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  float rain = 0.01723 * duration;
  delay(10);

  // Send the sensor data as a comma-separated string
  String dataToSend = String(temperature) + "," + String(resistorValue) + "," + String(gasPercentage) + "," + String(humidityPercentage) + "," + String(rain);
  Serial.println(dataToSend);  // Send the data over serial to the receiving Arduino
  
  delay(1000);  // Wait for 1 second before sending the next set of data
}
