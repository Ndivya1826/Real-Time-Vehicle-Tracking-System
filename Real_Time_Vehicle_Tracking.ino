#include <TinyGPS++.h>
#include <SoftwareSerial.h>

// GPS Connections
SoftwareSerial gpsSerial(4, 3);   // RX, TX

// GSM Connections
SoftwareSerial gsmSerial(7, 8);   // RX, TX

TinyGPSPlus gps;

String phoneNumber = "+91XXXXXXXXXX";   // Replace with your mobile number

void setup()
{
  Serial.begin(9600);

  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  Serial.println("Vehicle Tracking System");

  delay(3000);

  gsmSerial.println("AT");
  delay(1000);

  gsmSerial.println("AT+CMGF=1");   // SMS Text Mode
  delay(1000);
}

void loop()
{
  while (gpsSerial.available())
  {
    gps.encode(gpsSerial.read());
  }

  if (gps.location.isUpdated())
  {
    float latitude = gps.location.lat();
    float longitude = gps.location.lng();

    Serial.print("Latitude: ");
    Serial.println(latitude, 6);

    Serial.print("Longitude: ");
    Serial.println(longitude, 6);

    sendSMS(latitude, longitude);

    delay(60000);   // Send location every 1 minute
  }
}

void sendSMS(float lat, float lon)
{
  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(phoneNumber);
  gsmSerial.println("\"");

  delay(1000);

  gsmSerial.println("Vehicle Current Location:");

  gsmSerial.print("Latitude: ");
  gsmSerial.println(lat, 6);

  gsmSerial.print("Longitude: ");
  gsmSerial.println(lon, 6);

  gsmSerial.print("Google Maps: https://www.google.com/maps?q=");
  gsmSerial.print(lat, 6);
  gsmSerial.print(",");
  gsmSerial.println(lon, 6);

  delay(500);

  gsmSerial.write(26);   // CTRL+Z to send SMS

  delay(5000);
}