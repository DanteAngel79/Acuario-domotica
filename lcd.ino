// Variables de control de la pantalla (Declaradas aquí si no están en el principal)
unsigned long ultimoCambioVista = 0;
const unsigned long intervaloVista = 10000;
byte vistaRotacion = 0;

// Variables para detectar cambios y evitar refrescos innecesarios
int h_anterior = -1;
int m_anterior = -1;
byte vistaAnterior = 255;
bool alertaAnterior = false;
String climaDescAnterior = "";

// Caracteres especiales para el icono del clima
byte sunTL[8] = { B00000, B00000, B00010, B00010, B10010, B01011, B00111, B00111 };
byte sunTR[8] = { B00000, B00000, B00000, B01000, B01001, B11010, B11100, B11100 };
byte sunBL[8] = { B00111, B00111, B01011, B10010, B00010, B00000, B00000, B00000 };
byte sunBR[8] = { B11100, B11100, B11010, B01001, B01000, B00000, B00000, B00000 };

void setupLCD() {
  myLCD.init();
  myLCD.clear();
  myLCD.backlight();
  
  // 1. Mensaje de bienvenida con scroll (Solo una vez al encender)
  // Añadimos espacios al final para que termine de pasar todo el nombre
  String mensaje = "Creado por AQUI_TU_NOMBRE con la participacion de AQUI_TU_COLABORADOR        "; 
  myLCD.setCursor(0, 1);
  myLCD.print(__DATE__); 
  
  for (int i = 0; i <= mensaje.length() - 16; i++) {
    myLCD.setCursor(0, 0);
    myLCD.print(mensaje.substring(i, i + 16));
    delay(250); 
  }
  
  delay(1000);
  myLCD.clear();
  
  // 2. Iniciar números grandes
  ThreeLineNumbersLCD.begin();
  ultimoCambioVista = millis();
}

void cargarCharsClima() {
  myLCD.createChar(0, sunTL);
  myLCD.createChar(1, sunTR);
  myLCD.createChar(2, sunBL);
  myLCD.createChar(3, sunBR);
}

void mostrarVistaPrincipal() {
  ThreeLineNumbersLCD.setBigNumberCursor(2);
  if (h < 10) ThreeLineNumbersLCD.print('0');
  ThreeLineNumbersLCD.print(h);
  
  ThreeLineNumbersLCD.setBigNumberCursor(8);
  ThreeLineNumbersLCD.print(':');
  
  ThreeLineNumbersLCD.setBigNumberCursor(10);
  if (m < 10) ThreeLineNumbersLCD.print('0');
  ThreeLineNumbersLCD.print(m);
}

void mostrarVistaClima() {
  myLCD.setCursor(0, 0);
  myLCD.write(byte(0));
  myLCD.write(byte(1));
  myLCD.setCursor(0, 1);
  myLCD.write(byte(2));
  myLCD.write(byte(3));
  
  myLCD.setCursor(3, 0);
  myLCD.print("Stgo:");
  myLCD.print(climaTemp, 0);
  myLCD.print((char)223);
  myLCD.print("C ");
  myLCD.print(climaHumedad);
  myLCD.print("%");
  
  myLCD.setCursor(3, 1);
  myLCD.print(climaDescripcion);
}

void mostrarVistaOTA() {
  myLCD.clear();
  myLCD.setCursor(0, 0);
  myLCD.print("OTA ACTIVADO");
  myLCD.setCursor(0, 1);
  myLCD.print("PRECAUCION!!!");
}

void handleLCDScreen() {
  unsigned long currentMillis = millis();
  bool necesitaRefrescar = false;

  // Prioridad: Alertas de seguridad
  if (mostrarOTA) {
    if (!alertaAnterior || vistaAnterior != 100) {
      mostrarVistaOTA();
      alertaAnterior = true;
      vistaAnterior = 100;
    }
    return;
  }

  // Si salimos de alerta, forzar refresco
  if (alertaAnterior) {
    alertaAnterior = false;
    necesitaRefrescar = true;
    myLCD.clear();
    if (vistaRotacion == 0) {
      ThreeLineNumbersLCD.begin();
    }
  }

  // Lógica de rotación de pantallas (Reloj <-> Clima)
  if (currentMillis - ultimoCambioVista >= intervaloVista) {
    ultimoCambioVista = currentMillis;
    myLCD.clear();

    vistaRotacion = (vistaRotacion == 0) ? 1 : 0;
    necesitaRefrescar = true;

    // Si cambia a reloj, inicializa la librería de números grandes
    if (vistaRotacion == 0) {
      ThreeLineNumbersLCD.begin();
    }
  }

  // Dibuja la vista correspondiente solo si hay cambios
  if (vistaRotacion == 0) {
    // Solo refrescar si cambió la hora o minuto
    if (h != h_anterior || m != m_anterior || necesitaRefrescar) {
      mostrarVistaPrincipal();
      h_anterior = h;
      m_anterior = m;
      vistaAnterior = 0;
    }
  } else {
    // Solo refrescar si cambió el clima o es necesario
    if (climaDescripcion != climaDescAnterior || necesitaRefrescar) {
      cargarCharsClima();
      mostrarVistaClima();
      climaDescAnterior = climaDescripcion;
      vistaAnterior = 1;
    }
  }
}