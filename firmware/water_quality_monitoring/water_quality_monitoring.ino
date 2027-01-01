
#include <WiFi.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <math.h>

// =====================================================
//                 WIFI CONFIGURATION
// =====================================================

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// =====================================================
//              THINGSPEAK CONFIGURATION
// =====================================================

const char* server = "http://api.thingspeak.com/update";
String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

// =====================================================
//                 SENSOR PIN CONFIGURATION
// =====================================================

#define TURBIDITY_PIN 34
#define TDS_PIN       35
#define PH_PIN        32
#define ONE_WIRE_BUS  4

// =====================================================
//               DS18B20 CONFIGURATION
// =====================================================

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature temperatureSensor(&oneWire);

// =====================================================
//                SENSOR CALIBRATION
// =====================================================

// pH calibration: replace with values obtained using
// pH 7 and pH 4 buffer solutions.
float PH7_VOLTAGE = 2.50;
float PH4_VOLTAGE = 3.04;

// Turbidity calibration coefficients are module-specific.
// These are common example coefficients for a particular
// analog turbidity module and must be verified.
const float TURBIDITY_A = -1120.4;
const float TURBIDITY_B = 5742.3;
const float TURBIDITY_C = -4352.9;

// TDS temperature compensation reference
const float TDS_REFERENCE_TEMP = 25.0;

// =====================================================
//                  GLOBAL VARIABLES
// =====================================================

float temperature = 0.0;

float turbidityVoltage = 0.0;
float tdsVoltage = 0.0;
float phVoltage = 0.0;

float turbidityNTU = 0.0;
float tdsValue = 0.0;
float pHValue = 0.0;

bool temperatureValid = false;

// =====================================================
//                   TIMING VARIABLES
// =====================================================

unsigned long previousMillis = 0;

const unsigned long updateInterval = 20000;

// =====================================================
//                  ANALOG READ FUNCTION
// =====================================================

float readVoltage(int pin)
{
  const int samples = 30;

  unsigned long totalMilliVolts = 0;

  for (int i = 0; i < samples; i++)
  {
    totalMilliVolts += analogReadMilliVolts(pin);
    delay(5);
  }

  return (totalMilliVolts / (float)samples) / 1000.0;
}

// =====================================================
//                 READ TEMPERATURE
// =====================================================

void readTemperature()
{
  temperatureSensor.requestTemperatures();

  float temp = temperatureSensor.getTempCByIndex(0);

  if (temp == DEVICE_DISCONNECTED_C ||
      temp < -55.0 || temp > 125.0)
  {
    temperatureValid = false;

    Serial.println("DS18B20 Sensor Error");
  }
  else
  {
    temperature = temp;
    temperatureValid = true;
  }
}

// =====================================================
//                   CALCULATE pH
// =====================================================

float calculatePH(float voltage)
{
  float slope = (PH4_VOLTAGE - PH7_VOLTAGE) / (4.0 - 7.0);

  if (fabs(slope) < 0.001)
  {
    return NAN;
  }

  float ph = 7.0 + (voltage - PH7_VOLTAGE) / slope;

  if (ph < 0.0 || ph > 14.0)
  {
    return NAN;
  }

  return ph;
}

// =====================================================
//                CALCULATE TURBIDITY
// =====================================================

float calculateTurbidity(float voltage)
{
  float ntu = TURBIDITY_A * voltage * voltage
            + TURBIDITY_B * voltage
            + TURBIDITY_C;

  if (ntu < 0.0)
  {
    ntu = 0.0;
  }

  return ntu;
}

// =====================================================
//                    CALCULATE TDS
// =====================================================

float calculateTDS(float voltage, float temp)
{
  float compensationCoefficient =
      1.0 + 0.02 * (temp - TDS_REFERENCE_TEMP);

  if (compensationCoefficient <= 0.0)
  {
    return NAN;
  }

  float compensatedVoltage =
      voltage / compensationCoefficient;

  float tds = (133.42 * pow(compensatedVoltage, 3)
             - 255.86 * pow(compensatedVoltage, 2)
             + 857.39 * compensatedVoltage) * 0.5;

  if (tds < 0.0)
  {
    tds = 0.0;
  }

  return tds;
}

// =====================================================
//                    READ ALL SENSORS
// =====================================================

