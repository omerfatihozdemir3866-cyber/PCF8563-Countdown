# PCF8563Countdown

[English](README.md) · [Üretici belgesi](https://www.nxp.com/docs/en/data-sheet/PCF8563.pdf) · [Örnek kod](examples/QuickStart/QuickStart.ino)

Donanım sayacını 1 µs ile 255 dakika arasındaki istekler için planlar. Süre tam sayıda tik olacak şekilde yukarı yuvarlanır. İlk örnek mevcut sayaç ayarını değiştirir. Tekrarlanan olaylar tek bayrakta birleşebilir. Alarm bayrağı korunur.

**Deneysel 0.1.0.** Yazmaçlar yazılımla taklit edildi. Fiziksel PCF8563 testi henüz yapılmadı.

## Kurulum ve kullanım

1. Arduino IDE'de ESP32 kart paketinin 3.x sürümünü kullan. [ZIP dosyasını](https://github.com/omerfatihozdemir3866-cyber/PCF8563-Countdown/archive/refs/tags/v0.1.0.zip) indir ve Taslak → Kütüphane Ekle → .ZIP Kütüphanesi Ekle adımlarını izle.
2. PCF8563 modelini kart üzerindeki işaretten doğrula. Tek başına 0x51 adresi yeterli değildir. SDA, SCL, ortak GND, güç ve sinyal seviyelerini modülün belgesine göre kontrol et. ESP32 sinyal uçlarına doğrudan 5 V bağlama.
3. QuickStart örneğini aç. Seri monitörde 115200 baud seç. Dönüş değerlerini kontrol et.

NTP ile saat eşitleme için aynı modülde [Universal RTC NTP Sync](https://github.com/omerfatihozdemir3866-cyber/Universal-RTC-NTP-Sync) kullanabilirsin. Bu kütüphane bağımsız çalışır.
