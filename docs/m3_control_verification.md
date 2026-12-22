# M3 (Decision & Control) Doğrulama Dokümanı

Bu doküman, `control.h` ve `control.c` modüllerindeki histerezis pompa kontrolü (R4), alarm mantığı (R6) ve pompa başlatma sayacı (R7) kurallarının `sample_input.csv` çıktısı (`output.txt`) ile doğrulamasını içerir.

## 1. Kullanılan Sabitler (`common.h`)
- Pompa Açılma Eşiği (`PUMP_ON_PCT`): `<= 30.00%` (+ `EPS`) — adım **öncesi** seviye
- Pompa Kapanma Eşiği (`PUMP_OFF_PCT`): `>= 80.00%` (- `EPS`) — adım **öncesi** seviye
- Düşük Seviye Alarmı (`ALARM_LOW_PCT`): `< 10.00%` (- `EPS`) — adım **sonrası** seviye
- Yüksek Seviye Alarmı (`ALARM_HIGH_PCT`): `>= 95.00%` (- `EPS`) — adım **sonrası** seviye
- Kayan Nokta Toleransı (`EPS`): `0.0001`

## 2. Kritik Geçişlerin ve Alarmların Doğrulaması (`sample_input.csv`)

| Dakika | Önceki (%) | Önceki Pompa | Yeni Pompa (`choose_pump`) | `pump_started` | Sonraki (%) | Alarm (`choose_alarm`) | Açıklama |
|---:|---:|:---:|:---:|:---:|---:|:---:|:---|
| 0 | 50.00% | OFF | OFF | 0 | 40.00% | NONE | Histerezis bandında, OFF korunur |
| 20 | 30.00% | OFF | **ON** | **1** | 43.00% | NONE | `<= 30.00%`, 1. pompa başlatma |
| 50 | 79.00% | ON | ON | 0 | 99.00% | **HIGH** | `< 80.00%` olduğu için ON kalır; sonrası `>= 95.00%` |
| 60 | 99.00% | ON | **OFF** | 0 | 95.00% | **HIGH** | `>= 80.00%`, pompa kapanır; sonrası `>= 95.00%` |
| 70 | 95.00% | OFF | OFF | 0 | 92.00% | NONE | Sonrası `< 95.00%`, alarm biter |
| 140 | 29.00% | OFF | **ON** | **1** | 34.00% | NONE | `<= 30.00%`, 2. pompa başlatma |
| 180 | 22.00% | ON | ON | 0 | 7.00% | **LOW** | Sonrası `< 10.00%`, düşük alarm |
| 190 | 7.00% | ON | ON | 0 | 0.00% | **LOW** | Sonrası `< 10.00%` (`300.00 L` shortage) |

## 3. Özet Metrik Kontrolü (`output.txt` ile Karşılaştırma)
- **Pompa Başlatma Sayısı (`pump_starts`):** `2` (Dakika `20` ve Dakika `140` — **Eşleşiyor**)
- **Pompa Açık Adım Sayısı (`Pump ON steps`):** `14` (**Eşleşiyor**)
- **Alarm Sayıları:** `LOW=2` (dk 180, 190), `HIGH=2` (dk 50, 60) (**Eşleşiyor**)