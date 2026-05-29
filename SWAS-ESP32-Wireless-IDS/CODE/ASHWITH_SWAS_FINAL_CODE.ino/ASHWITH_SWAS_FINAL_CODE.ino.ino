#include <WiFi.h>
#include <WiFiManager.h>
#include <esp_wifi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ───────── OLED ─────────
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ───────── PIN ─────────
#define BOOT_PIN 0

// ───────── IDS DATA ─────────
volatile uint32_t packetCount = 0;
volatile uint32_t deauthCount = 0;

String knownDevices[50];
int knownCount = 0;

String targetSSID = "";
String originalBSSID = "";

unsigned long lastTime = 0;

// ───────── ALERT SYSTEM ─────────
bool alertActive = false;
String alertMsg = "";
unsigned long alertTime = 0;

// ───────── SNIFFER ─────────
void sniffer(void* buf, wifi_promiscuous_pkt_type_t type) {

  packetCount++;

  wifi_promiscuous_pkt_t* pkt = (wifi_promiscuous_pkt_t*)buf;
  uint8_t* payload = pkt->payload;

  // Deauth detection
  if (type == WIFI_PKT_MGMT && payload[0] == 0xC0) {
    deauthCount++;
  }

  // Device detection (only your WiFi)
  if (type == WIFI_PKT_DATA) {

    char bssid[18];
    sprintf(bssid, "%02X:%02X:%02X:%02X:%02X:%02X",
            payload[4], payload[5], payload[6],
            payload[7], payload[8], payload[9]);

    if (String(bssid) != originalBSSID) return;

    char mac[18];
    sprintf(mac, "%02X:%02X:%02X:%02X:%02X:%02X",
            payload[10], payload[11], payload[12],
            payload[13], payload[14], payload[15]);

    String macStr = String(mac);

    for (int i = 0; i < knownCount; i++) {
      if (knownDevices[i] == macStr) return;
    }

    if (knownCount < 50) {
      knownDevices[knownCount++] = macStr;
    }

    Serial.println("NEW DEVICE:");
    Serial.println(macStr);

    if (!alertActive) {
      alertActive = true;
      alertMsg = "NEW DEVICE!";
      alertTime = millis();
    }
  }
}

// ───────── DISPLAY ─────────
void updateDisplay(uint32_t pkts, uint32_t deauths) {

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // 🔴 Continuous alerts
  if (deauths > 10) {
    display.setTextSize(2);
    display.setCursor(5, 20);
    display.println("DEAUTH!");
  }
  else if (pkts > 500) {
    display.setTextSize(2);
    display.setCursor(0, 20);
    display.println("TRAFFIC!");
  }

  // ⚠️ Temporary alerts
  else if (alertActive && millis() - alertTime < 3000) {
    display.setTextSize(2);
    display.setCursor(10, 20);
    display.println("ALERT!");

    display.setTextSize(1);
    display.setCursor(20, 45);
    display.println(alertMsg);
  }

  // 🟢 Normal screen
  else {
    alertActive = false;

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("SWAS IDS");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    display.setCursor(0, 15);
    display.print("SSID:");
    display.println(targetSSID.substring(0, 10));

    display.setCursor(0, 30);
    display.print("PKT:");
    display.println(pkts);

    display.setCursor(0, 45);
    display.print("DEAUTH:");
    display.println(deauths);
  }

  display.display();
}

// ───────── SETUP ─────────
void setup() {
  Serial.begin(115200);
  pinMode(BOOT_PIN, INPUT_PULLUP);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  display.clearDisplay();
  display.setCursor(10, 20);
  display.println("BOOTING...");
  display.display();
  delay(2000);

  WiFiManager wm;

  if (digitalRead(BOOT_PIN) == LOW) {
    WiFi.mode(WIFI_AP);
    wm.startConfigPortal("IDS-Setup");
    ESP.restart();
  }

  WiFi.mode(WIFI_STA);

  if (!wm.autoConnect()) {
    ESP.restart();
  }

  targetSSID = WiFi.SSID();
  originalBSSID = WiFi.BSSIDstr();

  Serial.println("CONNECTED:");
  Serial.println(targetSSID);

  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(sniffer);

  lastTime = millis();
}

// ───────── LOOP ─────────
void loop() {

  // Fake AP detection
 int n = WiFi.scanNetworks(false, true);  // blocking scan (better)

for (int i = 0; i < n; i++) {

  if (WiFi.SSID(i) == targetSSID) {

    String bssid = WiFi.BSSIDstr(i);

    // Debug print (IMPORTANT)
    Serial.print("SSID match: ");
    Serial.println(bssid);

    if (bssid != originalBSSID) {

      Serial.println("FAKE AP DETECTED!");

      alertActive = true;
      alertMsg = "FAKE AP!";
      alertTime = millis();
    }
  }
}
WiFi.scanDelete();
  // Every second
  if (millis() - lastTime >= 1000) {

    Serial.print("PKT/s: ");
    Serial.print(packetCount);
    Serial.print(" | DEAUTH: ");
    Serial.println(deauthCount);

    updateDisplay(packetCount, deauthCount);

    packetCount = 0;
    deauthCount = 0;
    lastTime = millis();
  }
}