void readSensors()
{
  readTemperature();

  turbidityVoltage = readVoltage(TURBIDITY_PIN);

  tdsVoltage = readVoltage(TDS_PIN);

  phVoltage = readVoltage(PH_PIN);

  pHValue = calculatePH(phVoltage);

  turbidityNTU = calculateTurbidity(turbidityVoltage);

  if (temperatureValid)
  {
    tdsValue = calculateTDS(tdsVoltage, temperature);
  }
  else
  {
    tdsValue = NAN;
  }
}

// =====================================================
//                  DISPLAY SENSOR DATA
// =====================================================

void displayReadings()
{
  Serial.println();
  Serial.println("================================");
  Serial.println("      WATER QUALITY DATA");
  Serial.println("================================");

  if (temperatureValid)
  {
    Serial.print("Temperature : ");
    Serial.print(temperature);
    Serial.println(" °C");
  }
  else
  {
    Serial.println("Temperature : Sensor Error");
  }

  Serial.print("pH Voltage  : ");
  Serial.print(phVoltage, 3);
  Serial.println(" V");

  Serial.print("pH Value    : ");

  if (isnan(pHValue))
    Serial.println("Calibration Error");
  else
    Serial.println(pHValue, 2);

  Serial.print("TDS Voltage : ");
  Serial.print(tdsVoltage, 3);
  Serial.println(" V");

  Serial.print("TDS Value   : ");

  if (isnan(tdsValue))
    Serial.println("Unavailable");
  else
  {
    Serial.print(tdsValue, 2);
    Serial.println(" ppm");
  }

  Serial.print("Turbidity V : ");
  Serial.print(turbidityVoltage, 3);
  Serial.println(" V");

  Serial.print("Turbidity   : ");
  Serial.print(turbidityNTU, 2);
  Serial.println(" NTU (estimated)");

  Serial.println("================================");
}

// =====================================================
//                   CONNECT TO WIFI
// =====================================================

void connectWiFi()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    return;
  }

  Serial.print("Connecting to WiFi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 15000)
  {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println();
    Serial.println("WiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  }
  else
  {
    Serial.println();
    Serial.println("WiFi Connection Failed");
  }
}

// =====================================================
//                 SEND DATA TO THINGSPEAK
// =====================================================

void sendToThingSpeak()
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("WiFi Disconnected. Reconnecting...");
    connectWiFi();
  }

  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("Upload skipped.");
    return;
  }

  HTTPClient http;

  String url = String(server);

  url += "?api_key=" + apiKey;

  if (temperatureValid)
  {
    url += "&field1=" + String(temperature, 2);
  }

  if (!isnan(pHValue))
  {
    url += "&field2=" + String(pHValue, 2);
  }

  if (!isnan(tdsValue))
  {
    url += "&field3=" + String(tdsValue, 2);
  }

  url += "&field4=" + String(turbidityNTU, 2);

  http.begin(url);

  http.setTimeout(10000);

  int responseCode = http.GET();

  if (responseCode > 0)
  {
    String response = http.getString();

    Serial.print("ThingSpeak HTTP Response: ");
    Serial.println(responseCode);

    Serial.print("Entry ID: ");
    Serial.println(response);

    if (response.toInt() > 0)
    {
      Serial.println("Data Uploaded Successfully!");
    }
    else
    {
      Serial.println("ThingSpeak did not accept the update.");
    }
  }
  else
  {
    Serial.print("HTTP Error: ");
    Serial.println(responseCode);
  }

  http.end();
}

// =====================================================
//                        SETUP
// =====================================================

void setup()
{
  Serial.begin(115200);

  analogReadResolution(12);

  analogSetPinAttenuation(TURBIDITY_PIN, ADC_11db);
  analogSetPinAttenuation(TDS_PIN, ADC_11db);
  analogSetPinAttenuation(PH_PIN, ADC_11db);

  temperatureSensor.begin();

  Serial.println();
  Serial.println("Water Quality Monitoring System");
  Serial.println("ESP32 Initialization");

  connectWiFi();

  Serial.println("System Initialized Successfully");
}

// =====================================================
//                         LOOP
// =====================================================

void loop()
{
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= updateInterval)
  {
    previousMillis = currentMillis;

    readSensors();

    displayReadings();

    sendToThingSpeak();
  }
}
