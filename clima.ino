const float LATITUD = -33.5208;
const float LONGITUD = -70.5997;
unsigned long ultimaActualizacionClima = 0;
const unsigned long intervaloActualizacionClima = 3600000;

void obtenerClima() {
  if (WiFi.status() != WL_CONNECTED) return;
  WiFiClient client;
  HTTPClient http;
  String url = "http://api.open-meteo.com/v1/forecast?latitude=" + String(LATITUD, 4) +
               "&longitude=" + String(LONGITUD, 4) +
               "&current=temperature_2m,relative_humidity_2m,weather_code&timezone=America/Santiago";
  http.begin(client, url);
  http.setTimeout(10000);
  int httpCode = http.GET();
  if (httpCode > 0) {
    if (httpCode == HTTP_CODE_OK) {
      String payload = http.getString();
      int currentIndex = payload.indexOf("\"current\":");
      if (currentIndex > 0) {
        String currentSection = payload.substring(currentIndex);
        int tempIndex = currentSection.indexOf("\"temperature_2m\":");
        if (tempIndex > 0) {
          int tempStart = tempIndex + 17;
          int tempEnd = currentSection.indexOf(",", tempStart);
          if (tempEnd < 0) tempEnd = currentSection.indexOf("}", tempStart);
          String tempStr = currentSection.substring(tempStart, tempEnd);
          tempStr.trim();
          climaTemp = tempStr.toFloat();
        }
        int humIndex = currentSection.indexOf("\"relative_humidity_2m\":");
        if (humIndex > 0) {
          int humStart = humIndex + 23;
          int humEnd = currentSection.indexOf(",", humStart);
          if (humEnd < 0) humEnd = currentSection.indexOf("}", humStart);
          String humStr = currentSection.substring(humStart, humEnd);
          humStr.trim();
          climaHumedad = humStr.toInt();
        }
        int weatherIndex = currentSection.indexOf("\"weather_code\":");
        if (weatherIndex > 0) {
          int weatherStart = weatherIndex + 15;
          int weatherEnd = currentSection.indexOf(",", weatherStart);
          if (weatherEnd < 0) weatherEnd = currentSection.indexOf("}", weatherStart);
          String weatherStr = currentSection.substring(weatherStart, weatherEnd);
          weatherStr.trim();
          int weatherCode = weatherStr.toInt();
          climaDescripcion = obtenerDescripcionClima(weatherCode);
        }
      }
    }
  }
  http.end();
}

String obtenerDescripcionClima(int code) {
  if (code == 0) return "Despejado";
  if (code == 1) return "Mayorm. desp.";
  if (code == 2) return "Parc. nublado";
  if (code == 3) return "Nublado";
  if (code >= 45 && code <= 48) return "Niebla";
  if (code >= 51 && code <= 55) return "Llovizna";
  if (code >= 56 && code <= 57) return "Llovizna fria";
  if (code >= 61 && code <= 65) return "Lluvia";
  if (code >= 66 && code <= 67) return "Lluvia helada";
  if (code >= 71 && code <= 75) return "Nieve";
  if (code == 77) return "Granizo";
  if (code >= 80 && code <= 82) return "Aguacero";
  if (code >= 85 && code <= 86) return "Nevada";
  if (code >= 95 && code <= 99) return "Tormenta";
  return "Desconocido";
}

void handleClima() {
  if (millis() - ultimaActualizacionClima >= intervaloActualizacionClima) {
    ultimaActualizacionClima = millis();
    obtenerClima();
  }
}
