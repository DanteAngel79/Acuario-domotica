// Integracion Alexa via MQTT + TecnomaticoSkill.
// Lambda publica comandos en alexa/cmd/<endpointId> y el ESP retiene estado en alexa/state/<endpointId>.

#include <strings.h>

static WiFiClientSecure espClientSecure;
PubSubClient mqttClient(espClientSecure);

static unsigned long lastMQTTAttempt = 0;
static bool prevLuzAlexa = false;
static bool prevAireAlexa = false;
static bool estadosAlexaInicializados = false;

static void publicarUnEstadoAlexa(const char *endpointId, bool on) {
  if (!mqttClient.connected()) return;

  char topic[48];
  snprintf(topic, sizeof(topic), "alexa/state/%s", endpointId);

  char payload[100];
  snprintf(payload, sizeof(payload),
           "{\"deviceId\":\"%s\",\"power\":\"%s\",\"source\":\"esp\"}",
           endpointId, on ? "ON" : "OFF");

  mqttClient.publish(topic, payload, true);
}

void publicarEstadosAlexa() {
  if (!mqttClient.connected()) return;

  publicarUnEstadoAlexa(EP_LUZ_ACUARIO, estadoDelLED);
  publicarUnEstadoAlexa(EP_COMIDA_ACUARIO, false);
  publicarUnEstadoAlexa(EP_AIRE_ACUARIO, estadoDelLED1);

  prevLuzAlexa = estadoDelLED;
  prevAireAlexa = estadoDelLED1;
  estadosAlexaInicializados = true;
}

static void aplicarComandoAlexa(const char *endpointId, bool state) {
  if (strcmp(endpointId, EP_LUZ_ACUARIO) == 0) {
    ActivaLuz = true;
    EstadoDeseadoLuz = state;
  } else if (strcmp(endpointId, EP_COMIDA_ACUARIO) == 0) {
    if (state) {
      ActivaComida = true;
      EstadoDeseadoComida = true;
    }
    publicarUnEstadoAlexa(EP_COMIDA_ACUARIO, false);
  } else if (strcmp(endpointId, EP_AIRE_ACUARIO) == 0) {
    ActivaAire = true;
    EstadoDeseadoAire = state;
  } else {
    Serial.print(F("[MQTT] endpoint desconocido: "));
    Serial.println(endpointId);
  }
}

static void mqttCallback(char *topic, byte *payload, unsigned int length) {
  const char *endpointId = strrchr(topic, '/');
  endpointId = endpointId ? endpointId + 1 : topic;

  char cmd[16];
  unsigned int count = length < sizeof(cmd) - 1 ? length : sizeof(cmd) - 1;
  for (unsigned int i = 0; i < count; i++) cmd[i] = (char)payload[i];
  cmd[count] = '\0';

  Serial.print(F("[MQTT] cmd "));
  Serial.print(endpointId);
  Serial.print(F(" -> "));
  Serial.println(cmd);

  if (strcasecmp(cmd, "STATE") == 0) {
    publicarEstadosAlexa();
    return;
  }

  if (strcasecmp(cmd, "ON") == 0) {
    aplicarComandoAlexa(endpointId, true);
  } else if (strcasecmp(cmd, "OFF") == 0) {
    aplicarComandoAlexa(endpointId, false);
  } else {
    Serial.println(F("[MQTT] payload no reconocido"));
  }
}

void setupAlexa() {
  espClientSecure.setInsecure();
  espClientSecure.setBufferSizes(1024, 512);

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(256);

  lastMQTTAttempt = 0;
  estadosAlexaInicializados = false;
}

static void conectarMQTT(unsigned long now) {
  if (now - lastMQTTAttempt < MQTT_RETRY_INTERVAL) return;
  lastMQTTAttempt = now;

  char clientId[24];
  snprintf(clientId, sizeof(clientId), "Acuario-%X", ESP.getChipId());

  if (mqttClient.connect(clientId, MQTT_USER, MQTT_PASS)) {
    Serial.println(F("[MQTT] Conectado al broker"));

    mqttClient.subscribe("alexa/cmd/" EP_LUZ_ACUARIO);
    mqttClient.subscribe("alexa/cmd/" EP_COMIDA_ACUARIO);
    mqttClient.subscribe("alexa/cmd/" EP_AIRE_ACUARIO);

    publicarEstadosAlexa();
  } else {
    Serial.print(F("[MQTT] Fallo conexion, estado="));
    Serial.println(mqttClient.state());
  }
}

void loopMQTTAlexa(unsigned long now) {
  if (!mqttClient.connected()) {
    conectarMQTT(now);
    return;
  }

  mqttClient.loop();

  if (!estadosAlexaInicializados || estadoDelLED != prevLuzAlexa || estadoDelLED1 != prevAireAlexa) {
    publicarEstadosAlexa();
  }
}
