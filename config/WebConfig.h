#ifndef WEB_CONFIG_H
#define WEB_CONFIG_H

#define WIFI_SSID "0xED"
#define WIFI_PASSWORD "1q2w3e4r"

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="tr">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Slot Machine Gelişmiş Kontrol Paneli</title>
  <style>
    body { font-family: 'Segoe UI', Arial, sans-serif; background-color: #121212; color: #ffffff; text-align: center; padding: 15px; margin: 0; }
    h1 { color: #f39c12; font-size: 24px; margin-bottom: 20px; }
    .card { background: #1e1e1e; padding: 15px; border-radius: 10px; margin-bottom: 15px; box-shadow: 0 4px 6px rgba(0,0,0,0.3); text-align: left; }
    .card h3 { margin-top: 0; color: #3498db; border-bottom: 1px solid #333; padding-bottom: 5px; }
    .row { display: flex; justify-content: space-between; align-items: center; margin-bottom: 12px; }
    label { font-size: 14px; width: 40%; }
    input[type="range"] { width: 55%; accent-color: #f39c12; }
    input[type="text"] { width: 75%; padding: 8px; font-size: 14px; border: none; border-radius: 5px; background: #2d2d2d; color: white; }
    button { background: #2ecc71; color: white; border: none; padding: 10px 15px; font-size: 14px; border-radius: 5px; cursor: pointer; width: 20%; }
    .btn-music { background: #9b59b6; width: 100%; padding: 10px; margin: 4px 0; border-radius: 5px; color: white; border: none; font-size: 14px;}
    .value-span { font-weight: bold; color: #f39c12; min-width: 35px; text-align: right; display: inline-block; }
  </style>
</head>
<body>
  <h1>Konsol Gelişmiş Ayarlar</h1>

  <div class="card">
    <h3>🔊 Donanım Ses Ayarı</h3>
    <div class="row">
      <label for="volume">Buzzer Ses Seviyesi:</label>
      <input type="range" id="volume" min="0" max="100" value="100" onchange="updateSettings()">
      <span id="volVal" class="value-span">100%</span>
    </div>
  </div>

  <div class="card">
    <h3>📊 Renk Olasılık Ağırlıkları</h3>
    <p style="font-size: 11px; color: #aaa; margin-top:-5px;">Değerleri artırarak gelme şansını %40-%50 seviyelerine çıkarabilirsiniz.</p>
    <div class="row">
      <label for="probRed">Kırmızı Olasılığı:</label>
      <input type="range" id="probRed" min="1" max="100" value="33" onchange="updateSettings()">
      <span id="redVal" class="value-span">33</span>
    </div>
    <div class="row">
      <label for="probGreen">Yeşil Olasılığı:</label>
      <input type="range" id="probGreen" min="1" max="100" value="33" onchange="updateSettings()">
      <span id="greenVal" class="value-span">33</span>
    </div>
    <div class="row">
      <label for="probBlue">Mavi Olasılığı:</label>
      <input type="range" id="probBlue" min="1" max="100" value="34" onchange="updateSettings()">
      <span id="blueVal" class="value-span">34</span>
    </div>
  </div>

  <div class="card">
    <h3>💬 Matrix Kayan Yazı</h3>
    <div style="display: flex; justify-content: space-between;">
      <input type="text" id="msgText" placeholder="Ekranda görünecek metin..." maxlength="20">
      <button onclick="sendText()">Yaz</button>
    </div>
  </div>

  <div class="card">
    <h3>🎵 Melodi Tetikleyicileri</h3>
    <button class="btn-music" onclick="sendMusic('spin')">Oyun İçi Müziği Döndür</button>
    <button class="btn-music" onclick="sendMusic('win')">Kazanma Fanfarı Çal</button>
    <button class="btn-music" onclick="sendMusic('lose')">Kaybetme Melodisi Çal</button>
  </div>

  <script>
    function updateSettings() {
      var vol = document.getElementById("volume").value;
      var red = document.getElementById("probRed").value;
      var green = document.getElementById("probGreen").value;
      var blue = document.getElementById("probBlue").value;

      document.getElementById("volVal").innerText = vol + "%";
      document.getElementById("redVal").innerText = red;
      document.getElementById("greenVal").innerText = green;
      document.getElementById("blueVal").innerText = blue;

      fetch('/api/settings?vol=' + vol + '&red=' + red + '&green=' + green + '&blue=' + blue);
    }

    function sendText() {
      var text = document.getElementById("msgText").value;
      if(text.length > 0) {
        fetch('/api/text?msg=' + encodeURIComponent(text));
        document.getElementById("msgText").value = '';
      }
    }

    function sendMusic(action) {
      fetch('/api/command?type=music&action=' + action);
    }
  </script>
</body>
</html>
)rawliteral";

#endif
