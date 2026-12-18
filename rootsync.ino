#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// WiFi Configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Sensor Configuration
#define SOIL_PIN 34
#define DHT_PIN 4
#define DHT_TYPE DHT11
#define BUZZER_PIN 18

DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

int soilMoisture;
float temperature;
float humidity;

int dryValue = 3000;
int wetValue = 1300;

void readSensors() {
  int rawValue = analogRead(SOIL_PIN);

  soilMoisture = map(rawValue, dryValue, wetValue, 0, 100);
  soilMoisture = constrain(soilMoisture, 0, 100);

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
}

void handleRoot() {
  readSensors();

  String status;

  if (soilMoisture < 30) {
    status = "Soil is Dry";
  }
  else if (soilMoisture < 60) {
    status = "Soil Moisture is Moderate";
  }
  else {
    status = "Soil Moisture is Good";
  }

  String webpage = "<html><head>";
  webpage += "<meta http-equiv='refresh' content='5'>";
  webpage += "<title>RootSync</title></head><body>";

  webpage += "<h1>RootSync Smart Plant Monitoring</h1>";

  webpage += "<h2>Soil Moisture: ";
  webpage += String(soilMoisture);
  webpage += "%</h2>";

  webpage += "<h2>Temperature: ";
  webpage += isnan(temperature) ? "Sensor Error" : String(temperature);
  webpage += " C</h2>";

  webpage += "<h2>Humidity: ";
  webpage += isnan(humidity) ? "Sensor Error" : String(humidity);
  webpage += " %</h2>";

  webpage += "<h2>Plant Status: ";
  webpage += status;
  webpage += "</h2>";

  webpage += "</body></html>";

  server.send(200, "text/html", webpage);
}

void setup() {
  Serial.begin(115200);

  pinMode(SOIL_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  readSensors();

  if (soilMoisture < 30) {
    digitalWrite(BUZZER_PIN, HIGH);
  }
  else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  Serial.print("Soil Moisture: ");
  Serial.print(soilMoisture);
  Serial.println("%");

  delay(2000);
}
