# Isıl Deney Laboratuvarı Simülasyonu

Bursa Teknik Üniversitesi · Bilgisayar Mühendisliği · **Algoritmalar ve Programlama** dersi
2026–2027 Güz dönemi proje ödevi.

Bir malzeme mühendisinin laboratuvarda **8 malzeme** (Alüminyum, Bakır, Demir, Gümüş, Altın,
Kurşun, Titanyum, Cam) üzerinde **9 ısıl deney** yapmasını taklit eden, C ile yazılmış konsol
tabanlı bir simülasyon. Her deneyin sonucu, mühendis bilgileriyle birlikte bir **deney tutanağı**
olarak yazdırılır ve en yüksek/en düşük sonucu veren malzeme belirtilir.

## Deneyler

| # | Deney | Formül | Çıktı |
|---|-------|--------|-------|
| 1 | Isı Miktarı | Q = m · c · ΔT | J |
| 2 | Sıcaklık Değişimi | ΔT = Q / (m · c) | °C |
| 3 | Kütle Ölçümü | m = ρ · V | kg |
| 4 | Isı Sığası | C = ρ · V · c | J/K |
| 5 | Boyca Uzama | ΔL = L₀ · α · ΔT, L = L₀ + ΔL | mm, m |
| 6 | Hacimce Genleşme | ΔV = V₀ · 3α · ΔT | cm³ |
| 7 | Isı İletimi (Fourier) | P = k · A · (T₁ − T₂) / d | W |
| 8 | Isıtıcı Süresi | t = m · c · ΔT / P | s, dk:sn |
| 9 | Isıl Denge (Kalorimetre) | T_son = (m₁c T₁ + m₂c_su T₂) / (m₁c + m₂c_su) | °C |

## Derleme ve çalıştırma

```bash
gcc -Wall -o deney main.c
./deney          # Windows: deney.exe
```

## Teknik özellikler

- **Paralel diziler, `struct` yok:** malzeme adları `const char *malzemeler[8]`, özellikler
  dört ayrı `double` dizide (c, ro, alfa, k). Hepsinde 0 = Alüminyum ... 7 = Cam.
- **Sadece pointer aritmetiği:** dizi elemanlarına `*(dizi + i)` ile erişilir.
- **Dinamik bellek:** her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrılır,
  `NULL` kontrolü yapılır, yazdırma sonrası `free` edilir.
- **Ortak min/max fonksiyonu:** `enBuyukEnKucuk()` (işaretli karşılaştırma,
  eşitlikte küçük indis).
- **Ternary ile mutlak değer:** negatif olamayacak girdiler `if`/`fabs` olmadan `?:` ile
  pozitife çevrilir.
- **Girdi kontrolü:** sıfıra bölme durumlarında değer yeniden istenir, menü dışı seçimde
  uyarı verilir.

## Örnek çıktı

```
========== DENEY TUTANAGI ==========
Muhendis : Ad Soyad
Sicil No : 12345
Deney 1  : Isi Miktari
Girdiler : m = 1.00 kg, dT = 10.00 C
------------------------------------
Aluminyum  : Q = 9000.00 J
Bakir      : Q = 3850.00 J
...
Cam        : Q = 8400.00 J
------------------------------------
En yuksek : Aluminyum (9000.00 J)
En dusuk  : Kursun (1280.00 J)
```

## Hazırlayan

- Ad Soyad – Öğrenci No – Şube

## Kullanılan kaynaklar ve yardımlar

- Ders notları ve fizik ders kitabı (malzeme sabitleri)
- Yapay zekâ aracından alınan destek: _(raporda belirtildiği şekilde buraya yazın)_
