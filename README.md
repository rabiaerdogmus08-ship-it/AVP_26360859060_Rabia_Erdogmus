# Konsol Tabanlı Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü - Algoritmalar ve Programlama Proje Ödevi

## Öğrenci ve Proje Bilgileri

- Ad Soyad:Rabia Erdoğmuş
- Öğrenci No: 26360859060
- Şube  1
- Çalışma Şekli: Bireysel
- Dönem: 2026-2027 Güz Dönemi
- GitHub Deposu: https://github.com/rabiaerdogmus08-ship-it/AVP_26360859060_Rabia_Erdogmus

## Proje Özeti

Bu program, tek bir main.c dosyası içinde saf C (C99) kullanılarak yazılmış konsol tabanlı bir ısıl deney simülasyonudur. Herhangi bir grafik kütüphanesi, <math.h> veya struct yapısı kullanılmadan, 8 farklı mühendislik malzemesi üzerinde 9 temel ısıl deneyi aynı anda hesaplar ve sonuçları deney tutanağı düzeninde ekrana yazdırır.

Programın temel teknik özellikleri şunlardır:

- Paralel Diziler: Malzeme adları ve fiziksel sabitleri (ozgulIsi, ozkutle, uzamaKatsayisi, isiIletkenligi) aynı indeks sırasını paylaşan 8 elemanlı dizilerde tutulur.
- SI Birimleri: Hesaplamalarda temel SI birimleri (kg, m, m^2, m^3, s, J, W, K / °C) esas alınır. Sıcaklık farklarında 1 °C = 1 K eşitliği geçerlidir. Boyca uzamada uzama miktarı mm, hacimce genleşmede ise hacim değişimi cm^3 birimine çevrilerek gösterilir.
- Pointer Aritmetiği: Dizi tanımlamaları dışında kodun hiçbir yerinde köşeli parantez ([ ]) kullanılmaz; tüm dizi ve karakter dizisi erişimleri *(ptr + i) biçiminde pointer aritmetiği ile yapılır.
- Dinamik Bellek Yönetimi: Her deney fonksiyonunda 8 malzemenin sonuçlarını saklamak için malloc ile dinamik bellek ayrılır, NULL kontrolü yapılır ve işlem sonunda bellek free ile serbest bırakılır.
- Ternary (?:) ile Mutlak Değer Kontrolü: Kütle, uzunluk, alan, hacim, kalınlık ve güç gibi fiziksel büyüklükler kullanıcı tarafından negatif girilirse if, abs veya fabs kullanılmadan yalnızca x = (x < 0) ? -x : x; ifadesi ile mutlak değere çevrilir.

## Malzeme Veri Tablosu ve Sabitler

Programda tanımlı C_SU sabiti (suyun özgül ısısı): 4186 J/(kg·K)

| İndeks | Malzeme | Özgül Isı c (J/(kg·K)) | Özkütle rho (kg/m^3) | Boyca Uzama alpha (1/K) | Isı İletkenliği k (W/(m·K)) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | Alüminyum | 900 | 2700 | 23e-6 | 237 |
| 1 | Bakır | 385 | 8960 | 17e-6 | 401 |
| 2 | Demir | 450 | 7870 | 12e-6 | 80 |
| 3 | Gümüş | 235 | 10490 | 19e-6 | 429 |
| 4 | Altın | 129 | 19300 | 14e-6 | 318 |
| 5 | Kurşun | 128 | 11340 | 29e-6 | 35 |
| 6 | Titanyum | 523 | 4510 | 8.6e-6 | 22 |
| 7 | Cam | 840 | 2500 | 9e-6 | 1.0 |

## Deney Listesi

1. Isı Miktarı Deneyi (Q = m * c * dT)
   - Girdiler: Kütle m (kg), sıcaklık değişimi dT (°C)
   - Çıktı Birimi: Joule (J)
   - Özel Kurallar:m negatif girilirse ternary ile pozitife çevrilir. dT < 0 ise cismin ısı verdiği, dT > 0 ise cismin ısı aldığı, dT == 0 ise ısı alışverişi olmadığı belirtilir.

2. Sıcaklık Değişimi Deneyi (dT = Q / (m * c))
   - Girdiler: Verilen/alınan ısı Q (J), kütle m (kg)
   - Çıktı Birimi: Santigrat derece (°C)
   - Özel Kurallar: m negatif girilirse mutlak değeri alınır. m == 0 girilirse sıfıra bölme hatasını önlemek için uyarı verilip m yeniden istenir. Q; pozitif, negatif veya sıfır olabilir ve buna göre yorum yazdırılır.

3. Kütle Ölçüm Deneyi (m = rho * V)
   - Girdiler: Hacim V (m^3)
   - Çıktı Birimi: Kilogram (kg)
   - Özel Kurallar: V negatif girilirse ternary ile mutlak değeri alınır.

4. Isı Sığası Deneyi (C = m * c = (rho * V) * c)
   - Girdiler: Hacim V (m^3)
   - Çıktı Birimi: J/K
   - Özel Kurallar: Önce ozkutle dizisi kullanılarak kütle (rho * V), ardından ozgulIsi dizisi ile ısı sığası hesaplanır. V negatifse mutlak değere çevrilir.

