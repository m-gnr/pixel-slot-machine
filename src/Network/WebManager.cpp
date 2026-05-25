#include "WebManager.h"
#include "../../config/WebConfig.h"

WebManager::WebManager() 
  : _server(80), _textReceived(false), _musicCommandReceived(false), 
    _settingsChanged(false), _volume(100), _probRed(33), _probGreen(33), _probBlue(34) {}

void WebManager::init() {
    Serial.println("WiFi'a baglaniliyor: " + String(WIFI_SSID));
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempts = 0;
    // Sadece 10 saniye (20 x 500ms) bağlanmayı dene, bağlanamazsa pes et!
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi Baglandi!");
        Serial.print("TELEFONDAN SU ADRESE GIRIN: http://");
        Serial.println(WiFi.localIP());

        _server.on("/", HTTP_GET, [this]() { handleRoot(); });
        _server.on("/api/text", HTTP_GET, [this]() { handleText(); });
        _server.on("/api/command", HTTP_GET, [this]() { handleCommand(); });
        _server.on("/api/settings", HTTP_GET, [this]() { handleSettings(); });

        _server.begin();
        Serial.println("Web Sunucusu baslatildi.");
    } else {
        Serial.println("\nWi-Fi Baglantisi Basarisiz! Slot Makinesi CEVRIMDISI (Offline) modda basliyor.");
        // Sunucuyu başlatmıyoruz, cihaz normal bir konsol gibi çalışmaya devam edecek.
    }
}

void WebManager::update() {
    _server.handleClient();
}

void WebManager::handleRoot() { _server.send(200, "text/html", index_html); }

void WebManager::handleText() {
    if (_server.hasArg("msg")) {
        _receivedText = _server.arg("msg");
        _textReceived = true;
    }
    _server.send(200, "text/plain", "OK");
}

void WebManager::handleCommand() {
    if (_server.hasArg("type") && _server.hasArg("action") && _server.arg("type") == "music") {
        _musicAction = _server.arg("action");
        _musicCommandReceived = true;
    }
    _server.send(200, "text/plain", "OK");
}

void WebManager::handleSettings() {
    if (_server.hasArg("vol")) _volume = _server.arg("vol").toInt();
    if (_server.hasArg("red")) _probRed = _server.arg("red").toInt();
    if (_server.hasArg("green")) _probGreen = _server.arg("green").toInt();
    if (_server.hasArg("blue")) _probBlue = _server.arg("blue").toInt();

    _settingsChanged = true;
    _server.send(200, "text/plain", "Ayarlar Guncellendi");
}

bool WebManager::hasNewText() const { return _textReceived; }
String WebManager::getNewText() { _textReceived = false; return _receivedText; }

bool WebManager::hasNewMusic() const { return _musicCommandReceived; }
String WebManager::getMusicCommand() { _musicCommandReceived = false; return _musicAction; }

bool WebManager::hasSettingsChanged() { 
    if (_settingsChanged) {
        _settingsChanged = false;  // Burada sıfırla
        return true;
    }
    return false;
}

uint8_t WebManager::getVolume() const { return _volume; }
int WebManager::getProbRed() const { return _probRed; }
int WebManager::getProbGreen() const { return _probGreen; }
int WebManager::getProbBlue() const { return _probBlue; }
