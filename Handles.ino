void handleLuz() {
  if (!ActivaLuz) return;
  if (EstadoDeseadoLuz == true) {
    ejecutarEncenderLed();
    Serial.println("[DEBUG] handleLuz - Luz: activado");
  } else {
    ejecutarApagarLed();
    Serial.println("[DEBUG] handleLuz - Luz: desactivado");
  }
  ActivaLuz = false;
}

void handleComida() {
  if (ActivaComida && !ComidaAlexaPendiente) {
    ComidaAlexaPendiente = true;
    ComidaAlexaStartTime = millis();
    ActivaComida = false;
    Serial.println("[DEBUG] handleComida - Comida: activado");
  }
  if (ComidaAlexaPendiente && (millis() - ComidaAlexaStartTime >= 200)) {
    ejecutarAlimentar();
    ComidaAlexaPendiente = false;
    Serial.println("[DEBUG] handleComida - Comida: desactivado");
  }
}

void handleAire() {
  if (!ActivaAire) return;
  if (EstadoDeseadoAire == true) {
    ejecutarEnciendeAire();
    Serial.println("[DEBUG] handleAire - Aire: activado");
  } else {
    ejecutarApagaAire();
    Serial.println("[DEBUG] handleAire - Aire: desactivado");
  }
  ActivaAire = false;
}
