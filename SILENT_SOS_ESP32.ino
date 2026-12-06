#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// SENSOR AND LCD
#define EYE_SENSOR 27
LiquidCrystal_I2C lcd(0x27, 16, 2);

// WIFI DETAILS
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// TELEGRAM DETAILS
String botToken = "YOUR_BOT_TOKEN";
String chatID = "YOUR_CHAT_ID";

// BLINK VARIABLES
int lastState = LOW;
int stableState = LOW;
int blinkCount = 0;

unsigned long debounceTime = 0;
unsigned long lastBlinkTime = 0;

const unsigned long debounceDelay = 100;
const unsigned long blinkTimeout = 1500;

#define BLINK_STATE HIGH

// URL ENCODING
String urlEncode(String text) {
  String encoded = "";
  char c;
  char code0;
  char code1;

  for (int i = 0; i < text.length(); i++) {
    c = text.charAt(i);

    if (isalnum(c) || c == '-' || c == '_' ||
        c == '.' || c == '~') {
      encoded += c;
    } else {
      code1 = (c & 0xF) + '0';
      if ((c & 0xF) > 9) code1 = (c & 0xF) - 10 + 'A';

      c = (c >> 4) & 0xF;
      code0 = c + '0';
      if (c > 9) code0 = c - 10 + 'A';

      encoded += '%';
      encoded += code0;
      encoded += code1;
    }
  }

  return encoded;
}

// SEND TELEGRAM MESSAGE
void sendTelegram(String message) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Alert not sent!");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure(); // Prototype testing only

  HTTPClient https;

  String url = "https://api.telegram.org/bot" +
               botToken +
               "/sendMessage?chat_id=" +
               chatID +
               "&text=" + urlEncode(message);

  if (https.begin(client, url)) {

    int httpCode = https.GET();

    if (httpCode > 0) {
      Serial.println("TELEGRAM NOTIFICATION SENT");
      Serial.println(https.getString());
    } else {
      Serial.println("TELEGRAM FAILED");
    }

    https.end();
  }
}

// WIFI CONNECTION
void connectWiFi() {

  WiFi.begin(ssid, password);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  Serial.print("Connecting to WiFi");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 15000) {

    delay(500);
    Serial.print(".");
  }

  lcd.clear();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");
    Serial.println(WiFi.localIP());

    lcd.setCursor(0, 0);
    lcd.print("WIFI CONNECTED");

  } else {

    Serial.println("\nWiFi Connection Failed");

    lcd.setCursor(0, 0);
    lcd.print("WIFI OFFLINE");
  }

  delay(1500);
}

// SETUP
void setup() {

  Serial.begin(115200);

  pinMode(EYE_SENSOR, INPUT);

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SILENT SOS");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM START");

  connectWiFi();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SILENT SOS");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");

  Serial.println("SILENT SOS SYSTEM READY");
}

// MAIN LOOP
void loop() {

  int sensorValue = digitalRead(EYE_SENSOR);

  Serial.print("SENSOR: ");
  Serial.println(sensorValue);

  if (sensorValue != lastState) {
    debounceTime = millis();
  }

  if (millis() - debounceTime > debounceDelay) {

    if (sensorValue != stableState) {

      stableState = sensorValue;

      if (stableState == BLINK_STATE) {

        blinkCount++;
        lastBlinkTime = millis();

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("BLINK DETECTED");

        Serial.println("BLINK DETECTED");
      }
    }
  }

  lastState = sensorValue;

  // PROCESS BLINK COUNT
  if (blinkCount > 0 &&
      millis() - lastBlinkTime > blinkTimeout) {

    lcd.clear();

    if (blinkCount == 1) {

      lcd.setCursor(0, 0);
      lcd.print("NORMAL BLINK");

      Serial.println("NORMAL BLINK");

    }

    else if (blinkCount == 2) {

      lcd.setCursor(0, 0);
      lcd.print("I NEED WATER");

      Serial.println("WATER REQUEST");

      sendTelegram(
        "SILENT SOS ALERT!\n"
        "Patient needs WATER.\n"
        "Please attend immediately."
      );

    }

    else {

      lcd.setCursor(0, 0);
      lcd.print("EMERGENCY HELP");

      Serial.println("EMERGENCY HELP");

      sendTelegram(
        "EMERGENCY ALERT!\n"
        "Patient needs IMMEDIATE HELP!\n"
        "Please attend immediately."
      );
    }

    blinkCount = 0;

    delay(1500);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SILENT SOS");

    lcd.setCursor(0, 1);
    lcd.print("SYSTEM READY");
  }

  // RECONNECT WIFI IF DISCONNECTED
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
  }
}
