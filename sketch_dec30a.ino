const int pinPIR = 2;       // Pin Signal PIR
const int pinButton = 3;    // Pin Push Button
const int pinRelay = 4;     // Pin Relay (via Transistor)
const int pinBuzzer = 5;    // Pin Positif Buzzer
const int pinLEDHijau = 6;  // Pin LED Hijau
const int pinLEDMerah = 7;  // Pin LED Merah

bool sistemAktif = false;  // Awalnya mode keamanan mati (standby)
bool alarmBunyi = false;   // Status alarm terkunci


unsigned long waktuSebelumnya = 0;
const unsigned long intervalBuzzer = 250;  // 250 ms = 0.25 detik (lebih cepat seperti alarm)
bool statusBuzzer = false;

void setup() {
  pinMode(pinPIR, INPUT);
  pinMode(pinButton, INPUT_PULLUP);
  pinMode(pinRelay, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinLEDHijau, OUTPUT);
  pinMode(pinLEDMerah, OUTPUT);

  digitalWrite(pinRelay, LOW);
  Serial.begin(9600);
  Serial.println("=== SISTEM KEAMANAN SIAP ===");
  Serial.println("Ketik '1' -> AKTIFKAN | Ketik '0' -> MATIKAN/RESET");
}

void loop() {
  // 1. Cek perintah jarak jauh dari Serial Monitor (Simulasi Bluetooth HP)
  if (Serial.available() > 0) {
    char perintah = Serial.read();
    if (perintah == '1') {
      sistemAktif = true;
      alarmBunyi = false;
      statusBuzzer = false;
      Serial.println(">> [HP] MODE KEAMANAN: AKTIF (Siaga)");
    } else if (perintah == '0') {
      sistemAktif = false;
      alarmBunyi = false;
      statusBuzzer = false;
      Serial.println(">> [HP] MODE KEAMANAN: NONAKTIF (Standby/Reset)");
    }
  }

  // 2. Cek Push Button fisik (Manual override)
  if (digitalRead(pinButton) == LOW) {
    sistemAktif = !sistemAktif;
    alarmBunyi = false;
    statusBuzzer = false;
    if (sistemAktif) {
      Serial.println(">> [TOMBOL] MODE KEAMANAN: AKTIF (Siaga)");
    } else {
      Serial.println(">> [TOMBOL] MODE KEAMANAN: NONAKTIF (Standby/Reset)");
    }
    delay(400);  // Debounce tombol
  }

  // 3. Logika saat Mode Keamanan AKTIF
  if (sistemAktif) {
    digitalWrite(pinLEDHijau, LOW);  // Hijau mati

    if (digitalRead(pinPIR) == HIGH && !alarmBunyi) {
      alarmBunyi = true;  // Kunci alarm menyala terus
      waktuSebelumnya = millis();
      statusBuzzer = true;
      tone(pinBuzzer, 10);  // Nada lebih tinggi (2000 Hz) biar lebih nyaring
      Serial.println("BAHAYA! ADA PENYUSUP! Kirim '0' atau tekan tombol untuk reset.");
    }

    if (alarmBunyi) {
      digitalWrite(pinLEDMerah, HIGH);  // LED merah nyala terus
      digitalWrite(pinRelay, HIGH);     // Relay nyala terus

      
      if (millis() - waktuSebelumnya >= intervalBuzzer) {
        waktuSebelumnya = millis();
        statusBuzzer = !statusBuzzer;

        if (statusBuzzer) {
          tone(pinBuzzer, 2000);  // Bunyi "tiit"
        } else {
          noTone(pinBuzzer);  // Jeda singkat
        }
      }
    } else {
      digitalWrite(pinLEDMerah, LOW);
      digitalWrite(pinRelay, LOW);
      noTone(pinBuzzer);
    }
  }
  // 4. Logika saat Mode Keamanan NONAKTIF (Standby)
  else {
    digitalWrite(pinLEDHijau, HIGH);  // Hijau nyala (aman)
    digitalWrite(pinLEDMerah, LOW);
    digitalWrite(pinRelay, LOW);
    noTone(pinBuzzer);
  }
}