#include <Arduino.h>
#include <Wire.h>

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

Adafruit_SH1106G display =
    Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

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


// SETUP

void setup() {

    Serial.begin(115200);

    delay(1000);

    Serial.println("INICIANDO SISTEMA");

   
    // I2C
    

    Wire.begin(21, 22);

   
    // OLED
    

    if (!display.begin(OLED_ADDR, true)) {

        Serial.println("ERROR OLED");

       // while (1) {
       //     delay(10);
      //  }
    }

    display.clearDisplay();

    display.setTextSize(1);

    display.setTextColor(SH110X_WHITE);

    display.setCursor(0, 0);

    display.println("Iniciando...");

    display.display();

    delay(1000);

  
    // BME280
 

    if (!bme.begin(0x76)) {

        Serial.println("ERROR BME280");

        display.clearDisplay();

        display.setCursor(0, 0);

        display.println("ERROR BME280");

        display.display();

     //   while (1) {
     //       delay(10);
     //   }
    }

    Serial.println("BME280 OK");


    // MPU6050
 

    if (!mpu.begin()) {

        Serial.println("ERROR MPU6050");

        display.clearDisplay();

        display.setCursor(0, 0);

        display.println("ERROR MPU6050");

        display.display();

     //   while (1) {
     //       delay(10);
     //   }
    }

    Serial.println("MPU6050 OK");

    // CONFIG MPU6050
 

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

    mpu.setGyroRange(MPU6050_RANGE_500_DEG);

    mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);

    // GPS
   

    gpsSerial.begin(9600, SERIAL_8N1, 16, 17);

    Serial.println("GPS INICIADO");

    // PANTALLA


    display.clearDisplay();

    display.setCursor(0, 0);

    display.println("SISTEMA LISTO");
    display.println("");
    display.println("BME280 OK");
    display.println("MPU6050 OK");
    display.println("GPS OK");

    display.display();

    Serial.println("SISTEMA LISTO");

    delay(2000);
}

void loop() {

  
    // BME280


    temperaturaBME = bme.readTemperature();

    presion = bme.readPressure() / 100.0F;

    altitud = bme.readAltitude(1013.25);

    humedad = bme.readHumidity();


    // MPU6050


    mpu.getEvent(&a, &g, &temp);


    // GPS
  

    while (gpsSerial.available()) {

        gps.encode(gpsSerial.read());
    }

  
    // SERIAL


    Serial.println("========== TELEMETRIA ==========");

    Serial.print("Temperatura: ");
    Serial.print(temperaturaBME);
    Serial.println(" C");

    Serial.print("Humedad: ");
    Serial.print(humedad);
    Serial.println(" %");

    Serial.print("Presion: ");
    Serial.print(presion);
    Serial.println(" hPa");

    Serial.print("Altitud: ");
    Serial.print(altitud);
    Serial.println(" m");

    Serial.println("");

    Serial.print("Accel X: ");
    Serial.print(a.acceleration.x);

    Serial.print(" Y: ");
    Serial.print(a.acceleration.y);

    Serial.print(" Z: ");
    Serial.print(a.acceleration.z);

    Serial.println(" m/s^2");

    Serial.print("Gyro X: ");
    Serial.print(g.gyro.x);

    Serial.print(" Y: ");
    Serial.print(g.gyro.y);

    Serial.print(" Z: ");
    Serial.print(g.gyro.z);

    Serial.println(" rad/s");

    Serial.println("");

    if (gps.location.isValid()) {

        Serial.print("Latitud: ");
        Serial.println(gps.location.lat(), 6);

        Serial.print("Longitud: ");
        Serial.println(gps.location.lng(), 6);

    } else {

        Serial.println("GPS SIN SENAL");
    }

    Serial.println("");

 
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

    if (gps.location.isValid()) {

        display.print("LAT:");
        display.println(gps.location.lat(), 2);

        display.print("LON:");
        display.println(gps.location.lng(), 2);

    } else {

        display.println("GPS SIN SENAL");
    }

    display.display();

    delay(500);
}
