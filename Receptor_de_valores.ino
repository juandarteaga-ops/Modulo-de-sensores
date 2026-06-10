#include <WiFi.h>
#include <esp_now.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>


// OLED


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SH1106G display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    OLED_RESET);u8j7


// ESTRUCTURA TELEMETRIA


typedef struct {

    float temperatura;
    float humedad;
    float presion;
    float altitud;

    float ax;
    float ay;
    float az;

    float gx;
    float gy;
    float gz;

    double lat;
    double lng;

} Telemetria;

Telemetria datos;


// RECEPCION ESP-NOW


void recibirDatos(
    const esp_now_recv_info *info,
    const uint8_t *incomingData,
    int len)
{
    memcpy(&datos,
           incomingData,
           sizeof(datos));

    Serial.println("\n===== TELEMETRIA =====");

    Serial.print("Temp: ");
    Serial.println(datos.temperatura);

    Serial.print("Hum: ");
    Serial.println(datos.humedad);

    Serial.print("Pres: ");
    Serial.println(datos.presion);

    Serial.print("Alt: ");
    Serial.println(datos.altitud);

    Serial.print("Lat: ");
    Serial.println(datos.lat, 6);

    Serial.print("Lon: ");
    Serial.println(datos.lng, 6);

 
    // OLED
   
    display.clearDisplay();
    display.setCursor(0, 0);

    display.print("T:");
    display.print(datos.temperatura, 1);
    display.println(" C");

    display.print("H:");
    display.print(datos.humedad, 0);
    display.println(" %");

    display.print("P:");
    display.print(datos.presion, 0);
    display.println(" hPa");

    display.print("A:");
    display.print(datos.altitud, 1);
    display.println(" m");

    display.println("------");

    display.print("LAT:");
    display.println(datos.lat, 2);

    display.print("LON:");
    display.println(datos.lng, 2);

    display.display();
}

// SETUP


void setup()
{
    Serial.begin(115200);

    Wire.begin(21, 22);

    if (!display.begin(OLED_ADDR, true))
    {
        Serial.println("ERROR OLED");
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SH110X_WHITE);
    display.setCursor(0, 0);
    display.println("RECEPTOR");
    display.println("INICIANDO...");
    display.display();

    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK)
    {
        Serial.println("Error ESP-NOW");
        return;
    }

    esp_now_register_recv_cb(recibirDatos);

    Serial.println("RECEPTOR LISTO");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("ESP-NOW OK");
    display.println("Esperando...");
    display.display();
}


// LOOP


void loop()
{
}
