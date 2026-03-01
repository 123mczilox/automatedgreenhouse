#include "DHT.h"

// --- PIN CONNECTIONS ---
#define DHTPIN 2          // DHT11 Data pin to D2
#define DHTTYPE DHT11
#define MOISTURE_PIN A0   // Soil Sensor Signal to A0
#define PUMP_RELAY 3      // Pump Relay (K1) to D3
#define FAN_RELAY 4       // Fan Relay (K2) to D4
#define RED_LED 13        // Red LED (Pump Indicator) to D13
#define GREEN_LED 12      // Green LED (Fan Indicator) to D12

// --- CALIBRATION LIMITS ---
int dryLimit = 850;       // If Soil > 850, Pump turns ON
int hotLimit = 28;        // If Temp > 28, Fan turns ON (Adjusted for easy testing)

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  pinMode(PUMP_RELAY, OUTPUT);
  pinMode(FAN_RELAY, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  // --- INITIAL STATE: FORCE EVERYTHING OFF ---
  // For your blue relay: HIGH is OFF, LOW is ON
  digitalWrite(PUMP_RELAY, HIGH); 
  digitalWrite(FAN_RELAY, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  Serial.println("--- GREENHOUSE SYSTEM ONLINE ---");
}

void loop() {
  float temp = dht.readTemperature();
  int moisture = analogRead(MOISTURE_PIN);

  // --- PUMP & RED LED CONTROL (K1) ---
  if (moisture > dryLimit) { 
    digitalWrite(PUMP_RELAY, LOW);   // Turn Relay ON
    analogWrite(RED_LED, 200);       // Turn Red LED ON
    Serial.print("PUMP: ON | ");
  } else {
    digitalWrite(PUMP_RELAY, HIGH);  // Turn Relay OFF
    digitalWrite(RED_LED, 0);        // Turn Red LED OFF
    Serial.print("PUMP: OFF | ");
  }

  // --- FAN & GREEN LED CONTROL (K2) ---
  if (temp > hotLimit) {
    digitalWrite(FAN_RELAY, LOW);    // Turn Relay ON
    analogWrite(GREEN_LED, 200);     // Turn Green LED ON
    Serial.print("FAN: ON | ");
  } else {
    digitalWrite(FAN_RELAY, HIGH);   // Turn Relay OFF
    digitalWrite(GREEN_LED, 0);      // Turn Green LED OFF
    Serial.print("FAN: OFF | ");
  }

  // --- MONITORING DATA ---
  Serial.print("Temp: "); Serial.print(temp);
  Serial.print("C | Soil: "); Serial.println(moisture);

  delay(2000); // Wait 2 seconds between updates
}
