<div align="center">

# ♻️ Smart Organic Waste Bin IoT

### Tempat Sampah Organik Pintar Berbasis IoT  
### Menggunakan ESP32, Wokwi, PlatformIO, dan ThingSpeak

<br>

![ESP32](https://img.shields.io/badge/Board-ESP32-blue)
![PlatformIO](https://img.shields.io/badge/IDE-PlatformIO-orange)
![Wokwi](https://img.shields.io/badge/Simulator-Wokwi-purple)
![ThingSpeak](https://img.shields.io/badge/Cloud-ThingSpeak-green)
![Status](https://img.shields.io/badge/Status-Berhasil-brightgreen)

<br>

**Smart Organic Waste Bin** adalah simulator tempat sampah organik pintar yang hanya menerima sampah organik, menolak sampah anorganik, mendeteksi kondisi tong penuh, dan mengirim data monitoring ke ThingSpeak secara real-time.

</div>

---

## 📌 Deskripsi Project

Project ini dibuat sebagai simulasi sistem **Smart Organic Waste Bin** berbasis **Internet of Things**.

Sistem ini dirancang untuk:

- Menerima sampah organik
- Menolak sampah anorganik
- Memberikan peringatan menggunakan LED merah dan buzzer
- Membuka tutup tong menggunakan servo
- Memantau kapasitas tong menggunakan sensor ultrasonic
- Mengirim data monitoring ke dashboard ThingSpeak

Pada simulator Wokwi, proses pendeteksian jenis sampah disimulasikan menggunakan **potentiometer**.

| Nilai Potentiometer | Kategori | Aksi Sistem |
|---:|---|---|
| ≥ 50% | Organik | Servo terbuka, LED hijau menyala |
| < 50% | Anorganik | Servo tertutup, LED merah dan buzzer aktif |
| Kapasitas ≥ 80% | Tong penuh | Servo tertutup, LED merah dan buzzer aktif |

---

## ✨ Fitur Utama

✅ Deteksi sampah organik dan anorganik secara simulasi  
✅ Servo otomatis membuka saat sampah organik diterima  
✅ LED merah dan buzzer aktif saat sampah anorganik ditolak  
✅ Sensor ultrasonic membaca kapasitas tong organik  
✅ Alarm aktif saat tong mencapai kapasitas penuh  
✅ Data monitoring dikirim ke ThingSpeak  
✅ Dashboard ThingSpeak menampilkan data dalam bentuk grafik  

---

## 🧰 Teknologi yang Digunakan

| Teknologi | Fungsi |
|---|---|
| **ESP32** | Mikrokontroler utama |
| **Wokwi** | Simulator rangkaian IoT |
| **PlatformIO** | Build dan compile program |
| **ThingSpeak** | Dashboard monitoring cloud |
| **Arduino Framework** | Framework pemrograman ESP32 |
| **Visual Studio Code** | Editor project |

---

## 🔌 Komponen Simulator

| No | Komponen | Fungsi |
|---:|---|---|
| 1 | ESP32 DevKit | Mikrokontroler utama |
| 2 | Potentiometer | Simulasi sensor jenis sampah |
| 3 | HC-SR04 Ultrasonic Sensor | Mengukur kapasitas tong organik |
| 4 | Servo Motor | Membuka dan menutup tutup tong |
| 5 | LED Hijau | Indikator sampah organik diterima |
| 6 | LED Merah | Indikator sampah ditolak atau tong penuh |
| 7 | Buzzer | Alarm peringatan |
| 8 | ThingSpeak | Monitoring data berbasis cloud |

---

## 🗂️ Struktur Project

```text
smart-organic-waste-bin-iot/
├── src/
│   └── main.cpp
├── diagram.json
├── platformio.ini
├── wokwi.toml
├── README.md
└── .gitignore
```

---

## ⚙️ Konfigurasi Pin ESP32

| Komponen | Pin Komponen | Pin ESP32 |
|---|---|---|
| Potentiometer | SIG | GPIO 34 |
| HC-SR04 | TRIG | GPIO 18 |
| HC-SR04 | ECHO | GPIO 19 |
| Servo Motor | PWM | GPIO 13 |
| LED Merah | Anoda | GPIO 2 |
| LED Hijau | Anoda | GPIO 27 |
| Buzzer | Positif | GPIO 4 |

---

## 📊 Dashboard ThingSpeak

Dashboard monitoring project dapat dilihat melalui link berikut:

🔗 **[Dashboard ThingSpeak Smart Organic Waste Bin](https://thingspeak.mathworks.com/channels/3385844)**

Atau akses langsung:

```text
https://thingspeak.mathworks.com/channels/3385844
```

Dashboard ThingSpeak menampilkan empat field monitoring:

| Field | Data | Keterangan |
|---|---|---|
| Field 1 | Nilai Sensor Sampah | Nilai potentiometer dalam persen |
| Field 2 | Status Sampah | 1 = organik, 2 = anorganik, 3 = penuh |
| Field 3 | Kapasitas Tong Organik | Persentase kapasitas tong |
| Field 4 | Status Alarm | 0 = aman, 1 = aktif |

---

## 🚀 Cara Menjalankan Project

### 1. Clone Repository

```bash
git clone https://github.com/kevinazzaky/smart-organic-waste.git
```

Masuk ke folder project:

```bash
cd smart-organic-waste-bin-iot
```

---

### 2. Buka di Visual Studio Code

Buka folder project menggunakan **Visual Studio Code**.

Pastikan extension berikut sudah terpasang:

- PlatformIO IDE
- Wokwi for VS Code

---

### 3. Build Program

Buka menu PlatformIO, lalu jalankan:

```text
PlatformIO > esp32dev > General > Build
```

Tunggu sampai muncul status:

```text
SUCCESS
```

---

### 4. Jalankan Simulator Wokwi

Setelah build berhasil:

1. Buka file `diagram.json`
2. Klik tombol **Play** pada Wokwi
3. Simulator akan menjalankan rangkaian ESP32, sensor, servo, LED, dan buzzer

---

## 🔑 Konfigurasi ThingSpeak

Project ini mengirimkan data ke ThingSpeak menggunakan **Write API Key**.

Buka file:

```text
src/main.cpp
```

Cari bagian berikut:

```cpp
String apiKey = "ISI_WRITE_API_KEY_THINGSPEAK";
```

Ganti dengan Write API Key dari channel ThingSpeak.

Contoh:

```cpp
String apiKey = "XXXXXXXXXXXXXXX";
```

> ⚠️ Jangan membagikan Write API Key secara publik apabila repository bersifat public.

---

## 🧪 Skenario Pengujian

### ✅ Pengujian 1 — Sampah Organik Diterima

**Langkah:**

1. Putar potentiometer ke kanan atau nilai tinggi
2. Pastikan kapasitas tong belum penuh
3. Jalankan simulator

**Hasil yang diharapkan:**

| Komponen | Kondisi |
|---|---|
| Servo | Terbuka |
| LED Hijau | Menyala |
| LED Merah | Mati |
| Buzzer | Mati |
| ThingSpeak Field 2 | 1 |
| ThingSpeak Field 4 | 0 |

```text
Status Sampah = 1
Artinya sampah organik diterima.
```

---

### 🚫 Pengujian 2 — Sampah Anorganik Ditolak

**Langkah:**

1. Putar potentiometer ke kiri atau nilai rendah
2. Pastikan kapasitas tong belum penuh
3. Jalankan simulator

**Hasil yang diharapkan:**

| Komponen | Kondisi |
|---|---|
| Servo | Tertutup |
| LED Hijau | Mati |
| LED Merah | Menyala |
| Buzzer | Berbunyi |
| ThingSpeak Field 2 | 2 |
| ThingSpeak Field 4 | 1 |

```text
Status Sampah = 2
Artinya sampah anorganik ditolak.
```

---

### 🚨 Pengujian 3 — Tong Organik Penuh

**Langkah:**

1. Klik sensor ultrasonic HC-SR04 pada simulator
2. Atur distance menjadi `2 cm`
3. Jalankan simulator

**Hasil yang diharapkan:**

| Komponen | Kondisi |
|---|---|
| Servo | Tertutup |
| LED Hijau | Mati |
| LED Merah | Menyala |
| Buzzer | Berbunyi |
| ThingSpeak Field 2 | 3 |
| ThingSpeak Field 3 | Sekitar 98% |
| ThingSpeak Field 4 | 1 |

```text
Status Sampah = 3
Artinya tong organik penuh.
```

---

## 🧠 Logika Sistem

Sistem bekerja berdasarkan dua input utama:

### 1. Potentiometer

Potentiometer digunakan sebagai simulasi sensor jenis sampah.

| Nilai Sensor | Kategori |
|---:|---|
| ≥ 50% | Organik |
| < 50% | Anorganik |

### 2. Sensor Ultrasonic HC-SR04

Sensor ultrasonic digunakan untuk membaca kapasitas tong.

Semakin kecil jarak sensor, semakin penuh kondisi tong.

Rumus kapasitas tong:

```text
Kapasitas Tong = ((Tinggi Tong - Jarak Sensor) / Tinggi Tong) × 100%
```

Contoh interpretasi:

| Distance Ultrasonic | Kapasitas Tong | Kondisi |
|---:|---:|---|
| 100 cm | 0% | Kosong |
| 50 cm | 50% | Setengah penuh |
| 20 cm | 80% | Penuh |
| 2 cm | 98% | Sangat penuh |

---

## 📈 Hasil Pengujian

| No | Skenario | Kondisi Input | Output Simulator | Data ThingSpeak | Hasil |
|---:|---|---|---|---|---|
| 1 | Sampah organik diterima | Sensor sekitar 80%, kapasitas sekitar 19% | Servo terbuka, LED hijau menyala, buzzer mati | Field 1 = 80, Field 2 = 1, Field 3 = 19%, Field 4 = 0 | Berhasil |
| 2 | Sampah anorganik ditolak | Sensor sekitar 15–16%, kapasitas sekitar 1% | Servo tertutup, LED merah menyala, buzzer berbunyi | Field 1 = 15–16, Field 2 = 2, Field 3 = 1%, Field 4 = 1 | Berhasil |
| 3 | Tong organik penuh | Distance = 2 cm, kapasitas sekitar 98% | Servo tertutup, LED merah menyala, buzzer berbunyi | Field 1 = 100, Field 2 = 3, Field 3 = 98%, Field 4 = 1 | Berhasil |

---

## 🎯 Status Sistem

| Kondisi | Status Sampah | Servo | LED Hijau | LED Merah | Buzzer | Alarm |
|---|---:|---|---|---|---|---:|
| Sampah organik | 1 | Terbuka | ON | OFF | OFF | 0 |
| Sampah anorganik | 2 | Tertutup | OFF | ON | ON | 1 |
| Tong penuh | 3 | Tertutup | OFF | ON | ON | 1 |

---

## ⚠️ Catatan Penting

Pada simulator Wokwi, sistem belum benar-benar mengenali bentuk fisik sampah. Pendeteksian jenis sampah masih disimulasikan menggunakan potentiometer.

Pada implementasi nyata, sensor simulasi dapat diganti dengan:

- Sensor kelembapan
- Sensor warna
- Sensor proximity
- Kamera
- Machine learning untuk klasifikasi sampah

---

## 🔮 Pengembangan Selanjutnya

Beberapa pengembangan yang dapat dilakukan:

- Menggunakan sensor kelembapan asli untuk mendeteksi sampah organik
- Menambahkan kamera untuk klasifikasi sampah
- Menggunakan machine learning agar sistem lebih akurat
- Menambahkan notifikasi Telegram atau WhatsApp
- Membuat prototipe fisik
- Mengembangkan sistem menjadi tempat sampah multi-kategori

---

## 👨‍💻 Author

**Renald Kevin Azzaky**  
Program Studi Teknologi Informasi  
Fakultas Teknik dan Informatika  
Universitas Pendidikan Nasional  

---

## 📄 Lisensi

Project ini dibuat untuk keperluan UTS mata kuliah **Internet of Things**.

---

<div align="center">

### ♻️ Smart Organic Waste Bin IoT  
### Small simulation, big impact for cleaner waste management.

</div>
