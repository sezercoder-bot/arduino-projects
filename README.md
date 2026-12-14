# Arduino Projects · Uno R3

[MIT License](LICENSE) · Türkçe / English

Dört bağımsız örneği Arduino IDE ile ayrı ayrı aç. Kart olarak Arduino Uno seç. İlk üç örnekte ortak giriş için 10 kΩ potansiyometrenin uçlarını 5V ve GND’ye, orta ucunu A0’a bağla. Bağlantıları kartın enerjisi kesikken yap.

Open each sketch independently for the Arduino Uno. For the first three examples, with power disconnected, connect a 10 kΩ potentiometer across 5V and GND with the wiper on A0.

| Örnek / Sketch | Bağlantı ve çıktı / Wiring and result |
| --- | --- |
| [SensorSerial](SensorSerial/SensorSerial.ino) | 9600 baud · 16 ölçüm ortalaması / mean of 16 samples, CSV |
| [LcdMeter](LcdMeter/LcdMeter.ino) | 16×2 HD44780 + PCF8574, 5V, GND, SDA A4, SCL A5 · raw ADC 0–1023 |
| [PwmPreview](PwmPreview/PwmPreview.ino) | D9 → 330 Ω → LED anode, cathode → GND · brightness 0–255 |

LCD örneği standart Wire kütüphanesini kullanır. Modülün varsayılan adresi `0x27`. Farklı bir adres varsa `address` sabitini değiştir. Pin sırası kaynak dosyanın başında verilmiştir.

The PWM sketch previews a duty signal on an LED. A motor requires its own compatible driver and power supply. The LCD uses the built-in Wire library and the backpack mapping in the sketch.

```sh
arduino-cli compile --fqbn arduino:avr:uno SensorSerial
arduino-cli compile --fqbn arduino:avr:uno LcdMeter
arduino-cli compile --fqbn arduino:avr:uno PwmPreview
```

## Kayıt analizi / Recording analysis

Seri monitörün zaman damgası ekleme seçeneğini kapat. `ms,adc` başlığıyla başlayan bir oturumu CSV olarak kaydet. Kart sıfırlandığında veya `millis()` başa döndüğünde yeni dosya başlat.

Save one uninterrupted SensorSerial session with the header and no extra timestamps. Use Python 3.10+ to calculate the elapsed milliseconds, sample count, range and arithmetic mean in raw ADC units.

```sh
python3 summarize.py sample.csv
```

[Örnek veri / Synthetic sample](sample.csv) · 5 samples · 1008 ms · 0–1023 · mean 511.8

## Testler / Tests

```sh
python3 -m unittest -v
```

## Düğme sayacı / Button counter

[ButtonCounter](ButtonCounter/ButtonCounter.ino) için kartın gücünü kesip normalde açık düğmeyi D2 ve GND arasına bağla. Seri monitörü 9600 baud ile aç. Her basışta dahili LED durum değiştirir. Bu örnekte potansiyometre kullanılmaz.

The internal pull-up holds D2 high until the button closes. A 25 ms stable interval filters contact bounce. A held button counts once, and the loop stays responsive. The desktop test covers bounce, long holds, re-arming and clock wraparound.

~~~sh
arduino-cli compile --fqbn arduino:avr:uno ButtonCounter
g++ -std=c++11 -Wall -Wextra tests/button.cpp -o button-test
./button-test
~~~

The button log uses ms,presses. The existing ADC analyzer accepts only ms,adc recordings.

## AnalogAlarm · Uno

[AnalogAlarm](AnalogAlarm/AnalogAlarm.ino) A0 girişini 100 ms arayla okur. Sekiz örnek dolunca kartın LED’i ortalama 700 ve üstünde yanar, 620 ve altında söner. Aradaki değerlerde önceki durum korunur. 9600 baud seri çıktısı `summarize.py` ile uyumludur.

Try a 10 kΩ potentiometer between Uno 5V and GND with the wiper on A0. Turn it up, then slowly down. The gap between thresholds prevents flickering. The host test checks warmup, invalid samples, a single spike and both transitions without a board.

~~~sh
g++ -std=c++11 -Wall -Wextra tests/alarm.cpp -o /tmp/adc-test
/tmp/adc-test
~~~
