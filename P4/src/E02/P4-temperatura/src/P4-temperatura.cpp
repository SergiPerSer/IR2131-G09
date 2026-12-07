#include "Particle.h"
#include "MQTT.h"
#include "DHT22Gen3_RK.h"
SYSTEM_THREAD(ENABLED);

const char* GROUP_ID = "G09-2627";
const char* BROKER_HOST = "54.147.153.176";  // El mismo broker que en la Practica 3
const int MQTT_PORT = 1883;
const char* TEMP_TOPIC = "IR2131/2627/G09/P4/temperature";
const unsigned long READ_MS = 2000;       // Lectura del sensor
const unsigned long PUBLISH_MS = 2000;    // Publicacion de cada lectura
const unsigned long RETRY_MS = 10000;     // Reintento de conexion con el broker
const unsigned long TEST_STEP_MS = 2000;  // Separacion entre valores de prueba
const unsigned long SAMPLE_MAX_MS = 10000;  // Espera maxima de una lectura
const int MAX_TEST = 8;

// Sensor DHT11 en el puerto D2. La libreria necesita ademas dos pines sin
// nada conectado, A4 y A5: el puerto A4 del Grove Shield debe quedar libre.
DHT22Gen3 dht(A4, A5);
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
bool sampling = false;  // Hay una lectura del sensor en curso

// Este programa solo publica: el callback no se utiliza, pero la libreria lo requiere.
void onMessage(char*, byte*, unsigned int) {}

MQTT client(BROKER_HOST, MQTT_PORT, onMessage);

// La libreria del sensor llama a esta funcion cuando termina una lectura.
void onSample(DHTSample sample) {
    sampling = false;
    sensorOk = sample.isSuccess() ? 1 : 0;  // Una lectura no valida no se publica
    if (sensorOk) {
        temperature = sample.getTempC();
    }
}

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
        bool invalid = item.length() == 0 || *end != '\0' || count >= MAX_TEST;
        if (invalid || value < -40 || value > 85) {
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

// Publica una observacion con el formato comun de la practica.
void publishTemperature(float celsius, const char* source) {
    sequence++;
    char buffer[128] = {};
    JSONBufferWriter json(buffer, sizeof(buffer) - 1);
    json.beginObject();
    json.name("group").value(GROUP_ID);
    json.name("seq").value(sequence);
    json.name("ts").value((unsigned long)Time.now());  // Hora UTC, en segundos
    json.name("source").value(source);
    json.name("temperature").value(celsius, 1);
    json.endObject();
    client.publish(TEMP_TOPIC, buffer);
}

void setup() {
    clientId = System.deviceID();
    dht.setup();
    Particle.variable("temperature", temperature);
    Particle.variable("sensorOk", sensorOk);
    Particle.variable("brokerConnected", brokerConnected);
    Particle.function("test", startTest);
    lastRead = millis();                // Primera lectura a los 2 s
    lastConnect = millis() - RETRY_MS;  // Primer intento de conexion inmediato
}

void loop() {
    dht.loop();  // La libreria del sensor trabaja en cada pasada
    if (sampling && millis() - lastRead >= SAMPLE_MAX_MS) {
        sampling = false;  // La lectura no ha terminado: se pide otra
        sensorOk = 0;
    }
    // El sensor se lee siempre, haya o no conexion con el broker.
    if (!sampling && millis() - lastRead >= READ_MS) {
        lastRead = millis();
        sampling = true;
        dht.getSample(D2, onSample, &DHT22Gen3::sensorTypeDHT11);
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
    if (!Time.isValid()) {
        return;  // ts necesita la hora, que llega al conectar con Particle Cloud
    }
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