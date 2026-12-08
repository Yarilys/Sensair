#include <Wire.h>
#include <U8g2lib.h>
#include "DHT.h"

const int Led = 6;
const int Light = A3;

// Pantalla OLED SSD1315 128x64
U8G2_SSD1315_128X64_NONAME_1_HW_I2C display(
  U8G2_R0, U8X8_PIN_NONE
);

// Sensor de temperatura y humedad DHT20
#define DHTTYPE DHT20
DHT dht(DHTTYPE);

// Mediciones
float temperatura = 0;
float humedad = 0;
int valorLuz = 0;

// Estados de los sensores
const char* estadoTemp;
const char* estadoHumedad;
const char* estadoLuz;

// Control de alertas
bool condicionCritica = false;
bool lecturaDHTValida = false;

// Control de tiempo
unsigned long tiempoAnterior = 0;
const unsigned long intervalo = 2000;

void setup() {

  pinMode(Led, OUTPUT);
  pinMode(Light, INPUT);

  Serial.begin(9600);

  Wire.begin();

  display.begin();

  dht.begin();

  digitalWrite(Led, LOW);

  Serial.println("SensAir iniciado");

}

void loop() {

  unsigned long tiempoActual = millis();

  if (tiempoActual - tiempoAnterior >= intervalo) {

    tiempoAnterior = tiempoActual;

    // A. LECTURA DE LOS SENSORES
    valorLuz = analogRead(Light);

    float datosDHT[2] = {0};

    if (dht.readTempAndHumidity(datosDHT) == 0) {

      humedad = datosDHT[0];
      temperatura = datosDHT[1];

      lecturaDHTValida = true;

    }
    else {
      lecturaDHTValida = false;

      Serial.println("Error leyendo DHT20");
    }

    // B. CLASIFICACION DE TEMPERATURA
    if (lecturaDHTValida) {

      if (temperatura < 15) {
        estadoTemp = "Critico frio";
      }
      else if (temperatura < 18) {
        estadoTemp = "Frio";
      }
      else if (temperatura < 20) {
        estadoTemp = "Atencion";
      }
      else if (temperatura <= 24) {
        estadoTemp = "Confortable";
      }
      else if (temperatura <= 26) {
        estadoTemp = "Atencion";
      }
      else if (temperatura < 30) {
        estadoTemp = "Caluroso";
      }
      else {
        estadoTemp = "Critico calor";
      }

      // C. CLASIFICACION DE HUMEDAD
      if (humedad < 20) {
        estadoHumedad = "Critica baja";
      }
      else if (humedad < 30) {
        estadoHumedad = "Aire seco";
      }
      else if (humedad <= 60) {
        estadoHumedad = "Normal";
      }
      else if (humedad <= 70) {
        estadoHumedad = "Elevada";
      }
      else if (humedad <= 80) {
        estadoHumedad = "Muy elevada";
      }
      else {
        estadoHumedad = "Critica alta";
      }

    }

    // D. CLASIFICACION DE LUZ
    if (valorLuz > 500) {
      estadoLuz = "Luz fuerte";
    }
    else if (valorLuz > 90) {
      estadoLuz = "Luz moderada";
    }
    else {
      estadoLuz = "Poca luz";
    }

    // E. CONTROL DEL LED
    if (!lecturaDHTValida) {
      condicionCritica = true;
    }
    else if (
      temperatura < 15 ||
      temperatura >= 30 ||
      humedad < 20 ||
      humedad > 80
    ) {
      condicionCritica = true;
    }
    else {
      condicionCritica = false;
    }

    if (condicionCritica) {
      digitalWrite(Led, HIGH);
    }
    else {
      digitalWrite(Led, LOW);
    }

    // F. MOSTRAR INFORMACION EN OLED
    char linea1[32];
    char linea2[32];
    char linea3[32];
    char linea4[32];

    if (lecturaDHTValida) {

      char tempTexto[10];
      char humedadTexto[10];

      dtostrf(temperatura, 4, 1, tempTexto);
      dtostrf(humedad, 4, 1, humedadTexto);

      snprintf(linea1, sizeof(linea1),
               "T:%sC %s", tempTexto, estadoTemp);

      snprintf(linea2, sizeof(linea2),
               "H:%s%% %s", humedadTexto, estadoHumedad);

      snprintf(linea3, sizeof(linea3),
               "L:%d %s", valorLuz, estadoLuz);

      if (condicionCritica) {
        snprintf(linea4, sizeof(linea4),
                 "ALERTA CRITICA");
      }
      else {
        snprintf(linea4, sizeof(linea4),
                 "Condiciones OK");
      }

    }
    else {

      snprintf(linea1, sizeof(linea1), "Error leyendo DHT20");
      snprintf(linea2, sizeof(linea2), "Revisar sensor/I2C");

      snprintf(linea3, sizeof(linea3),
               "L:%d %s", valorLuz, estadoLuz);

      snprintf(linea4, sizeof(linea4),
               "ALERTA: sin lectura");

    }

    display.firstPage();

    do {

      display.setFont(u8g2_font_5x8_tf);

      display.drawStr(0, 8, linea1);
      display.drawStr(0, 22, linea2);
      display.drawStr(0, 36, linea3);
      display.drawStr(0, 50, linea4);

    } while (display.nextPage());

    // G. INFORMACION EN MONITOR SERIE
    if (lecturaDHTValida) {

      Serial.print("Temperatura: ");
      Serial.print(temperatura, 1);
      Serial.println(" C");

      Serial.print("Humedad: ");
      Serial.print(humedad, 1);
      Serial.println(" %");

    }

    Serial.print("Luz: ");
    Serial.println(valorLuz);

    Serial.println("----------------------");

  }

}
