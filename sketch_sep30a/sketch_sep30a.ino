#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// ============= PIN DEFINISI =================
#define TRIG D11
#define ECHO D10
#define LDR D2  // DO dari modul LDR

// ============= WIFI CONFIG ==================
const char* ssid = "WIFI GRATIS";
const char* password = "12345678";

// ============= THINGSPEAK ===================
String apiKey = "API_KEY_THINGSPEAK";
const char* server = "http://api.thingspeak.com/update";

void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LDR, INPUT);

  // ==== CONNECT TO WIFI ====
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Tersambung!");
}

void loop() {

  // ================== BACA ULTRASONIK ==================
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long durasi = pulseIn(ECHO, HIGH);
  float jarak = durasi * 0.034 / 2;

  // ================== BACA LDR DIGITAL ==================
  int cahaya = digitalRead(LDR);
  // 1 = terang, 0 = gelap

  // ================== TAMPILKAN DI SERIAL ==================
  Serial.println("=== DATA SENSOR ===");
  Serial.print("Jarak: ");
  Serial.print(jarak);
  Serial.println(" cm");

  Serial.print("Cahaya (1=Terang, 0=Gelap): ");
  Serial.println(cahaya);

  // ================== KIRIM KE THINGSPEAK ==================
  if (WiFi.status() == WL_CONNECTED) {

    WiFiClient client;
    HTTPClient http;

    String url = String(server)
                 + "?api_key=" + apiKey
                 + "&field1=" + jarak
                 + "&field2=" + cahaya;

    http.begin(client, url);  // FIX ERROR BEGIN()

    int kode = http.GET();

    Serial.print("Response ThingSpeak: ");
    Serial.println(kode);

    http.end();
  }

  delay(15000);  // update ThingSpeak tiap 15 detik
}
