# Isıl Deney Laboratuvarı Simülasyonu

Bursa Teknik Üniversitesi · Bilgisayar Mühendisliği · **Algoritmalar ve Programlama** dersi
2026–2027 Güz dönemi proje ödevi.

Bir malzeme mühendisinin laboratuvarda **8 farklı malzeme** (Alüminyum, Bakır, Demir, Gümüş,
Altın, Kurşun, Titanyum, Cam) üzerinde **9 ısıl deney** yapmasını simüle eden, C dili ile
yazılmış konsol tabanlı bir uygulama. Her deneyin sonucunda mühendis bilgileriyle birlikte
bir **deney tutanağı** oluşturulur, 8 malzemenin sonuçları alt alta yazdırılır ve en yüksek /
en düşük sonucu veren malzeme belirtilir.

## Deneyler

| # | Deney | Formül | Çıktı Birimi |
|---|-------|--------|--------------|
| 1 | Isı Miktarı Deneyi | $Q = m \cdot c \cdot \Delta T$ | J |
| 2 | Sıcaklık Değişimi Deneyi | $\Delta T = \frac{Q}{m \cdot c}$ | °C |
| 3 | Kütle Ölçüm Deneyi | $m = \rho \cdot V$ | kg |
| 4 | Isı Sığası Deneyi | $m = \rho \cdot V,\ C = m \cdot c$ | J/K |
| 5 | Boyca Uzama Deneyi | $\Delta L = L_0 \cdot \alpha \cdot \Delta T,\ L = L_0 + \Delta L$ | mm, m |
| 6 | Hacimce Genleşme Deneyi | $\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$ | cm³ |
| 7 | Isı İletimi Deneyi | $P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$ | W |
| 8 | Isıtıcı Süresi Deneyi | $t = \frac{m \cdot c \cdot \Delta T}{P}$ | s (dk : sn) |
| 9 | Isıl Denge (Kalorimetre) Deneyi | $T_{son} = \frac{m_1 \cdot c \cdot T_1 + m_2 \cdot c_{su} \cdot T_2}{m_1 \cdot c + m_2 \cdot c_{su}}$ | °C |

## Derleme ve Çalıştırma

```bash
gcc -Wall -o main main.c
./main          # Windows: .\main.exe
```

## Teknik Özellikler

- **Paralel diziler (`struct` kullanılmadı):** Malzeme adları `const char *malzemeler[8]`,
  fiziksel özellikler ise `ozgulisi`, `ozkutle`, `boycauzama` ve `iletkenlik` olmak üzere
  dört ayrı `double` dizisinde aynı indis sırasıyla tutulmuştur.
- **Pointer aritmetiği:** Dizi elemanlarına erişim `*(dizi + i)` biçiminde pointer aritmetiği
  ile yapılmıştır; tanımlamalar dışında köşeli parantez (`[]`) kullanılmamıştır.
- **Dinamik bellek yönetimi:** Her deney seçiminde 8 elemanlı `sonuclar` dizisi `malloc` ile
  dinamik olarak ayrılır, `NULL` kontrolü yapılır ve yazdırma sonunda `free` ile serbest bırakılır.
- **Ortak min/max fonksiyonu:** En yüksek ve en düşük sonucu veren malzemeler `enBuyukEnKucuk`
  fonksiyonu ile tek noktadan bulunur (işaretli karşılaştırma, eşitlikte küçük indis).
- **Girdi doğrulama:** Negatif olamayan fiziksel büyüklükler `if` veya `fabs` kullanılmadan
  yalnızca ternary operatörü (`?:`) ile mutlak değere çevrilir; sıfıra bölme oluşturacak
  girdilerde ve menü dışı seçimlerde uyarı verilerek değer yeniden istenir.

## Örnek Çıktı

```text
-------Deney Tutanagi-------
Muhendis: Muhammet Efe Bilen
Sicil no: 12345
Deney 1: Isi Miktari
----------------------------
Aluminyum  : Q = 9000.00 J
Bakir      : Q = 3850.00 J
Demir      : Q = 4500.00 J
Gumus      : Q = 2350.00 J
Altin      : Q = 1290.00 J
Kursun     : Q = 1280.00 J
Titanyum   : Q = 5230.00 J
Cam        : Q = 8400.00 J
En yuksek: Aluminyum (9000.00 J)
En dusuk : Kursun (1280.00 J)
```

## Hazırlayan

- **Muhammet Efe Bilen** – `26360859040` – Şube-2

## Kaynaklar ve Alınan Yardımlar

- Serway, R. A., & Jewett, J. W. *Fen ve Mühendislik İçin Fizik* (malzeme özellikleri ve termodinamik formülleri).
- Bursa Teknik Üniversitesi Algoritmalar ve Programlama dersi ders notları.
- Proje planlaması, C sözdizimi/pointer hatalarının ayıklanması ve GitHub kurulumunda yapay zekâ asistanından (Google Antigravity) rehberlik desteği alınmış; kaynak kod öğrenci tarafından adım adım yazılmıştır.
