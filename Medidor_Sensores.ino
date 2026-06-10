#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>

#include <Adafruit_BME280.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#include <TinyGPSPlus.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>


// OLED SH1106


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SH1106G display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    OLED_RESET);


// BME280


Adafruit_BME280 bme;


// MPU6050


Adafruit_MPU6050 mpu;


// GPS


TinyGPSPlus gps;
HardwareSerial gpsSerial(1);


// VARIABLES BME280


float temperaturaBME;
float presion;
float altitud;
float humedad;


// VARIABLES MPU6050


sensors_event_t a, g, temp;


// ESP-NOW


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

uint8_t direccionReceptor[] = {
    0xB8, 0xD6, 0x1A, 0x42, 0x4A, 0xA0
};

esp_now_peer_info_t peerInfo;

// SETUP

void OnDataSent(const wifi_tx_info_t *info,
                esp_now_send_status_t status)
{
    if(status == ESP_NOW_SEND_SUCCESS)
    {
        Serial.println("ESP-NOW OK");
    }
    else
    {
        Serial.println("ERROR ENVIO");
    }
}

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println("INICIANDO SISTEMA");


    // I2C
 

    Wire.begin(21, 22);


    // OLED


    if (!display.begin(OLED_ADDR, true))
    {
        Serial.println("ERROR OLED");
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SH110X_WHITE);
    display.setCursor(0, 0);
    display.println("Iniciando...");
    display.display();

    delay(1000);


    // BME280


    if (!bme.begin(0x76))
    {
        Serial.println("ERROR BME280");
    }
    else
    {
        Serial.println("BME280 OK");
    }


    // MPU6050
 

    if (!mpu.begin())
    {
        Serial.println("ERROR MPU6050");
    }
    else
    {
        Serial.println("MPU6050 OK");
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);


    // GPS


    gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
    WiFi.mode(WIFI_STA);

if (esp_now_init() != ESP_OK)
{
    Serial.println("Error ESP-NOW");
    return;
}

esp_now_register_send_cb(OnDataSent);

memcpy(peerInfo.peer_addr,
       direccionReceptor,
       6);

peerInfo.channel = 0;
peerInfo.encrypt = false;

if (esp_now_add_peer(&peerInfo) != ESP_OK)
{
    Serial.println("Error agregando receptor");
    return;
}

    Serial.println("GPS INICIADO");


    // PANTALLA INICIO


    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("SISTEMA LISTO");
    display.println("BME280 OK");
    display.println("MPU6050 OK");
    display.println("GPS OK");
    display.display();

    delay(2000);
}


// LOOP


void loop()
{

    // BME280

    temperaturaBME = bme.readTemperature();
    humedad = bme.readHumidity();
    presion = bme.readPressure() / 100.0F;
    altitud = bme.readAltitude(1013.25);
    datos.temperatura = temperaturaBME;
datos.humedad = humedad;
datos.presion = presion;
datos.altitud = altitud;


    // MPU6050


    mpu.getEvent(&a, &g, &temp);datos.ax = a.acceleration.x;
datos.ay = a.acceleration.y;
datos.az = a.acceleration.z;

datos.gx = g.gyro.x;
datos.gy = g.gyro.y;
datos.gz = g.gyro.z;


    // GPS


    while (gpsSerial.available())
    {
        gps.encode(gpsSerial.read());
        datos.lat = gps.location.lat();
datos.lng = gps.location.lng();
    }


    // SERIAL


    Serial.println("========== TELEMETRIA ==========");

    Serial.print("T: ");
    Serial.print(temperaturaBME);
    Serial.println(" C");

    Serial.print("H: ");
    Serial.print(humedad);
    Serial.println(" %");

    Serial.print("P: ");
    Serial.print(presion);
    Serial.println(" hPa");

    Serial.print("A: ");
    Serial.print(altitud);
    Serial.println(" m");

    Serial.print("AX: ");
    Serial.print(a.acceleration.x);
    Serial.print(" AY: ");
    Serial.print(a.acceleration.y);
    Serial.print(" AZ: ");
    Serial.println(a.acceleration.z);

    Serial.print("GX: ");
    Serial.print(g.gyro.x);
    Serial.print(" GY: ");
    Serial.print(g.gyro.y);
    Serial.print(" GZ: ");
    Serial.println(g.gyro.z);

    if (gps.location.isValid())
    {
        Serial.print("LAT: ");
        Serial.println(gps.location.lat(), 6);

        Serial.print("LON: ");
        Serial.println(gps.location.lng(), 6);
    }
    else
    {
        Serial.println("GPS SIN SENAL");
        datos.lat = 0;
datos.lng = 0;
    }


    // OLED


    display.clearDisplay();
    display.setCursor(0, 0);

    display.print("T:");
    display.print(temperaturaBME, 1);
    display.println(" C");

    display.print("H:");
    display.print(humedad, 0);
    display.println(" %");

    display.print("P:");
    display.print(presion, 0);
    display.println(" hPa");

    display.print("A:");
    display.print(altitud, 1);
    display.println(" m");

    display.println("------");

    if (gps.location.isValid())
    {
        display.print("LAT:");
        display.println(gps.location.lat(), 2);

        display.print("LON:");
        display.println(gps.location.lng(), 2);
    }
    else
    {
        display.println("GPS SIN SENAL");
    }

    display.display();
    esp_now_send(
    direccionReceptor,
    (uint8_t *)&datos,
    sizeof(datos)
);

    delay(500);
}
