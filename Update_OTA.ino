void setupOTA() {
  // Iniciar mDNS para ESP32
  MDNS.begin(OTA_HOSTNAME);

  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.setPort(3232);  // Puerto por defecto para ESP32

  ArduinoOTA.onStart([]() {
    mostrarOTA = true; //Evitar que se sobrescriba la vista
    mostrarVistaOTA();
  });

  ArduinoOTA.onEnd([]() {
    mostrarOTA = false;
    mostrarVistaOTA();
  });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
  });

  ArduinoOTA.onError([](ota_error_t error) {
  });

  ArduinoOTA.begin();
}