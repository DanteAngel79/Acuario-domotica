#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <Servo.h>
#include <ESPAsyncWebServer.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoOTA.h>
#include <ESP8266mDNS.h>
#include <ESP8266HTTPClient.h>
// #include <TelnetStream.h>
#define USE_SERIAL_1602_LCD
#define LCD_I2C_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS 2
#include "LCDBigNumbers.hpp"
LiquidCrystal_I2C myLCD(LCD_I2C_ADDRESS, LCD_COLUMNS, LCD_ROWS);
LCDBigNumbers ThreeLineNumbersLCD(&myLCD, BIG_NUMBERS_FONT_2_COLUMN_2_ROWS_VARIANT_1);

#define STA_SSID "AQUI_TU_RED"
#define STA_PASS "AQUI_TU_PASSWORD_WIFI"
#define servoPin 0
#define ReleComida 13
#define ReleAire 14
#define ReleLed 12
#define ReleLuz 2
#define BUZZER 16
#define OTA_HOSTNAME "NEW_ACUARIO_2025"
#define OTA_PASSWORD "AQUI_TU_PASSWORD_OTA"

#define EP_LUZ_ACUARIO "luz_acuario"
#define EP_COMIDA_ACUARIO "comida_acuario"
#define EP_AIRE_ACUARIO "aire_acuario"

#define MQTT_HOST "AQUI_TU_HOST_MQTT"
#define MQTT_PORT 8883
#define MQTT_USER "AQUI_TU_USUARIO_MQTT"
#define MQTT_PASS "AQUI_TU_PASSWORD_MQTT"
#define MQTT_RETRY_INTERVAL 5000

Servo myservoV;
int contadooR = 0;
int contadorDecimas = 0;
bool mostrarOTA = false;
unsigned long tiempoUltimoCambioBuzzer = 0;
bool estadoBuzzer = false;
bool buzzerActivo = false;
bool estadoDelLED = false;
bool estadoDelLED1 = false;
bool estadoDelLED2 = false;
bool estado = false;
int ComidaCuenta = 0;
int AireCuenta = 0;
int LuzCuenta = 0;
WiFiUDP udp;
String hora;
String horaVirtual;
String hourS;
String ultimaHoraProcesada = "";
int h = 0;
int m = 0;
int s = 0;
String climaDescripcion = "Cargando...";
float climaTemp = 0.0;
int climaHumedad = 0;
IPAddress local_IP(192, 168, 0, 5);
IPAddress gateway(192, 168, 0, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(1, 0, 0, 1);
unsigned long previousMillis = 0;
const long interval = 100;
unsigned long lastAlexaCheck = 0;
unsigned long alexaCheckInterval = 30000;
bool ActivaLuz = false;
bool EstadoDeseadoLuz = false;
bool ActivaComida = false;
bool ActivaAire = false;
bool EstadoDeseadoAire = false;
bool EstadoDeseadoComida = false;
unsigned long LuzStartTime = 0;
unsigned long AireStartTime = 0;
unsigned long ComidaAlexaStartTime = 0;
bool ComidaAlexaPendiente = false;
bool LedEncendido = false;
bool AireEncendido = false;
bool ReleLuzEncendido = false;
int EstadoAlimentacion = 0;
unsigned long TiempoAlimentacion = 0;
int posicionServoActual = 0;
bool primeraAlimentacion = true;
bool ActualizandoNTP = false;
unsigned long TiempoInicioNTP = 0;
NTPClient *ntpClient = nullptr;
bool horarioDetectado = false;
unsigned long ultimaDeteccionHorario = 0;
bool wifiEstabaPreviamenteConectado = false;


AsyncWebServer webServer(80);

void reinicializarServiciosCriticos() {
  ArduinoOTA.end();
  delay(100);
  setupOTA();
  setupAlexa();
  horarioDetectado = false;
  ActualizandoNTP = false;
  if (ntpClient != nullptr) {
    delete ntpClient;
    ntpClient = nullptr;
  }
  Configura_Ntp();
  delay(2000);
  obtenerClima();
}


void setup() {
  Serial.begin(115200);
  pinMode(ReleLuz, OUTPUT);
  pinMode(ReleComida, OUTPUT);
  pinMode(ReleLed, OUTPUT);
  pinMode(ReleAire, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(ReleLuz, HIGH);
  digitalWrite(ReleComida, LOW);
  digitalWrite(ReleAire, HIGH);
  digitalWrite(ReleLed, LOW);
  digitalWrite(BUZZER, LOW);
  delay(1);
  setupLCD();

  randomSeed(analogRead(0));
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.persistent(true);
  WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS);
  WiFi.begin(STA_SSID, STA_PASS);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    // TelnetStream.begin();
    Prepara_Rutas();
    setupOTA();
    setupAlexa();
    wifiEstabaPreviamenteConectado = true;
  } else {
    wifiEstabaPreviamenteConectado = false;
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  Configura_Ntp();

  if (WiFi.status() == WL_CONNECTED) {
    delay(2000);
    obtenerClima();
  }

  myservoV.attach(servoPin);
  myservoV.write(0);
  posicionServoActual = 0;
}

void loop() {
  unsigned long currentMillis = millis();
  bool wifiConectadoAhora = (WiFi.status() == WL_CONNECTED);

  if (wifiConectadoAhora && !wifiEstabaPreviamenteConectado) {
    reinicializarServiciosCriticos();
    wifiEstabaPreviamenteConectado = true;
  } else if (!wifiConectadoAhora && wifiEstabaPreviamenteConectado) {
    wifiEstabaPreviamenteConectado = false;
  }

  if (WiFi.status() == WL_CONNECTED) {
    ArduinoOTA.handle();
    loopMQTTAlexa(currentMillis);
    handleLuz();
    handleComida();
    handleAire();
    if (millis() - lastAlexaCheck > alexaCheckInterval) {
      lastAlexaCheck = millis();
    }
  }

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    onoff();
    if (EstadoAlimentacion > 0) {
      procesarSecuenciaAlimentacion();
    }
    handleNTP();
    RelojDigital();
    hora = horaVirtual;
  }

  handleBuzzer();
  handleClima();
  handleLCDScreen();
}