5. Boyca Uzama Deneyi (dL = L0 * alpha * dT, L = L0 + dL)
   - Girdiler: İlk boy L0 (m), sıcaklık değişimi dT (°C)
   - Çıktı Birimi: Uzama miktarı mm (2 ondalık), son boy m (6 ondalık)
   - Özel Kurallar: L0 negatifse mutlak değeri alınır. En yüksek ve en düşük karşılaştırması dL (mm) değerleri üzerinden yapılır. dT işaretine göre uzama veya kısalma yorumu yazdırılır.

6. Hacimce Genleşme Deneyi (dV = V0 * (3 * alpha) * dT)
   - Girdiler: İlk hacim V0 (m^3), sıcaklık değişimi dT (°C)
   - Çıktı Birimi: Santimetreküp (cm^3) (hesaplanan değer 10^6 ile çarpılır)
   - Özel Kurallar: V0 negatifse mutlak değeri alınır. dT işaretine göre genleşme veya büzülme yorumu yazdırılır.

7. Isı İletimi Deneyi (P = k * A * (T1 - T2) / d)
   - Girdiler: Yüzey alanı A (m^2), kalınlık d (m), birinci yüzey sıcaklığı T1 (°C), ikinci yüzey sıcaklığı T2 (°C)
   - Çıktı Birimi: Watt (W)
   - Özel Kurallar: A ve d negatif girilirse mutlak değeri alınır. d == 0 girilirse uyarı verilip yeniden istenir. T1 ve T2 arasındaki farka göre ısının akış yönü yorumlanır.

8. Isıtıcı Süresi Deneyi (t = (m * c * dT) / P)
   - Girdiler: Kütle m (kg), sıcaklık artışı dT (°C), ısıtıcı gücü P (W)
   - Çıktı Birimi: Saniye (s) ve parantez içinde dk : sn formatı
   - Özel Kurallar: m ve P negatifse mutlak değeri alınır. dT < 0 girilirse ısıtma deneyi olduğu için uyarı verilip dT yeniden istenir. P == 0 girilirse uyarı verilip P yeniden istenir.

9. Isıl Denge Deneyi (T_son = (m1 * c * T1 + m2 * C_SU * T2) / (m1 * c + m2 * C_SU))
   - Girdiler: Malzeme kütlesi m1 (kg), malzeme ilk sıcaklığı T1 (°C), su kütlesi m2 (kg), su ilk sıcaklığı T2 (°C)
   - Çıktı Birimi: Santigrat derece (°C)
   - Özel Kurallar: m1 ve m2 negatifse mutlak değeri alınır. İkisi birden 0 girilirse (m1 == 0 && m2 == 0) uyarı verilip kütleler yeniden istenir. T1 > T2, T1 < T ve T1 == T2 durumlarına göre ısı alışverişi yönü yazdırılır.

## Fonksiyon Yapısı Özeti

main.c dosyası giriş/doğrulama yardımcıları, raporlama yardımcıları ve 9 deney fonksiyonundan oluşur:

- sayiAl(const char *mesaj): Kullanıcıdan double değer okur; harf veya geçersiz karakter girildiğinde giriş tamponunu temizleyip yeniden giriş ister.
- tamSayiAl(const char *mesaj): Menü seçimi için tam sayı okur; geçersiz girişlerde tamponu temizleyerek tekrar ister.
- tutanakBaslikYaz(const char *muhendis, const char *sicil, int deneyNo, const char *deneyAdi): Mühendis adı, sicil numarası ve seçilen deney bilgilerini standart tutanak başlığı olarak ekrana yazar.
- enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis): Dinamik sonuclar dizisini pointer aritmetiği ile tarayarak en yüksek ve en düşük değerlerin indekslerini bulur.
- Deney Fonksiyonları:
  - isiMiktariDeneyi
  - sicaklikDegisimiDeneyi
  - kutleOlcumDeneyi
  - isiSigasiDeneyi
  - boycaUzamaDeneyi
  - hacimceGenlesmeDeneyi
  - isiIletimiDeneyi
  - isiticiSuresiDeneyi
  - isilDengeDeneyi

## Derleme ve Çalıştırma

Proje klasörü içinde aşağıdaki komutla C99 standardında derleyebilirsiniz:

bash
gcc -Wall -Wextra -std=c99 main.c -o main


Çalıştırmak için:

- Linux / macOS:

./main

- Windows:
cmd
main.exe


## Örnek Deney Tutanağı Çıktısı (Deney 1)

Program açılışında mühendis adı ve sicil numarası girildikten sonra menüden 1 seçilip m = 2 kg ve dT = 50 °C değerleri verildiğinde üretilen örnek çıktı:


============================================================
                     DENEY TUTANAGI
============================================================
Deney No      : 1
Deney Adi     : Isi Miktari Hesabi (Q = m * c * dT)
Muhendis      : Rabia Erdogmus
Sicil No      : 26360859060
------------------------------------------------------------
Parametreler  : m = 2.00 kg, dT = 50.00 C
------------------------------------------------------------
Aluminyum    : 90000.00 J
Bakir        : 38500.00 J
Demir        : 45000.00 J
Gumus        : 23500.00 J
Altin        : 12900.00 J
Kursun       : 12800.00 J
Titanyum     : 52300.00 J
Cam          : 84000.00 J
------------------------------------------------------------
En Yuksek Q   : Aluminyum (90000.00 J)
En Dusuk Q    : Kursun (12800.00 J)
Yorum         : Sicaklik arttigi icin cisim isi aldi.
============================================================

