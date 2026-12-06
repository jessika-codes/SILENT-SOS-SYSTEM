# SILENT SOS – ESP32 Eye-Blink Alert System

An assistive-communication prototype that uses an eye-blink sensor, an ESP32, a 16x2 I2C LCD, Wi-Fi, and a Telegram bot to notify a caregiver of selected patient requests.

> **Important safety notice:** This is a hackathon/prototype project, not a certified medical or emergency-response device. Do not rely on it as the patient's only way to request help. Wi-Fi, power, sensor, Telegram, or internet failures can prevent an alert from reaching the caregiver. Test with a caregiver present.

## Features

- Reads a digital eye-blink sensor on ESP32 GPIO 27.
- Displays system status and interpreted blink patterns on a 16x2 I2C LCD.
- Connects to a 2.4 GHz Wi-Fi network.
- Sends Telegram messages for:
  - 1 blink: normal blink; no Telegram alert.
  - 2 blinks: water request.
  - 3 or more blinks: emergency help alert.
- Prints sensor readings and connection/notification status to Serial Monitor.

## Hardware

- ESP32 development board (select **ESP32 Dev Module** in Arduino IDE for a typical ESP32-WROOM DevKit; choose the matching board if yours is different).
- Digital eye-blink sensor module.
- 16x2 LCD with I2C backpack (configured for address `0x27`).
- Jumper wires.
- USB data cable.
- 2.4 GHz Wi-Fi access.

### Wiring

| Module | ESP32 |
|---|---|
| Eye sensor OUT / DO | GPIO 27 |
| Eye sensor VCC | Use the voltage specified by your sensor module |
| Eye sensor GND | GND |
| I2C LCD SDA | GPIO 21 |
| I2C LCD SCL | GPIO 22 |
| I2C LCD VCC | As required by the LCD module |
| I2C LCD GND | GND |

**Electrical note:** Check the sensor and LCD module voltage requirements before wiring. ESP32 GPIO pins are 3.3 V logic and are not 5 V tolerant. Do not connect a 5 V signal to an ESP32 GPIO.

## Software requirements

1. Arduino IDE 2.x.
2. ESP32 board support by Espressif Systems, installed through Boards Manager.
3. `LiquidCrystal_I2C` library installed through Library Manager.
4. The following headers are provided by the ESP32 Arduino core and do not need separate library installs:
   - `WiFi.h`
   - `WiFiClientSecure.h`
   - `HTTPClient.h`
   - `Wire.h`

## Telegram setup

1. Install/open Telegram on the caregiver's phone.
2. Search for the official `@BotFather` account.
3. Send `/start`, then `/newbot`.
4. Follow the prompts to create a bot and copy its HTTP API token.
5. Open the newly created bot chat and press **Start** (or send it a message).
6. Obtain the caregiver chat ID. One way is to open this URL in a browser after messaging the bot, replacing `<BOT_TOKEN>` with the token:

   `https://api.telegram.org/bot<BOT_TOKEN>/getUpdates`

7. Find the `message` → `chat` → `id` value in the JSON response. For a group, add the bot to the group and use the group's chat ID.
8. Keep the bot token private. Anyone with the token may be able to control the bot.

## Configure the sketch

Open `src/SILENT_SOS_ESP32.ino` and replace these placeholders:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

String botToken = "YOUR_BOT_TOKEN";
String chatID = "YOUR_CHAT_ID";
```

Also check the sensor's output polarity:

```cpp
#define BLINK_STATE HIGH
```

If your sensor output goes LOW when the eye closes, change `HIGH` to `LOW`. Confirm this using the Serial Monitor before relying on the system.

## Upload

1. Connect the ESP32 using a USB **data** cable.
2. In Arduino IDE, select **Tools → Board → esp32 → ESP32 Dev Module** (for a compatible generic ESP32 board).
3. Select the COM/serial port belonging to the ESP32.
4. Select the correct upload speed if needed.
5. Open `src/SILENT_SOS_ESP32.ino`, verify the credentials and polarity, then click **Upload**.
6. Open Serial Monitor at **115200 baud**.
7. Check that the LCD shows `SYSTEM READY` and the Serial Monitor reports Wi-Fi connection.

If no port appears, try a known data-capable cable and another USB port, then install the correct USB-to-serial driver for the board (commonly CP210x or CH340).

## Blink behavior

The sketch waits 1.5 seconds after the most recent detected blink before interpreting the count.

| Detected blinks | LCD | Telegram |
|---:|---|---|
| 1 | `NORMAL BLINK` | No message |
| 2 | `I NEED WATER` | Water request |
| 3 or more | `EMERGENCY HELP` | Emergency alert |

The sensor is currently treated as a digital input, and the sketch counts transitions into `BLINK_STATE`. The actual behavior depends on the sensor module, its adjustment, and its output polarity. Calibrate and test it carefully.

## Security and reliability notes

- The example uses `client.setInsecure()` to simplify a prototype demonstration. This disables TLS certificate verification and is **not recommended for production**. Use proper certificate validation for a deployed system.
- Avoid committing Wi-Fi passwords, Telegram bot tokens, or chat IDs to a public repository. For a public GitHub repository, replace credentials with placeholders before committing.
- The example attempts Wi-Fi reconnection in the main loop, but it does not queue or retry missed Telegram alerts. A printed success message should not be treated as proof that a caregiver saw or acted on the alert.
- The blink-count mapping is a simple demonstration and is not clinically validated. False positives/negatives are possible.

## Repository structure

```text
SILENT-SOS-ESP32/
├── README.md
├── .gitignore
└── src/
    └── SILENT_SOS_ESP32.ino
```

## License

Choose a license before publishing this repository. If you do not want others to reuse or modify the code, do not add an open-source license; public visibility alone does not grant an open-source license.
