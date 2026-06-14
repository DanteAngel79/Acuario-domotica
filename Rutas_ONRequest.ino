void procesarSecuenciaAlimentacion() {
  if (EstadoAlimentacion <= 0) return;
  unsigned long tiempoActual = millis();
  unsigned long tiempoTranscurrido = tiempoActual - TiempoAlimentacion;
  switch (EstadoAlimentacion) {
    case 1:
      if (tiempoTranscurrido >= 6000) {
        digitalWrite(ReleComida, HIGH);
        // TelnetStream.println("activa comida");
        EstadoAlimentacion = 2;
        TiempoAlimentacion = tiempoActual;
      }
      break;
    case 2:
      if (tiempoTranscurrido >= 200) {
        digitalWrite(ReleComida, LOW);
        // TelnetStream.println("desactiva comida");
        EstadoAlimentacion = 3;
        TiempoAlimentacion = tiempoActual;
      }
      break;
    case 3:
      if (tiempoTranscurrido >= 3000) {
        myservoV.write(0);
        posicionServoActual = 0;
        EstadoAlimentacion = 0;
      }
      break;
  }
}

void ejecutarAlimentar() {
  if (EstadoAlimentacion > 0) {
    return;
  }
  if (posicionServoActual != 0) {
    myservoV.write(0);
    posicionServoActual = 0;
  }
  EstadoAlimentacion = 1;
  TiempoAlimentacion = millis();
  myservoV.write(180);
  posicionServoActual = 180;
  ComidaCuenta++;
  publicarEstadosAlexa();
}

void ejecutarApagaAire() {
  estadoDelLED1 = false;
  digitalWrite(ReleAire, HIGH);
  // TelnetStream.println("desactiva aire");
  estado = true;
  publicarEstadosAlexa();
}

void ejecutarEnciendeAire() {
  estadoDelLED1 = true;
  digitalWrite(ReleAire, LOW);
  // TelnetStream.println("activa aire");
  estado = false;
  AireCuenta++;
  publicarEstadosAlexa();
}

// Función que manejará la ruta raíz "/"
void mostrarInterfazHTML(AsyncWebServerRequest *request) {
  enviarInterfaz(request);
}

void rutaEncenderLed(AsyncWebServerRequest *request) {
  ejecutarEncenderLed();
  request->send(200, "text/plain", "OK");
}

void rutaApagarLed(AsyncWebServerRequest *request) {
  ejecutarApagarLed();
  request->send(200, "text/plain", "OK");
}

void rutaAlimentar(AsyncWebServerRequest *request) {
  ejecutarAlimentar();
  request->send(200, "text/plain", "OK");
}

void rutaApagaAire(AsyncWebServerRequest *request) {
  ejecutarApagaAire();
  request->send(200, "text/plain", "OK");
}

void rutaEnciendeAire(AsyncWebServerRequest *request) {
  ejecutarEnciendeAire();
  request->send(200, "text/plain", "OK");
}

void rutaActuaHora(AsyncWebServerRequest *request) {
  forzarSincronizacionManual();
  request->send(200, "text/plain", "OK");
}

void rutaReset(AsyncWebServerRequest *request) {
  request->send(200, "text/plain", "Sistema reiniciándose...");
  delay(1000);
  ESP.restart();
}

void rutaEstadoLuz(AsyncWebServerRequest *request) {
  String json = "{\"luz\":";
  json += estadoDelLED ? "true" : "false";
  json += ",\"estado\":\"";
  json += estadoDelLED ? "encendida" : "apagada";
  json += "\"}";
  request->send(200, "application/json", json);
}

void rutaPortonStart(AsyncWebServerRequest *request) {
  activaModoPorton();
  request->send(200, "text/plain", "1");
}

void rutaPortonEnd(AsyncWebServerRequest *request) {
  desactivaModoPorton();
  request->send(200, "text/plain", "0");
}

void Prepara_Rutas() {
  webServer.on("/", mostrarInterfazHTML);
  webServer.on("/encenderLuz", rutaEncenderLed);
  webServer.on("/apagarLuz", rutaApagarLed);
  webServer.on("/Alimentar", rutaAlimentar);
  webServer.on("/ActualizaHora", rutaActuaHora);
  webServer.on("/apagarAire", rutaApagaAire);
  webServer.on("/encenderAire", rutaEnciendeAire);
  webServer.on("/reset", rutaReset);

  webServer.on("/api/luz", rutaEstadoLuz);
  webServer.on("/porton/start", rutaPortonStart);
  webServer.on("/porton/end", rutaPortonEnd);
  webServer.onNotFound([](AsyncWebServerRequest *request) {
    request->redirect("/");
  });

  webServer.begin();
}
