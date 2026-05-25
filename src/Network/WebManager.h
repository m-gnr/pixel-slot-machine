#ifndef WEB_MANAGER_H
#define WEB_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

class WebManager {
public:
    WebManager();
    void init();
    void update();

    bool hasNewText() const;
    String getNewText();

    bool hasNewMusic() const;
    String getMusicCommand();

    // YENİ: Ayarların değişip değişmediğini kontrol eden fonksiyonlar
    bool hasSettingsChanged();
    uint8_t getVolume() const;
    int getProbRed() const;
    int getProbGreen() const;
    int getProbBlue() const;

private:
    WebServer _server;
    
    bool _textReceived;
    String _receivedText;

    bool _musicCommandReceived;
    String _musicAction;

    // YENİ: Parametre değişkenleri
    mutable bool _settingsChanged;
    uint8_t _volume;
    int _probRed;
    int _probGreen;
    int _probBlue;

    void handleRoot();
    void handleText();
    void handleCommand();
    void handleSettings(); // YENİ: Ayar yönlendiricisi
};

#endif
