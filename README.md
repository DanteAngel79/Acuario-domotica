# Acuario Domótica (ESP8266)

Sistema de **automatización para acuario** sobre **ESP8266 (NodeMCU)**. Controla y programa los servicios del acuario, con pantalla, reloj e integración por voz:

- 💡 **Luz** del acuario (relé, con horario automático)
- 🍤 **Alimentador automático** (servo) con secuencia de dosificación
- 💨 **Bomba de aire** (relé, programable)
- 🕐 **Reloj NTP** mostrado en **LCD 16x2 (I2C)** con dígitos grandes
- 🌡️ **Clima** (temperatura/humedad/descripción) obtenido por HTTP
- 🔔 **Buzzer** de avisos
- 🗣️ **Alexa** vía MQTT + TLS (`TecnomaticoSkill`)
- 📡 **OTA** para actualización por WiFi

## 🔌 Hardware

- ESP8266 (NodeMCU 1.0 / ESP-12E)
- Módulo de relés (luz, comida, aire, led)
- Servomotor (alimentador) — pin D3/GPIO0
- LCD 16x2 I2C (dirección `0x27`)
- Buzzer
- IP estática recomendada (por defecto `AQUI_TU_IP_LOCAL`)

## 📚 Librerías necesarias

- `ESP8266` board package
- `NTPClient`
- `Servo`
- `ESPAsyncWebServer` + `ESPAsyncTCP`
- `PubSubClient` (MQTT)
- `LiquidCrystal_I2C` y `LCDBigNumbers`
- `ArduinoOTA`, `ESP8266mDNS`, `ESP8266HTTPClient` (incluidas en el core)

## ⚙️ Configuración

Edita las definiciones al inicio de [`Acuario_Fauxmo_ESP1.1.ino`](Acuario_Fauxmo_ESP1.1.ino) y reemplaza los marcadores:

```cpp
#define STA_SSID  "AQUI_TU_RED"
#define STA_PASS  "AQUI_TU_PASSWORD_WIFI"
#define OTA_PASSWORD "AQUI_TU_PASSWORD_OTA"
#define MQTT_HOST "AQUI_TU_HOST_MQTT"
#define MQTT_USER "AQUI_TU_USUARIO_MQTT"
#define MQTT_PASS "AQUI_TU_PASSWORD_MQTT"
```

Ajusta los pines de relé/servo y la IP estática según tu montaje.

## 🚀 Carga del firmware

1. Abre `Acuario_Fauxmo_ESP1.1.ino` en Arduino IDE (con todos los `.ino` de la carpeta).
2. Placa **NodeMCU 1.0 (ESP-12E)**, selecciona el puerto.
3. Compila y sube por USB; luego puedes actualizar por **OTA**.

## 📁 Estructura

| Archivo | Función |
|---|---|
| `Acuario_Fauxmo_ESP1.1.ino` | Setup/loop y orquestación |
| `AlexaSetup.ino` | Integración Alexa (MQTT) |
| `NTP_RELOJ.ino` | Sincronización de hora |
| `lcd.ino` | Pantalla LCD |
| `clima.ino` | Consulta de clima |
| `luz.ino` / `porton.ino` / `buzzer.ino` | Actuadores |
| `Server_Web.ino` / `Rutas_ONRequest.ino` / `Handles.ino` | Servidor web |
| `Update_OTA.ino` | Actualización OTA |
