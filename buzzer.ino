void ejecutarActivarBuzzer() {
  buzzerActivo = true;
  tiempoUltimoCambioBuzzer = millis();
  estadoBuzzer = false;

  Serial.println(F("[BUZZER] Activado"));
}

void ejecutarDesactivarBuzzer() {
  buzzerActivo = false;
  noTone(BUZZER);
  digitalWrite(BUZZER, LOW);

  Serial.println(F("[BUZZER] Desactivado"));
}

void handleBuzzer() {
  unsigned long currentMillis = millis();

  if (buzzerActivo) {
    if (currentMillis - tiempoUltimoCambioBuzzer >= 100) {
      estadoBuzzer = !estadoBuzzer;
      if (estadoBuzzer) {
        tone(BUZZER, 2000);
      } else {
        noTone(BUZZER);
      }
      tiempoUltimoCambioBuzzer = currentMillis;
    }
  }
}