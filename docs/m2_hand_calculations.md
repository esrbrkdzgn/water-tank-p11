# M2 (Analysis) El Hesabı Doğrulama Tablosu

Bu doküman, `analysis.h` ve `analysis.c` modüllerindeki temel hesaplamaların `sample_input.csv` verisi üzerindeki kağıt üstü el hesabı doğrulamasını içerir.

## 1. Kullanılan Sabitler (`common.h`)
- Tank Kapasitesi (`TANK_CAPACITY_L`): `10000.0 L`
- Başlangıç Hacmi (`START_VOLUME_L`): `5000.0 L` (%50.00)
- Pompa Debisi (`PUMP_FLOW_LPM`): `250.0 L/min` (`2500.0 L` / 10 dk adım)
- Pompa Gücü (`PUMP_POWER_KW`): `3.0 kW`
- Adım Süresi (`STEP_MIN`): `10.0 min`
- Histerezis Eşikleri: `<= %30.00` PUMP ON, `>= %80.00` PUMP OFF

## 2. İlk 6 Adımın El Hesabı (`litres_to_pct` ve `update_volume`)

| Dakika | Talep (`L/dk`) | Önceki Hacim (`L`) | Önceki (%) | Pompa Durumu | Giriş (`L`) | Çıkış (`L`) | Yeni Hacim (`L`) | Sonraki (%) | Overflow (`L`) | Shortage (`L`) |
|---:|---:|---:|---:|:---:|---:|---:|---:|---:|---:|---:|
| 0 | 100 | 5000.0 | 50.00% | OFF | 0.0 | 1000.0 | 4000.0 | 40.00% | 0.0 | 0.0 |
| 10 | 100 | 4000.0 | 40.00% | OFF | 0.0 | 1000.0 | 3000.0 | 30.00% | 0.0 | 0.0 |
| 20 | 120 | 3000.0 | 30.00% | **ON** | 2500.0 | 1200.0 | 4300.0 | 43.00% | 0.0 | 0.0 |
| 30 | 80 | 4300.0 | 43.00% | ON | 2500.0 | 800.0 | 6000.0 | 60.00% | 0.0 | 0.0 |
| 40 | 60 | 6000.0 | 60.00% | ON | 2500.0 | 600.0 | 7900.0 | 79.00% | 0.0 | 0.0 |
| 50 | 50 | 7900.0 | 79.00% | ON | 2500.0 | 500.0 | 9900.0 | 99.00% | 0.0 | 0.0 |

*Not: 20. dakikada seviye %30.00 olduğu için pompa ON durumuna geçer; 50. dakikada seviye %79.00 olduğu için hâlâ %80.00 eşiğinin altındadır ve açık kalır.*

## 3. Örnek Adım Detay Hesabı (Dakika 20)
- `litres_to_pct(3000.0)` = `(3000.0 / 10000.0) * 100.0` = **`30.00%`**
- `inflow` = `250.0 * 10.0` = **`2500.0 L`** (PUMP_ON)
- `outflow` = `120.0 * 10.0` = **`1200.0 L`**
- `v` = `3000.0 + 2500.0 - 1200.0` = **`4300.0 L`** (`0 <= v <= 10000` olduğundan overflow ve shortage `0.0 L`)
- `litres_to_pct(4300.0)` = `(4300.0 / 10000.0) * 100.0` = **`43.00%`**

## 4. Pompa Enerji Tüketimi Hesabı (`pump_energy_kWh`)
- Toplam pompa açık adım sayısı (`sample_input.csv`): **14 adım**
- Formül: `on_steps * PUMP_POWER_KW * (STEP_MIN / 60.0)`
- Hesap: `14 * 3.00 kW * (10 / 60 h)` = `14 * 0.50 kWh` = **`7.00 kWh`**