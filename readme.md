# Smart Organic Waste Bin IoT

Project ini merupakan simulator tempat sampah organik pintar berbasis Internet of Things menggunakan ESP32, Wokwi, PlatformIO, dan ThingSpeak.

## Komponen

- ESP32 DevKit
- Potentiometer
- Sensor Ultrasonic HC-SR04
- Servo Motor
- LED Hijau
- LED Merah
- Buzzer
- ThingSpeak

## Cara Menjalankan Project

1. Clone repository ini.
2. Buka folder project menggunakan Visual Studio Code.
3. Pastikan extension berikut sudah terpasang:
   - PlatformIO IDE
   - Wokwi for VS Code
4. Buka file `platformio.ini`.
5. Jalankan Build melalui:
   PlatformIO > esp32dev > General > Build
6. Setelah build berhasil, buka file `diagram.json`.
7. Klik tombol Play pada Wokwi untuk menjalankan simulator.

## Pengujian

### 1. Sampah Organik Diterima

- Putar potentiometer ke kanan atau nilai tinggi.
- Pastikan ultrasonic distance belum penuh.
- Hasil:
  - Servo terbuka
  - LED hijau menyala
  - LED merah mati
  - Buzzer mati
  - ThingSpeak Field 2 = 1
  - ThingSpeak Field 4 = 0

### 2. Sampah Anorganik Ditolak

- Putar potentiometer ke kiri atau nilai rendah.
- Hasil:
  - Servo tertutup
  - LED hijau mati
  - LED merah menyala
  - Buzzer berbunyi
  - ThingSpeak Field 2 = 2
  - ThingSpeak Field 4 = 1

### 3. Tong Organik Penuh

- Klik sensor ultrasonic HC-SR04.
- Atur distance menjadi 2 cm.
- Hasil:
  - Servo tertutup
  - LED hijau mati
  - LED merah menyala
  - Buzzer berbunyi
  - ThingSpeak Field 2 = 3
  - ThingSpeak Field 3 sekitar 98%
  - ThingSpeak Field 4 = 1

## Field ThingSpeak

| Field | Keterangan |
|---|---|
| Field 1 | Nilai sensor sampah |
| Field 2 | Status sampah: 1 = organik, 2 = anorganik, 3 = tong penuh |
| Field 3 | Kapasitas tong organik |
| Field 4 | Status alarm: 0 = aman, 1 = aktif |

## Catatan ThingSpeak

Masukkan Write API Key ThingSpeak pada file `src/main.cpp` di bagian:

```cpp
String apiKey = "ISI_WRITE_API_KEY_THINGSPEAK";