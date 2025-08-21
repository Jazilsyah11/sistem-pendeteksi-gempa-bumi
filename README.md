🚨 Sistem Peringatan Dini Gempa dengan ESP8266 & Telegram

Proyek ini adalah sistem pendeteksi getaran (gempa) berbasis ESP8266 yang dapat mengirimkan notifikasi otomatis ke Telegram jika terdeteksi getaran melebihi ambang batas.
Selain itu, buzzer dan LED digunakan sebagai alarm lokal.

✨ Fitur

📡 Koneksi WiFi otomatis dengan mekanisme reconnect

🔔 Alarm lokal menggunakan buzzer + LED

📲 Notifikasi real-time via Telegram Bot

⚡ Interrupt-based vibration sensor (respon cepat, hemat daya)

🔄 Retry system untuk memastikan pesan terkirim (max 3x percobaan)

⏱️ Debounce & windowing agar deteksi lebih akurat

🛠️ Hardware yang Dibutuhkan

ESP8266 (NodeMCU / Wemos D1 Mini)

Sensor getar (Vibration Sensor SW-420 / sejenis)

Buzzer

LED + resistor

Kabel jumper


| Komponen     | Pin ESP8266 |
| ------------ | ----------- |
| Sensor Getar | D2 (GPIO4)  |
| Buzzer       | D5 (GPIO14) |
| LED          | D4 (GPIO2)  |


⚙️ Konfigurasi

Edit bagian berikut di kode sesuai kebutuhan Anda:

// ==== KONFIGURASI WiFi ====
const char* ssid     = "ujianakhir";      
const char* password = "HURUFKECILSEMUA"; 

// ==== KONFIGURASI TELEGRAM ====
String botToken = "YOUR_BOT_TOKEN"; // Token dari BotFather
String chatID   = "YOUR_CHAT_ID";   // Chat ID Telegram Anda

🔑 Catatan:

Buat bot baru melalui BotFather di Telegram untuk mendapatkan botToken

Cari chatID Anda dengan bot @userinfobot atau melalui log pesan bot Anda

🚀 Cara Menggunakan

Clone repository ini:
git clone https://github.com/username/repo-esp8266-gempa.git

Buka proyek di Arduino IDE atau PlatformIO

Install library:
ESP8266WiFi

ESP8266HTTPClient

WiFiClientSecure

Upload kode ke board ESP8266

Buka Serial Monitor → pastikan WiFi tersambung

Uji getaran → Anda akan menerima notifikasi di Telegram

📸 Demo (contoh pesan Telegram)
⚠️ PERINGATAN GEMPA!
Getaran terdeteksi. Segera waspada dan cari tempat aman.

📄 Lisensi
Proyek ini dirilis dengan lisensi MIT – silakan digunakan, dimodifikasi, dan dikembangkan lebih lanjut.
