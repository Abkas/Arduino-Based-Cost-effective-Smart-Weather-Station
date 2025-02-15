#include <LiquidCrystal_I2C.h>

//LED    LIGHTS
int redPin = 11;
int bluePin = 12;
int greenPin = 13;

//BUZZER
const int buzzer = 10;

//LCD
LiquidCrystal_I2C lcd1(0x20, 16, 2);
LiquidCrystal_I2C lcd2(0x21, 16, 2);
LiquidCrystal_I2C lcd3(0x22, 16, 2);

//WI-FI
int wifiModel = 9;

void setup()
{
  lcd1.init();
  lcd1.clear();
  lcd1.backlight();
  lcd1.setCursor(0, 0);
  lcd1.print("READY");

  lcd2.init();
  lcd2.clear();
  lcd2.backlight();
  lcd2.setCursor(0, 0);
  lcd2.print("READY");

  lcd3.init();
  lcd3.clear();
  lcd3.backlight();
  lcd3.setCursor(0, 0);
  lcd3.print("READY");
  
  Serial.begin(9600);  // Initialize serial communication
}

void setColor(int redValue, int greenValue,  int blueValue) 
{
  analogWrite(redPin, redValue);
  analogWrite(greenPin,  greenValue);
  analogWrite(bluePin, blueValue);
}


void loop()
{
  // Check if data is available to read
  if (Serial.available() > 0) {
    // Read the incoming data as a string
    String receivedData = Serial.readStringUntil('\n');  // Read data until newline character
    
    // Split the received string into individual values
    int firstComma = receivedData.indexOf(',');
    int secondComma = receivedData.indexOf(',', firstComma + 1);
    int thirdComma = receivedData.indexOf(',', secondComma + 1);
    int fourthComma = receivedData.indexOf(',', thirdComma + 1);
    
    // Extract values from the string
    float temperature = receivedData.substring(0, firstComma).toFloat();
    int resistorValue = receivedData.substring(firstComma + 1, secondComma).toInt();
    int gasPercentage = receivedData.substring(secondComma + 1, thirdComma).toInt();
    int humidityPercentage = receivedData.substring(thirdComma + 1, fourthComma).toInt();
    int rain = receivedData.substring(fourthComma + 1).toInt();
    
    // Print the received data to Serial Monitor
    
    //CONDITION
    
    Serial.print("Weather Condition Resistor Value: ");
    Serial.print(resistorValue);
    Serial.print(", ");
    
    lcd3.setCursor(0, 0);
    lcd3.print("WEATHER CONDITION: ");
    lcd3.setCursor(0, 1);
    
    if (resistorValue < 300)
  {
  lcd3.clear();
  lcd3.setCursor(0, 0);
  lcd3.print("WEATHER CONDITION: ");
  lcd3.setCursor(0, 1);
  lcd3.print("DARK");
	}
	else if (resistorValue >= 300 && resistorValue < 500) 
	{
  lcd3.clear();
  lcd3.setCursor(0, 0);
  lcd3.print("WEATHER CONDITION: ");
  lcd3.setCursor(0, 1);   
  lcd3.print("OVERCAST");
	}
	else if (resistorValue >= 500 && resistorValue < 800) 
	{
  lcd3.clear();
  lcd3.setCursor(0, 0);
  lcd3.print("WEATHER CONDITION: ");
  lcd3.setCursor(0, 1);    
  lcd3.print("CLOUDY");
	}
	else if (resistorValue >= 800)
	{
  lcd3.clear();
  lcd3.setCursor(0, 0);
  lcd3.print("WEATHER CONDITION: ");
  lcd3.setCursor(0, 1);
  lcd3.print("SUNNY");
	}

    
    
    //TEMPERATURE
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" °C, ");
    
    lcd1.clear();
    lcd1.setCursor(0, 0);
    lcd1.print("Temp: ");
    lcd1.setCursor(0, 1);
    lcd1.print(temperature);
    lcd1.print("C");
    
    delay(1000);
   
    
     //LED CHANGING
  	if (temperature > 50){
    setColor(255 , 0, 0);
  	delay(1000);
  }
  else if (temperature< 0){
    setColor(0 , 0 , 255);
    delay(1000);
  }
  else{
    setColor(0, 255 , 0);
    delay(1000);
  }
    
    //HUMIDITY
    Serial.print("HUMIDITY: ");
    Serial.print(humidityPercentage);
    Serial.print(" %, ");
    
    lcd1.clear();
    lcd1.setCursor(0, 0);
    lcd1.print("HUMIDITY: ");
    lcd1.setCursor(0, 1);
    lcd1.print(humidityPercentage);
    lcd1.print("%");
    delay(1000);
    
 
    //GAS
    if (gasPercentage > 60){
       tone(buzzer , 1000);
   	   delay(300);
    }
    else{
      noTone(buzzer);
    }
    
    Serial.print("Gas Percentage: ");
    Serial.print(gasPercentage);
    Serial.print(" %, ");
    
    lcd2.clear();
    lcd2.setCursor(0, 0);
    lcd2.print("HARMFUL GAS: ");
    lcd2.setCursor(0, 1);
    lcd2.print(gasPercentage);
    lcd2.print("%");
    delay(1000);

   
    //RAINFALL
  
    Serial.print("RAINFALL: ");
    Serial.print(rain);
    Serial.println(" cm");
    
    lcd2.clear();
    lcd2.setCursor(0, 0);
    lcd2.print("RAINFALL: ");
    lcd2.setCursor(0, 1);
    lcd2.print(rain);
    lcd2.print("cm");
    delay(1000);
  }
}
