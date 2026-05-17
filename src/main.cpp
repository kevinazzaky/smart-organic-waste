#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32Servo.h>


#define WASTE_SENSOR_PIN 34

#define TRIG_PIN 18
#define ECHO_PIN 19

#define SERVO_PIN 13
#define LED_RED_PIN 2
#define LED_GREEN_PIN 27
#define BUZZER_PIN 4

const char* ssid = "Wokwi-GUEST";
const char* password = "";

String apiKey = "ISI_WRITE_API_KEY_THINGSPEAK";

// ===================== OBJEK DAN VARIABEL =====================
Servo lidServo;

const float BIN_HEIGHT_CM = 100.0;

// ThingSpeak aman dikirim setiap 20 detik
const unsigned long sendInterval = 20000;
unsigned long lastSendTime = 0;

int sensorRaw = 0;
int sensorPercent = 0;

int wasteStatus = 0;
// 1 = organik diterima
// 2 = anorganik ditolak
// 3 = tong penuh

String wasteText = "BELUM TERDETEKSI";

float distanceCm = 0;
int binFill = 0;

int alarmStatus = 0;
// 0 = aman
// 1 = alarm aktif

bool wifiConnected = false;

// ===================== KONEKSI WIFI =====================
void connectWiFi() {
  Serial.println();
  Serial.println("Menghubungkan ke WiFi Wokwi-GUEST...");

  WiFi.begin(ssid, password);

  int retry = 0;

  while (WiFi.status() != WL_CONNECTED && retry < 30) {
    delay(500);
    Serial.print(".");
    retry++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println("WiFi Terhubung!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    wifiConnected = false;
    Serial.println("WiFi belum terhubung. Simulasi tetap berjalan tanpa kirim data.");
  }
}

// ===================== BACA SENSOR ULTRASONIC =====================
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return BIN_HEIGHT_CM;
  }

  float distance = duration * 0.0343 / 2.0;

  if (distance < 0) {
    distance = 0;
  }

  if (distance > BIN_HEIGHT_CM) {
    distance = BIN_HEIGHT_CM;
  }

  return distance;
}

// ===================== CEK KAPASITAS TONG ORGANIK =====================
void readBinCapacity() {
  distanceCm = readDistanceCm();

  binFill = (int)((BIN_HEIGHT_CM - distanceCm) / BIN_HEIGHT_CM * 100.0);
  binFill = constrain(binFill, 0, 100);
}

// ===================== CEK JENIS SAMPAH =====================
void readWasteType() {
  sensorRaw = analogRead(WASTE_SENSOR_PIN);
  sensorPercent = map(sensorRaw, 0, 4095, 0, 100);

  if (binFill >= 80) {
    wasteStatus = 3;
    wasteText = "TONG ORGANIK PENUH";
    alarmStatus = 1;

    lidServo.write(0);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_RED_PIN, HIGH);
    tone(BUZZER_PIN, 1000);
  }
  else if (sensorPercent >= 50) {
    wasteStatus = 1;
    wasteText = "ORGANIK - DITERIMA";
    alarmStatus = 0;

    lidServo.write(90);
    digitalWrite(LED_GREEN_PIN, HIGH);
    digitalWrite(LED_RED_PIN, LOW);
    noTone(BUZZER_PIN);
  }
  else {
    wasteStatus = 2;
    wasteText = "ANORGANIK - DITOLAK";
    alarmStatus = 1;

    lidServo.write(0);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_RED_PIN, HIGH);
    tone(BUZZER_PIN, 800);
  }
}

// ===================== TAMPILKAN DATA KE TERMINAL =====================
void printData() {
  Serial.println();
  Serial.println("======================================");
  Serial.println("SMART ORGANIC WASTE BIN IOT");
  Serial.println("======================================");

  Serial.print("Nilai Raw Sensor   : ");
  Serial.println(sensorRaw);

  Serial.print("Nilai Sensor Sampah: ");
  Serial.print(sensorPercent);
  Serial.println(" %");

  Serial.print("Status Sampah      : ");
  Serial.println(wasteText);

  Serial.print("Jarak Ultrasonic   : ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  Serial.print("Kapasitas Tong     : ");
  Serial.print(binFill);
  Serial.println(" %");

  Serial.print("Status Alarm       : ");
  if (alarmStatus == 1) {
    Serial.println("AKTIF");
  } else {
    Serial.println("AMAN");
  }

  Serial.print("Status WiFi        : ");
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("TERHUBUNG");
  } else {
    Serial.println("TIDAK TERHUBUNG");
  }

  Serial.println("======================================");
}

// ===================== KIRIM DATA KE THINGSPEAK =====================
void sendToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi terputus. Mencoba menghubungkan ulang...");
    connectWiFi();
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Data tidak dikirim karena WiFi belum terhubung.");
    return;
  }

  HTTPClient http;

  String url = "http://api.thingspeak.com/update?api_key=" + apiKey +
               "&field1=" + String(sensorPercent) +
               "&field2=" + String(wasteStatus) +
               "&field3=" + String(binFill) +
               "&field4=" + String(alarmStatus);

  Serial.println();
  Serial.println("Mengirim data ke ThingSpeak...");
  Serial.print("Field 1 - Nilai Sensor Sampah : ");
  Serial.println(sensorPercent);

  Serial.print("Field 2 - Status Sampah       : ");
  Serial.println(wasteStatus);

  Serial.print("Field 3 - Kapasitas Tong      : ");
  Serial.println(binFill);

  Serial.print("Field 4 - Status Alarm        : ");
  Serial.println(alarmStatus);

  http.begin(url);

  int httpCode = http.GET();
  String response = http.getString();

  Serial.print("HTTP Response Code: ");
  Serial.println(httpCode);

  Serial.print("Response Entry ID : ");
  Serial.println(response);

  if (httpCode == 200 && response.toInt() > 0) {
    Serial.println("Data berhasil masuk ke ThingSpeak.");
  } else {
    Serial.println("Data belum masuk. Cek API Key atau tunggu interval 20 detik.");
  }

  http.end();
}

// ===================== SETUP =====================
void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("======================================");
  Serial.println("TEST SERIAL MONITOR WOKWI");
  Serial.println("Jika tulisan ini muncul, terminal berhasil.");
  Serial.println("Project IoT: Smart Organic Waste Bin");
  Serial.println("======================================");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_RED_PIN, LOW);
  digitalWrite(LED_GREEN_PIN, LOW);
  noTone(BUZZER_PIN);

  lidServo.attach(SERVO_PIN);
  lidServo.write(0);

  connectWiFi();

  Serial.println("Setup selesai. Sistem mulai membaca sensor...");
}

// ===================== LOOP =====================
void loop() {
  Serial.println();
  Serial.println("Loop berjalan - membaca sensor...");

  readBinCapacity();
  readWasteType();
  printData();

  if (millis() - lastSendTime >= sendInterval) {
    sendToThingSpeak();
    lastSendTime = millis();
  }

  delay(2000);
}