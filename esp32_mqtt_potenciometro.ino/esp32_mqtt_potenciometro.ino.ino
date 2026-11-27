
#include <WiFi.h>
#include <PubSubClient.h>
#include <math.h>

const char* WIFI_SSID = "NOME_DA_REDE_WIFI";
const char* WIFI_PASSWORD = "SENHA_DA_REDE_WIFI";

const char* MQTT_TOPIC = "unifor/t169/equipeXX-XXXX/pot";
const char* MQTT_CLIENT_ID = "ESP32-T169-EQUIPE-01";

const char* MQTT_SERVER = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;

constexpr uint8_t POT_PIN = 34;
constexpr unsigned long PUBLISH_INTERVAL_MS = 10000;

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

unsigned long lastPublish = 0;

void connectWiFi() {
    if (WiFi.status() == WL_CONNECTED) {
        return;
    }

    Serial.print("Conectando ao Wi-Fi");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.print("Wi-Fi conectado. IP: ");
    Serial.println(WiFi.localIP());
}

void connectMQTT() {
    while (!mqttClient.connected()) {
        Serial.print("Conectando ao broker MQTT... ");

        if (mqttClient.connect(MQTT_CLIENT_ID)) {
            Serial.println("Conectado!");
        } else {
            Serial.print("Falha. Estado MQTT: ");
            Serial.println(mqttClient.state());

            delay(2000);
        }
    }
}

void setup() {
    Serial.begin(115200);
    delay(500);

    analogReadResolution(12);
    analogSetPinAttenuation(POT_PIN, ADC_11db);

    mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
    mqttClient.setBufferSize(128);

    connectWiFi();
    connectMQTT();

    lastPublish = millis() - PUBLISH_INTERVAL_MS;
}

void loop() {
    if (WiFi.status() != WL_CONNECTED) {
        connectWiFi();
    }

    if (!mqttClient.connected()) {
        connectMQTT();
    }

    mqttClient.loop();

    const unsigned long now = millis();

    if (now - lastPublish >= PUBLISH_INTERVAL_MS) {
        lastPublish = now;

        const int adcValue = analogRead(POT_PIN);

        int percentage = (int)round(
            (adcValue * 100.0) / 4095.0
        );

        percentage = constrain(percentage, 0, 100);

        char payload[5];

        snprintf(
            payload,
            sizeof(payload),
            "%d",
            percentage
        );

        const bool published = mqttClient.publish(
            MQTT_TOPIC,
            payload,
            false
        );

        Serial.print("ADC: ");
        Serial.print(adcValue);

        Serial.print(" | Percentual: ");
        Serial.print(percentage);

        Serial.print("% | MQTT: ");

        Serial.println(
            published ? "Publicado" : "Falha ao publicar"
        );
    }

    delay(10);
}
