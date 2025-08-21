#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>

// ==== KONFIGURASI WiFi ====
const char* ssid     = "ujianakhir";      // Ganti dengan SSID WiFi
const char* password = "HURUFKECILSEMUA"; // Ganti dengan password WiFi

// ==== KONFIGURASI TELEGRAM ====
String botToken = "7640498809:AAHWnE7EiC5ft22QHI1olclDGyI88K8JgSM"; // Token dari BotFather
String chatID   = "8435258268"; // Chat ID Anda

// ==== PIN SETTING ====
const uint8_t PIN_VIB  = 4;   // GPIO4 (D2)
const uint8_t PIN_BUZZ = 14;  // GPIO14 (D5)
const uint8_t PIN_LED  = 2;   // GPIO2 (D4)

// ==== PARAMETER DETEKSI ====
volatile unsigned int vibCount = 0;
unsigned long windowStart = 0;
volatile unsigned long lastVibMillis = 0;
const unsigned long WINDOW_MS = 2000; // 2 detik hitung getaran
const unsigned int  THRESHOLD = 3;    // Ambang getaran
const unsigned long ALARM_DURATION_MS = 8000;
const unsigned long DEBOUNCE_MS = 50;

bool alarmOn = false;
unsigned long alarmStart = 0;

// ===== ISR untuk sensor getar =====
void IRAM_ATTR vibISR() {
  unsigned long now = millis();
  if (now - lastVibMillis > DEBOUNCE_MS) {
    vibCount++;
    lastVibMillis = now;
  }
}

void setup() {
  Serial.begin(115200);
  delay(50);

  pinMode(PIN_VIB, INPUT);
  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  digitalWrite(PIN_BUZZ, LOW);
  digitalWrite(PIN_LED, HIGH);

  attachInterrupt(digitalPinToInterrupt(PIN_VIB), vibISR, RISING);

  // Koneksi WiFi
  Serial.printf("Menghubungkan ke WiFi: %s\n", ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  windowStart = millis();
}

void loop() {
  unsigned long now = millis();

  if (now - windowStart >= WINDOW_MS) {
    unsigned int countSnapshot;
    noInterrupts();
    countSnapshot = vibCount;
    vibCount = 0;
    interrupts();

    Serial.printf("vibCount=%u\n", countSnapshot);

    // Kirim ke Telegram hanya jika ada getaran
    if (countSnapshot > 0) {
      sendTelegram("vibCount = " + String(countSnapshot));
    }

    // Jika melewati threshold → alarm
    if (countSnapshot >= THRESHOLD) {
      triggerAlarm();
    }

    windowStart = now;
  }

  if (alarmOn && (now - alarmStart >= ALARM_DURATION_MS)) {
    stopAlarm();
  }
}

// ==== Fungsi Aktifkan Alarm ====
void triggerAlarm() {
  if (!alarmOn) {
    alarmOn = true;
    alarmStart = millis();
    digitalWrite(PIN_BUZZ, HIGH);
    digitalWrite(PIN_LED, LOW);
    Serial.println("!! GEMPA TERDETEKSI - ALARM ON !!");
    sendTelegram("⚠️ *PERINGATAN GEMPA!* Getaran terdeteksi. Segera waspada dan cari tempat aman.");
  } else {
    alarmStart = millis();
  }
}

// ==== Fungsi Matikan Alarm ====
void stopAlarm() {
  alarmOn = false;
  digitalWrite(PIN_BUZZ, LOW);
  digitalWrite(PIN_LED, HIGH);
  Serial.println("Alarm OFF");
}

// ==== Fungsi Kirim Telegram dengan retry ====
void sendTelegram(String message) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi terputus, mencoba sambung ulang...");
    reconnectWiFi();
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Gagal kirim, WiFi belum tersambung.");
      return;
    }
  }

  WiFiClientSecure client;
  client.setInsecure(); // Lewati verifikasi sertifikat

  HTTPClient http;
  String encodedMsg = urlencode(message);
  String url = "https://api.telegram.org/bot" + botToken +
               "/sendMessage?chat_id=" + chatID +
               "&text=" + encodedMsg +
               "&parse_mode=Markdown";

  bool success = false;
  for (int i = 0; i < 3; i++) { // Coba kirim max 3 kali
    Serial.println("Kirim ke Telegram (percobaan " + String(i+1) + "): " + url);
    if (http.begin(client, url)) {
      int httpCode = http.GET();
      if (httpCode == HTTP_CODE_OK) {
        Serial.println("Pesan berhasil dikirim!");
        success = true;
        http.end();
        break;
      } else {
        Serial.printf("Gagal kirim (HTTP %d): %s\n", httpCode, http.errorToString(httpCode).c_str());
      }
      http.end();
    } else {
      Serial.println("Gagal memulai koneksi HTTP.");
    }
    delay(1000); // Tunggu sebelum retry
  }

  if (!success) {
    Serial.println("❌ Gagal kirim setelah 3 percobaan.");
  }
}

// ==== Fungsi untuk reconnect WiFi ====
void reconnectWiFi() {
  WiFi.disconnect();
  WiFi.begin(ssid, password);
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? "\nWiFi tersambung ulang" : "\nGagal sambung WiFi");
}

// ==== Fungsi untuk encode URL ====
String urlencode(String str) {
  String encodedString = "";
  char c;
  char code0;
  char code1;
  for (int i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (isalnum(c)) {
      encodedString += c;
    } else {
      encodedString += '%';
      code0 = (c >> 4) & 0xF;
      code1 = c & 0xF;
      encodedString += char(code0 + (code0 < 10 ? '0' : 'A' - 10));
      encodedString += char(code1 + (code1 < 10 ? '0' : 'A' - 10));
    }
  }
  return encodedString;
}
