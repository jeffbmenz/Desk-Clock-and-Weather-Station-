
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <WebServer.h>

// Wi-Fi configuration
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Weather configuration
const char* CITY = "YOUR_CITY";
const float LATITUDE = 0.0;   // Enter your weather location latitude
const float LONGITUDE = 0.0;  // Enter your weather location longitude

// Hardware configuration
#define BUTTON_PIN 13
#define DHT_PIN 4
#define DHT_TYPE DHT11

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

// Hardware objects
DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);
WebServer server(80);

// Sensor readings
float temperature = NAN;
float humidity = NAN;

// Weather readings
float weatherTemp = 0;
float weatherHumidity = 0;
float windSpeed = 0;

int weatherCode = 0;
bool haveWeather = false;
bool weatherTried = false;

// Display and timing control
int screen = 0;

unsigned long lastDraw = 0;
unsigned long lastRead = 0;
unsigned long lastWeather = 0;
unsigned long lastPress = 0;

// Browser monitoring page
const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Room Monitor</title>
<style>
body {
  font-family: sans-serif;
  text-align: center;
  background: #111;
  color: #eee;
  margin-top: 40px;
}
.value {
  font-size: 3.5em;
  margin: 10px 0;
}
small {
  color: #888;
}
</style>
</head>
<body>

<h2>Room Monitor</h2>

<div class="value">
  <span id="t">--</span> °C
</div>

<div class="value">
  <span id="h">--</span> %
</div>

<small id="status">Connecting...</small>

<script>
async function updateData() {
  try {
    const response = await fetch('/data');
    const data = await response.json();

    document.getElementById('t').textContent =
      data.temp === null ? 'err' : data.temp.toFixed(1);

    document.getElementById('h').textContent =
      data.hum === null ? 'err' : data.hum.toFixed(0);

    document.getElementById('status').textContent =
      'Updated ' + new Date().toLocaleTimeString();

  } catch (error) {
    document.getElementById('status').textContent =
      'Connection lost';
  }
}

updateData();
setInterval(updateData, 2000);
</script>

</body>
</html>
)rawliteral";

// Generate Open-Meteo API URL
String getWeatherURL() {
  String url = "https://api.open-meteo.com/v1/forecast?latitude=";
  url += String(LATITUDE, 4);
  url += "&longitude=";
  url += String(LONGITUDE, 4);
  url += "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m";

  return url;
}

// Convert weather codes into descriptions
const char* weatherText(int code) {
  if (code == 0) return "Clear";
  if (code <= 3) return "Partly cloudy";
  if (code == 45 || code == 48) return "Fog";
  if (code <= 57) return "Drizzle";
  if (code <= 67) return "Rain";
  if (code <= 77) return "Snow";
  if (code <= 82) return "Showers";
  if (code == 85 || code == 86) return "Snow showers";
  return "Thunderstorm";
}

// Serve the browser monitoring page
void handleRoot() {
  server.send_P(200, "text/html", PAGE);
}

// Send sensor readings as JSON
void handleData() {
  char buffer[64];

  if (isnan(temperature) || isnan(humidity)) {
    snprintf(
      buffer,
      sizeof(buffer),
      "{\"temp\":null,\"hum\":null}"
    );
  } else {
    snprintf(
      buffer,
      sizeof(buffer),
      "{\"temp\":%.1f,\"hum\":%.0f}",
      temperature,
      humidity
    );
  }

  server.send(200, "application/json", buffer);
}

// Retrieve current weather information
void fetchWeather() {
  weatherTried = true;
  lastWeather = millis();

  WiFiClientSecure client;

  // Certificate verification is disabled for this prototype.
  client.setInsecure();

  HTTPClient http;
  http.begin(client, getWeatherURL());

  int responseCode = http.GET();

  if (responseCode == HTTP_CODE_OK) {
    JsonDocument doc;

    if (!deserializeJson(doc, http.getString())) {
      weatherTemp = doc["current"]["temperature_2m"] | 0.0;
      weatherHumidity = doc["current"]["relative_humidity_2m"] | 0.0;
      windSpeed = doc["current"]["wind_speed_10m"] | 0.0;
      weatherCode = doc["current"]["weather_code"] | 0;

      haveWeather = true;
    }
  } else {
    Serial.printf("Weather request failed: %d\n", responseCode);
  }

  http.end();
}

