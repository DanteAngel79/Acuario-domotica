void Configura_Ntp() {
  Hrs();
}

void forzarSincronizacionManual() {
  horarioDetectado = false;
  Hrs();
}

void detectarHorarioSiEsNecesario() {
  if (!horarioDetectado || (millis() - ultimaDeteccionHorario > 21600000)) {  // 6 horas
    NTPClient tempClient(udp, "ntp.shoa.cl", (-4 * 3600), 3600);
    tempClient.begin();
    if (tempClient.update()) {
      time_t rawTime = tempClient.getEpochTime();
      struct tm* timeInfo = localtime(&rawTime);
      int mesActual = timeInfo->tm_mon + 1;
      bool esVerano = (mesActual >= 9 || mesActual <= 3);
      estadoDelLED2 = !esVerano;
      horarioDetectado = true;
      ultimaDeteccionHorario = millis();
    }
  }
}

void Hrs() {
  if (ActualizandoNTP) return;
  detectarHorarioSiEsNecesario();
  ActualizandoNTP = true;
  TiempoInicioNTP = millis();
  if (ntpClient != nullptr) {
    delete ntpClient;
  }
  if (estadoDelLED2 == false) {
    ntpClient = new NTPClient(udp, "ntp.shoa.cl", (-3 * 3600), 3600);
  } else {
    ntpClient = new NTPClient(udp, "ntp.shoa.cl", (-4 * 3600), 3600);
  }
  ntpClient->begin();
}

void handleNTP() {
  if (ActualizandoNTP && ntpClient != nullptr) {
    if (ntpClient->update()) {
      h = int(ntpClient->getHours());
      m = int(ntpClient->getMinutes());
      s = int(ntpClient->getSeconds());

      s = s + 1;
      if (s >= 60) {
        s = 0;
        m = m + 1;
        if (m >= 60) {
          m = 0;
          h = h + 1;
          if (h >= 24) {
            h = 0;
          }
        }
      }

      // Formato consistente: hora sin cero, minutos y segundos con cero
      String minStr = (m < 10) ? "0" + String(m) : String(m);
      String secStr = (s < 10) ? "0" + String(s) : String(s);
      horaVirtual = String(h) + ":" + minStr + ":" + secStr;
      hora = horaVirtual;
      contadooR = 0;
      contadorDecimas = 0;

      ActualizandoNTP = false;
      delete ntpClient;
      ntpClient = nullptr;
    } else {
      if (millis() - TiempoInicioNTP > 10000) {
        ActualizandoNTP = false;
        delete ntpClient;
        ntpClient = nullptr;
      }
    }
  }
}

void RelojDigital() {
  contadorDecimas++;
  if (contadorDecimas >= 10) {
    contadorDecimas = 0;
    s = s + 1;
    if (s >= 60) {
      m = m + 1;
      s = 0;
      if (m >= 60) {
        h = h + 1;
        m = 0;
      }
      if (h >= 24) {
        h = 0;
      }
    }
  }
  // Formato sin ceros iniciales en hora, pero con ceros en minutos y segundos
  String minStr = (m < 10) ? "0" + String(m) : String(m);
  String secStr = (s < 10) ? "0" + String(s) : String(s);
  horaVirtual = String(h) + ":" + minStr + ":" + secStr;
  hourS = String(h) + ":" + minStr + ":00";
}

void onoff() {
  contadooR = contadooR + 1;

  // Solo procesar si cambió el segundo (evita ejecuciones múltiples)
  if (hora == ultimaHoraProcesada) {
    return;
  }
  ultimaHoraProcesada = hora;

  if (hora == "23:59:59") {
    ComidaCuenta = 0;
    AireCuenta = 0;
    LuzCuenta = 0;
  }
  if (hora == "23:30:30") {
    digitalWrite(ReleAire, HIGH);
    estadoDelLED1 = false;
  }
  if (hora == "4:09:30") {
    digitalWrite(ReleAire, LOW);
    estadoDelLED1 = true;
    AireCuenta++;
  }
  if (hora == "9:30:30") {
    digitalWrite(ReleAire, HIGH);
    estadoDelLED1 = false;
  }
  if (hora == "9:33:30") {
    ejecutarAlimentar();
  }
  if (hora == "15:30:30") {
    digitalWrite(ReleAire, LOW);
    estadoDelLED1 = true;
    AireCuenta++;
  }
  if (hora == "15:33:30") {
    ejecutarAlimentar();
  }
  if (hora == "19:30:30") {
    digitalWrite(ReleAire, HIGH);
    estadoDelLED1 = false;
  }
  if (hora == "22:40:30") {
    digitalWrite(ReleAire, LOW);
    estadoDelLED1 = true;
    AireCuenta++;
  }
  if (hora == "22:41:30") {
    ejecutarAlimentar();
  }
  // Encendido de luz: 8:20:30 principal, rango 8:20-8:27 como respaldo
  if (hora == "8:20:30") {
    digitalWrite(ReleLuz, LOW);
    digitalWrite(ReleLed, LOW);
    estadoDelLED = true;
    LuzCuenta++;
  } else if (h == 8 && m >= 20 && m <= 27 && estadoDelLED == false) {
    // Respaldo: si no encendió en 8:20:30, encender en este rango
    digitalWrite(ReleLuz, LOW);
    digitalWrite(ReleLed, LOW);
    estadoDelLED = true;
  }

  // Apagado de luz: 23:20:30 principal, rango 23:20-23:27 como respaldo
  if (hora == "23:20:30") {
    digitalWrite(ReleLed, HIGH);
    digitalWrite(ReleLuz, HIGH);
    estadoDelLED = false;
  } else if (h == 23 && m >= 20 && m <= 27 && estadoDelLED == true) {
    // Respaldo: si no apagó en 23:20:30, apagar en este rango
    digitalWrite(ReleLed, HIGH);
    digitalWrite(ReleLuz, HIGH);
    estadoDelLED = false;
  }

  if (contadooR >= 2760) {  // 46 minutos
    Hrs();
    contadooR = 0;
  }
}