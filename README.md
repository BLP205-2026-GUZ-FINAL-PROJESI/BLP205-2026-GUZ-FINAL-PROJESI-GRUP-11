# BLP205-2026-GUZ-FINAL-PROJESI-GRUP-11
# Kampus Kutuphanesi ve Ogrenci Hizmetleri Otomasyonu

Dogus Universitesi BLP 205 - Veri Yapilari dersi final projesi icin hazirlanmis C++11 konsol uygulamasi.

## Projenin Amaci

Kampus kutuphanesinin kitap katalog islemlerini, duyurularini, odunc kitap bekleme sirasini, islem gecmisini ve kampus birimleri arasindaki en kisa rotayi tek bir menulu uygulamada yonetmek.

# Gorev Dagilimi


| Grup uyesi | Ogrenci numarasi | Yazdigi dosya/fonksiyonlar | 
|---|---|---|---|---|---|
| 1. Ogrenci - [Nusret Emre Yalçınkaya] | [202507012098] | Modul 1 |  
| 2. Ogrenci - [Ahmet Eren Olutürk] | [202507012092] | Modul 2 |
| 3. Ogrenci - [Umutcan Abacı] | [202507012063] | Modul 3 | 
| 4. Ogrenci - [Emir Melik Karahan] | [202507012090] | Modul 4 |


## Kullanilan Teknolojiler

- C++11 veya uzeri
- Standart C++ kutuphaneleri (STL)
- Git ve GitHub
- Metin dosyasi ile katalog kaydi (`data/kitaplar.txt`)

## Veri Yapilari ve Moduller

| Modul | Uygulama |
|---|---|
| Modul 1 | Cift yonlu dogrusal bagli liste ile kitap katalogu; tek yonlu dairesel bagli liste ile duyurular; dosyaya yazma/okuma |
| Modul 2 | Bagli liste tabanli Stack (Push, Pop, Peek) ve Queue (Enqueue, Dequeue, FIFO) |
| Modul 3 | Diziye aktarma, Bubble Sort, Insertion Sort, Quick Sort ve Binary Search; islem sayaclari |
| Modul 4 | Komşuluk matrisi, BFS, DFS ve Dijkstra ile en kisa kampus rotasi |

## Klasor Yapisi

```text
kampus-kutuphane-otomasyonu/
├── src/
│   └── main.cpp
├── data/
│   └── kitaplar.txt
├── README.md
├── GOREV_DAGILIMI.md
├── TEST_SENARYOLARI.md
└── .gitignore
```

## Derleme ve Calistirma

### Windows (MinGW / VS Code terminali)

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o kutuphane.exe
./kutuphane.exe
```

PowerShell kullaniyorsan calistirma komutu:

```powershell
.\kutuphane.exe
```

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o kutuphane
./kutuphane
```

> Dosya yazma/okuma secenekleri, programi depo ana klasorunden calistirdiginda `data/kitaplar.txt` yolunu kullanir.

## Menu Ozeti

1. **Bagli listeler ve dosya:** kitap ekleme/silme, ileri-geri listeleme, katalog analizi, duyuru ekleme/listeleme, dosya islemleri.
2. **Stack ve Queue:** ogrenci bekleme sirasi ve islem gecmisi.
3. **Siralama ve arama:** sayfa sayisina gore Bubble/Insertion Sort, ID'ye gore Quick Sort ve Binary Search.
4. **Kampus rotasi:** kampus birimlerini gorme, komsuluk matrisi, BFS, DFS ve Dijkstra.

## Ornek Kampus Birimleri

0. Merkez Kutuphane  
1. MYO Bilgisayar Laboratuvari  
2. Muhendislik Binasi  
3. Ogrenci Isleri  
4. Yemekhane ve Sosyal Alan  
5. Konferans Salonu

Graf kenar agirliklari ornek yurumeye dayali mesafe degerleridir ve metre cinsinden modellenmistir. Bu degerler gercek kampus olcumu degildir.

## Ornek Veriler

Program ilk acildiginda uc ornek kitap ve iki duyuru yukler. Test icin bunlara ek olarak kendi kayitlarinizi olusturabilirsiniz.

## Bilinen Sinirliliklar

- Uygulama egitim amacli konsol prototipidir; kullanici giris sistemi ve gercek odunc/iade altyapisi icermez.
- Kitaplar program baslangicinda ornek veri olarak yuklenir. Dosya islemi katalogu metin dosyasina yazar ve dosya icerigini ekrana okur; otomatik yeniden yukleme yapmaz.
- Kampus mesafeleri demonstrasyon amaclidir.
- Dosya islemleri icin program depo kok dizininden calistirilmalidir.

## Akademik Kullanim Notu

Bu depo bir proje modeli / baslangic uygulamasidir. Grup uyeleri kodu incelemeli, test etmeli, kendi sorumlu olduklari bolumleri gelistirmeli ve yaptiklari katkilar icin kendi GitHub hesaplarindan anlamli commitler olusturmalidir. Sunumda her ogrenci kendi kodunu aciklayabilmelidir.
