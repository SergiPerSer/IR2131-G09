#include "Particle.h"
#include "MQTT.h"
#include "Adafruit_DHT_Particle.h"
SYSTEM_THREAD(ENABLED);

const char* GROUP_ID = "G09-2627";
const char* BROKER_HOST = "50.17.46.176";  // IPv4 publica de la instancia de P2
const int MQTT_PORT = 1883;
const char* TEMP_TOPIC = "IR2131/2627/G09/P3/temperature";
const unsigned long READ_MS = 2000;       // Lectura del sensor, como en P1
const unsigned long PUBLISH_MS = 10000;   // Publicacion de lecturas reales
const unsigned long RETRY_MS = 10000;     // Reintento de conexion con el broker
const unsigned long TEST_STEP_MS = 3000;  // Separacion entre valores de prueba
const int MAX_TEST = 8;

DHT dht(D2, DHT11);
String clientId;
unsigned long sequence = 0;
unsigned long lastConnect = 0;
unsigned long lastRead = 0;
unsigned long lastPublish = 0;
unsigned long lastTest = 0;
float testValues[MAX_TEST];
int testCount = 0;
int testIndex = 0;
double temperature = 0;
int sensorOk = 0;
int brokerConnected = 0;

// Este programa solo publica: el callback no se utiliza, pero la libreria lo requiere.
void onMessage(char*, byte*, unsigned int) {}

MQTT client(BROKER_HOST, MQTT_PORT, onMessage);

// Funcion remota "test": recibe "29,30,31,29" y publica esos valores
// como simulados. Devuelve cuantos acepta, o -1 si hay un error.
int startTest(String values) {
    float parsed[MAX_TEST];
    int count = 0;
    unsigned int start = 0;
    while (true) {
        int comma = values.indexOf(',', start);
        String item = comma < 0 ? values.substring(start) : values.substring(start, comma);
        item.trim();
        char* end = nullptr;
        float value = strtof(item.c_str(), &end);
        if (item.length() == 0 || *end != '\0' || count >= MAX_TEST || value < -40 || value > 85) {
            return -1;
        }
        parsed[count++] = value;
        if (comma < 0) break;
        start = comma + 1;
    }
    memcpy(testValues, parsed, sizeof(float) * count);
    testCount = count;
    testIndex = 0;
    return count;
}

// Publica una observacion con el formato comun de E05-E09.
void publishTemperature(float celsius, const char* source) {
    sequence++;
    char buffer[128] = {};
    JSONBufferWriter json(buffer, sizeof(buffer) - 1);
    json.beginObject();
    json.name("group").value(GROUP_ID);
    json.name("seq").value(sequence);
    json.name("source").value(source);
    json.name("temperature").value(celsius, 1);
    json.endObject();
    client.publish(TEMP_TOPIC, buffer);
}

void setup() {
    clientId = System.deviceID();
    dht.begin();
    Particle.variable("temperature", temperature);
    Particle.variable("sensorOk", sensorOk);
    Particle.variable("brokerConnected", brokerConnected);
    Particle.function("test", startTest);
    lastRead = millis();             // Primera lectura a los 2 s, como en P1
    lastConnect = millis() - RETRY_MS;  // Primer intento de conexion inmediato
}

void loop() {
    // El sensor se lee siempre, haya o no conexion con el broker.
    if (millis() - lastRead >= READ_MS) {
        lastRead = millis();
        float reading = dht.getTempCelcius();
        sensorOk = isnan(reading) ? 0 : 1;  // Una lectura no valida no se publica
        if (sensorOk) {
            temperature = reading;
        }
    }
    if (!WiFi.ready() || !client.isConnected()) {
        brokerConnected = 0;
        if (WiFi.ready() && millis() - lastConnect >= RETRY_MS) {
            lastConnect = millis();
            client.connect(clientId.c_str());
        }
        return;
    }
    brokerConnected = 1;
    client.loop();
    if (testIndex < testCount) {  // Secuencia de prueba en curso
        if (millis() - lastTest >= TEST_STEP_MS) {
            lastTest = millis();
            publishTemperature(testValues[testIndex++], "simulated");
        }
        return;  // Sin lecturas reales intercaladas
    }
    // Publica la ultima lectura valida cada PUBLISH_MS.
    if (sensorOk && millis() - lastPublish >= PUBLISH_MS) {
        lastPublish = millis();
        publishTemperature(temperature, "sensor");
    }
}
