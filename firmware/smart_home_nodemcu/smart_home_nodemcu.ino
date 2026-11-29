/**
 * IoT-Based Smart Home Automation & Safety System
 * Microcontroller: NodeMCU ESP8266 V3 (LoLin)
 * Sensors: MQ-2 Gas Sensor (A0), DHT11 Temp/Humidity (D4), LDR Light Sensor (D1), Door Pushbutton (D2)
 * Actuators: 5V DC Exhaust Fan via NPN BJT (D3), SG90 Door Servo (D5), Room White LED (D6), Red Alarm LED (D7), Piezo Buzzer (D8)
 */

#include <ESP8266WiFi.h>
#include <DHT.h>
#include <Servo.h>

// -------------------- PIN DEFINITIONS --------------------
#define MQ2_PIN         A0   // Analog gas concentration input from MQ-2
#define DHT_PIN         D4   // DHT11 Data pin (GPIO2)
#define LDR_PIN         D1   // LDR voltage-divider input (GPIO5)
#define DOOR_BTN_PIN    D2   // Exterior door pushbutton (GPIO4)
#define FAN_BJT_PIN     D3   // Base of NPN BJT driving 5V DC Exhaust Fan (GPIO0)
#define SERVO_PIN       D5   // SG90 Door Servo PWM pin (GPIO14)
#define ROOM_LED_PIN    D6   // Interior White Room Lighting LED (GPIO12)
#define ALARM_LED_PIN   D7   // Exterior Red Emergency LED (GPIO13)
#define BUZZER_PIN      D8   // 5V Active Piezo Buzzer (GPIO15)

// -------------------- CONSTANTS & THRESHOLDS -------------
#define DHTTYPE         DHT11
#define GAS_THRESHOLD   450  // Analog threshold (0-1023) for butane/LPG leak detection
#define TEMP_THRESHOLD  32.0 // Auto-cooling fan trigger temperature (C)

DHT dht(DHT_PIN, DHTTYPE);
Servo doorServo;

bool isDoorOpen = false;
bool lastBtnState = HIGH;
unsigned long lastTelemetryMs = 0;

void setup() {
  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);
  pinMode(DOOR_BTN_PIN, INPUT_PULLUP);
  pinMode(FAN_BJT_PIN, OUTPUT);
  pinMode(ROOM_LED_PIN, OUTPUT);
  pinMode(ALARM_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(FAN_BJT_PIN, LOW);
  digitalWrite(ROOM_LED_PIN, LOW);
  digitalWrite(ALARM_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();
  doorServo.attach(SERVO_PIN);
  doorServo.write(0); // Initialize door in closed position

  Serial.println("==========================================");
  Serial.println("   Smart Home Automation System Online    ");
  Serial.println("==========================================");
}

void loop() {
  // 1. Smart Ambient Lighting (LDR Day/Night Control)
  int isDark = digitalRead(LDR_PIN);
  digitalWrite(ROOM_LED_PIN, isDark ? HIGH : LOW);

  // 2. Smart Entrance Door Pushbutton & SG90 Servo Control
  bool currentBtnState = digitalRead(DOOR_BTN_PIN);
  if (lastBtnState == HIGH && currentBtnState == LOW) {
    isDoorOpen = !isDoorOpen;
    doorServo.write(isDoorOpen ? 90 : 0);
    Serial.printf("[DOOR] Entrance Door %s\n", isDoorOpen ? "OPENED (90 deg)" : "CLOSED (0 deg)");
    delay(250); // Debounce delay
  }
  lastBtnState = currentBtnState;

  // 3. Gas Leak Detection, Audible/Visual Alarm & Active Exhaust Ventilation
  int gasValue = analogRead(MQ2_PIN);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (gasValue >= GAS_THRESHOLD) {
    // Emergency State: Turn ON Exhaust Fan via NPN BJT & Pulse Alarm
    digitalWrite(FAN_BJT_PIN, HIGH);
    digitalWrite(ALARM_LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(150);
    digitalWrite(ALARM_LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    delay(150);
    Serial.printf("[ALERT] GAS LEAK DETECTED! MQ-2=%d | Exhaust Fan: ON | Alarm: ACTIVE\n", gasValue);
  } else {
    // Safe State: Disable Alarm; run Exhaust Fan only if room temp >= threshold
    digitalWrite(ALARM_LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    bool autoCool = (!isnan(temperature) && temperature >= TEMP_THRESHOLD);
    digitalWrite(FAN_BJT_PIN, autoCool ? HIGH : LOW);
  }

  // 4. Periodic Climate & System Telemetry Log (every 2 seconds)
  if (millis() - lastTelemetryMs >= 2000) {
    lastTelemetryMs = millis();
    Serial.printf("[TELEMETRY] Temp: %.1f C | Humidity: %.1f%% | MQ-2 Gas: %d | Light: %s | Door: %s\n",
                  isnan(temperature) ? 0.0 : temperature,
                  isnan(humidity) ? 0.0 : humidity,
                  gasValue,
                  isDark ? "NIGHT (LED ON)" : "DAY (LED OFF)",
                  isDoorOpen ? "OPEN" : "CLOSED");
  }
}
