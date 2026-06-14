void ejecutarEncenderLed() {
  estadoDelLED = true;
  estado = false;
  ReleLuzEncendido = true;
  digitalWrite(ReleLuz, LOW);
  // TelnetStream.println("activa luz");
  digitalWrite(ReleLed, LOW);
  // TelnetStream.println("activa led");
  LuzCuenta++;
  publicarEstadosAlexa();
}

void ejecutarApagarLed() {
  estadoDelLED = false;
  estado = true;
  ReleLuzEncendido = false;
  digitalWrite(ReleLuz, HIGH);
  // TelnetStream.println("desactiva luz");
  digitalWrite(ReleLed, HIGH);
  // TelnetStream.println("desactiva led");
  publicarEstadosAlexa();
}