// Read DHT11 sensor
void readSensor() {
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();
}

// Draw clock screen
void drawClock() {
  display.print("Clock");

  struct tm now;

  display.setTextSize(2);
  display.setCursor(0, 18);

  if (getLocalTime(&now, 0)) {
    char buffer[30];

    strftime(buffer, sizeof(buffer), "%H:%M:%S", &now);
    display.print(buffer);

    strftime(buffer, sizeof(buffer), "%a %d %b %Y", &now);
    display.setTextSize(1);
    display.setCursor(0, 44);
    display.print(buffer);
  } else {
    display.print("--:--:--");
  }
}

// Draw room monitoring screen
void drawRoomMonitor() {
  display.print("Room");

  display.setTextSize(2);
  display.setCursor(0, 18);

  if (isnan(temperature) || isnan(humidity)) {
    display.print("No sensor");
  } else {
    display.printf("%.1f C\n%.0f %%", temperature, humidity);
  }
}

// Draw weather screen
void drawWeather() {
  display.print(CITY);
  display.setCursor(0, 14);

  if (!haveWeather) {
    display.print("Loading...");
  } else {
    display.setTextSize(2);
    display.printf("%.1f C", weatherTemp);

    display.setTextSize(1);
    display.setCursor(0, 36);
    display.print(weatherText(weatherCode));

    display.setCursor(0, 46);
    display.printf("Humidity %.0f%%", weatherHumidity);

    display.setCursor(0, 56);
    display.printf("Wind %.0f km/h", windSpeed);
  }
}

// Display navigation indicators
void drawPageIndicators() {
  for (int i = 0; i < 3; i++) {
    if (i == screen) {
      display.fillCircle(
        110 + i * 7, 60, 2, SSD1306_WHITE
      );
    } else {
      display.drawCircle(
        110 + i * 7, 60, 2, SSD1306_WHITE
      );
    }
  }
}

void setup() {
  Serial.begin(115200);

  // Initialise hardware
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  dht.begin();

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {
    Serial.println("OLED initialisation failed!");
  } else {
    display.setTextColor(SSD1306_WHITE);
  }

  // Connect to Wi-Fi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Configure UTC+8 time
  configTime(8 * 3600, 0, "pool.ntp.org");

  // Start browser monitoring server
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println("Room monitor server started.");
}

void loop() {
  // Handle browser requests
  server.handleClient();

  // Push-button screen navigation
  static bool wasUp = true;
  bool up = digitalRead(BUTTON_PIN);

  if (wasUp && !up && millis() - lastPress > 200) {
    lastPress = millis();
    screen = (screen + 1) % 3;
    lastDraw = 0;
  }

  wasUp = up;

  // Update weather every 10 minutes.
  // Retry every 30 seconds until the first success.
  unsigned long weatherInterval =
    haveWeather ? 600000UL : 30000UL;

  if (WiFi.status() == WL_CONNECTED &&
      (!weatherTried ||
       millis() - lastWeather >= weatherInterval)) {
    fetchWeather();
  }

  // Update room sensor every 2 seconds
  if (millis() - lastRead >= 2000) {
    lastRead = millis();
    readSensor();
  }

  // Refresh OLED every second
  if (millis() - lastDraw < 1000 && lastDraw != 0) {
    return;
  }

  lastDraw = millis();

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);

  if (screen == 0) {
    drawClock();
  } else if (screen == 1) {
    drawRoomMonitor();
  } else {
    drawWeather();
  }

  drawPageIndicators();

  display.display();
}
