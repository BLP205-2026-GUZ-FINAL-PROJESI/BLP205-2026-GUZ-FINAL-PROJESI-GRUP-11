#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <limits>
#include <iomanip>
#include <algorithm>

using namespace std;

// ============================================================================
// ORTAK VERI MODELLERI
// ============================================================================

struct Kitap {
    int id;
    string baslik;
    string yazar;
    int sayfaSayisi;
};

struct Duyuru {
    int id;
    string baslik;
    string icerik;
};

struct OgrenciTalebi {
    string ogrenciNo;
    string adSoyad;
    string kitapAdi;
};

// ============================================================================
// MODUL 1: CIFT YONLU BAGLI LISTE (KITAP), TEK YONLU DAIRESEL LISTE (DUYURU)
//          VE DOSYA ISLEMLERI
// ============================================================================

struct KitapDugum {
    Kitap veri;
    KitapDugum* onceki;
    KitapDugum* sonraki;

    KitapDugum(const Kitap& k) : veri(k), onceki(nullptr), sonraki(nullptr) {}
};

struct DuyuruDugum {
    Duyuru veri;
    DuyuruDugum* sonraki;

    DuyuruDugum(const Duyuru& d) : veri(d), sonraki(nullptr) {}
};

class Modul1Yonetici {
private:
    KitapDugum* bas;
    KitapDugum* son;
    DuyuruDugum* duyuruBas;

public:
    Modul1Yonetici() : bas(nullptr), son(nullptr), duyuruBas(nullptr) {}

    ~Modul1Yonetici() {
        bellekTemizle();
    }

    KitapDugum* getBas() const { return bas; }

    bool idMevcutMu(int id) const {
        KitapDugum* curr = bas;
        while (curr != nullptr) {
            if (curr->veri.id == id) {
                return true;
            }
            curr = curr->sonraki;
        }
        return false;
    }

    // Kitabi listenin basina ekler
    bool kitapBasaEkle(const Kitap& k) {
        if (idMevcutMu(k.id)) {
            cout << "[HATA] Bu Kitap ID (" << k.id << ") zaten kayitli.\n";
            return false;
        }
        KitapDugum* yeni = new KitapDugum(k);
        if (bas == nullptr) {
            bas = son = yeni;
        } else {
            yeni->sonraki = bas;
            bas->onceki = yeni;
            bas = yeni;
        }
        cout << "[OK] Kitap listenin basina eklendi (ID: " << k.id << ").\n";
        return true;
    }

    // Kitabi listenin sonuna ekler
    bool kitapSonaEkle(const Kitap& k) {
        if (idMevcutMu(k.id)) {
            cout << "[HATA] Bu Kitap ID (" << k.id << ") zaten kayitli.\n";
            return false;
        }
        KitapDugum* yeni = new KitapDugum(k);
        if (son == nullptr) {
            bas = son = yeni;
        } else {
            son->sonraki = yeni;
            yeni->onceki = son;
            son = yeni;
        }
        cout << "[OK] Kitap listenin sonuna eklendi (ID: " << k.id << ").\n";
        return true;
    }

    // Belirtilen hedef ID'den once araya ekler
    bool kitapArayaEkleOncesine(int hedefId, const Kitap& k) {
        if (idMevcutMu(k.id)) {
            cout << "[HATA] Bu Kitap ID (" << k.id << ") zaten kayitli.\n";
            return false;
        }
        if (bas == nullptr) {
            cout << "[HATA] Liste bos, hedef ID bulunamadi.\n";
            return false;
        }

        KitapDugum* curr = bas;
        while (curr != nullptr && curr->veri.id != hedefId) {
            curr = curr->sonraki;
        }

        if (curr == nullptr) {
            cout << "[HATA] Hedef Kitap ID (" << hedefId << ") bulunamadi.\n";
            return false;
        }

        if (curr == bas) {
            return kitapBasaEkle(k);
        }

        KitapDugum* yeni = new KitapDugum(k);
        yeni->onceki = curr->onceki;
        yeni->sonraki = curr;
        curr->onceki->sonraki = yeni;
        curr->onceki = yeni;

        cout << "[OK] Kitap basariyla ID " << hedefId << " oncesine eklendi.\n";
        return true;
    }

    // ID'ye gore kitap siler (ilk, orta veya son dugum)
    bool kitapSilById(int id) {
        if (bas == nullptr) {
            cout << "[UYARI] Kitap listesi bos, silme yapilamadi.\n";
            return false;
        }

        KitapDugum* curr = bas;
        while (curr != nullptr && curr->veri.id != id) {
            curr = curr->sonraki;
        }

        if (curr == nullptr) {
            cout << "[HATA] ID " << id << " ile eslesen kitap bulunamadi.\n";
            return false;
        }

        if (curr == bas && curr == son) {
            bas = son = nullptr;
        } else if (curr == bas) {
            bas = bas->sonraki;
            bas->onceki = nullptr;
        } else if (curr == son) {
            son = son->onceki;
            son->sonraki = nullptr;
        } else {
            curr->onceki->sonraki = curr->sonraki;
            curr->sonraki->onceki = curr->onceki;
        }

        delete curr;
        cout << "[OK] ID " << id << " olan kitap silindi ve bellek iade edildi.\n";
        return true;
    }

    // next isaretcisiyle bastan sona listeler
    void bastanSonaListele() const {
        if (bas == nullptr) {
            cout << "[BILGI] Kitap katalogu su anda bos.\n";
            return;
        }
        cout << "\n--- KITAP KATALOGU (BASTAN SONA / NEXT) ---\n";
        KitapDugum* curr = bas;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". [ID: " << curr->veri.id << "] "
                 << curr->veri.baslik << " | Yazar: " << curr->veri.yazar
                 << " | Sayfa: " << curr->veri.sayfaSayisi << "\n";
            curr = curr->sonraki;
        }
    }

    // prev isaretcisiyle sondan basa listeler
    void sondanBasaListele() const {
        if (son == nullptr) {
            cout << "[BILGI] Kitap katalogu su anda bos.\n";
            return;
        }
        cout << "\n--- KITAP KATALOGU (SONDAN BASA / PREV) ---\n";
        KitapDugum* curr = son;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". [ID: " << curr->veri.id << "] "
                 << curr->veri.baslik << " | Yazar: " << curr->veri.yazar
                 << " | Sayfa: " << curr->veri.sayfaSayisi << "\n";
            curr = curr->onceki;
        }
    }

    // Katalog istatistik analizi ve sayfa esigi filtreleme
    void katalogAnalizi(int sayfaEsigi) const {
        if (bas == nullptr) {
            cout << "[BILGI] Katalog bos oldugu icin analiz yapilamadi.\n";
            return;
        }

        int toplamKitap = 0;
        long long toplamSayfa = 0;
        int minSayfa = bas->veri.sayfaSayisi;
        int maxSayfa = bas->veri.sayfaSayisi;
        string minKitap = bas->veri.baslik;
        string maxKitap = bas->veri.baslik;

        KitapDugum* curr = bas;
        while (curr != nullptr) {
            toplamKitap++;
            toplamSayfa += curr->veri.sayfaSayisi;

            if (curr->veri.sayfaSayisi < minSayfa) {
                minSayfa = curr->veri.sayfaSayisi;
                minKitap = curr->veri.baslik;
            }
            if (curr->veri.sayfaSayisi > maxSayfa) {
                maxSayfa = curr->veri.sayfaSayisi;
                maxKitap = curr->veri.baslik;
            }
            curr = curr->sonraki;
        }

        double ortalamaSayfa = static_cast<double>(toplamSayfa) / toplamKitap;

        cout << "\n--- KATALOG ISTATISTIK ANALIZI ---\n";
        cout << "Toplam Kitap Sayisi  : " << toplamKitap << "\n";
        cout << "Toplam Sayfa Sayisi  : " << toplamSayfa << "\n";
        cout << fixed << setprecision(2);
        cout << "Ortalama Sayfa Sayisi: " << ortalamaSayfa << "\n";
        cout << "En Az Sayfali Kitap  : " << minKitap << " (" << minSayfa << " sayfa)\n";
        cout << "En Cok Sayfali Kitap : " << maxKitap << " (" << maxSayfa << " sayfa)\n";

        cout << "\n--- SAYFA ESIGI (" << sayfaEsigi << ") UZERINDEKI KITAPLAR ---\n";
        curr = bas;
        bool bulundu = false;
        while (curr != nullptr) {
            if (curr->veri.sayfaSayisi > sayfaEsigi) {
                cout << "* [ID: " << curr->veri.id << "] " << curr->veri.baslik
                     << " (" << curr->veri.sayfaSayisi << " sayfa)\n";
                bulundu = true;
            }
            curr = curr->sonraki;
        }
        if (!bulundu) {
            cout << "Belirtilen sayfa esigini asan kitap bulunamadi.\n";
        }
    }

    // Tek yonlu dairesel bagli listeye duyuru ekler
    void duyuruEkle(const Duyuru& d) {
        DuyuruDugum* yeni = new DuyuruDugum(d);
        if (duyuruBas == nullptr) {
            duyuruBas = yeni;
            yeni->sonraki = duyuruBas;
        } else {
            DuyuruDugum* curr = duyuruBas;
            while (curr->sonraki != duyuruBas) {
                curr = curr->sonraki;
            }
            curr->sonraki = yeni;
            yeni->sonraki = duyuruBas;
        }
        cout << "[OK] Duyuru dairesel panoya eklendi (ID: " << d.id << ").\n";
    }

    // Baslangic dugumune donene kadar bir tam tur yazdirir
    void duyurulariTamTurYazdir() const {
        if (duyuruBas == nullptr) {
            cout << "[BILGI] Duyuru panosu bos.\n";
            return;
        }
        cout << "\n--- DAIRESEL DUYURU PANOSU (BIR TAM TUR) ---\n";
        DuyuruDugum* curr = duyuruBas;
        int adim = 1;
        do {
            cout << adim++ << ". [Duyuru #" << curr->veri.id << "] "
                 << curr->veri.baslik << " -> " << curr->veri.icerik << "\n";
            curr = curr->sonraki;
        } while (curr != duyuruBas);
        cout << "[TAM TUR TAMAMLANDI: Baslangic dugumune (ID #"
             << duyuruBas->veri.id << ") donuldu]\n";
    }

    // Kitap katalogunu '|' ayracli metin dosyasina yazar
    bool dosyayaYaz(const string& dosyaAdi) const {
        ofstream cikis(dosyaAdi.c_str());
        if (!cikis.is_open()) {
            cout << "[HATA] Dosya yazma icin acilamadi: " << dosyaAdi << "\n";
            return false;
        }

        KitapDugum* curr = bas;
        int kayitSayisi = 0;
        while (curr != nullptr) {
            cikis << curr->veri.id << "|"
                  << curr->veri.baslik << "|"
                  << curr->veri.yazar << "|"
                  << curr->veri.sayfaSayisi << "\n";
            kayitSayisi++;
            curr = curr->sonraki;
        }

        cikis.close();
        cout << "[OK] " << kayitSayisi << " kitap kaydi '" << dosyaAdi
             << "' dosyasina yazildi.\n";
        return true;
    }

    // Metin dosyasindaki kayitlari okuyup ekranda gosterir
    bool dosyadanOkuVeGoster(const string& dosyaAdi) const {
        ifstream giris(dosyaAdi.c_str());
        if (!giris.is_open()) {
            cout << "[HATA] Dosya okuma icin acilamadi: " << dosyaAdi << "\n";
            return false;
        }

        cout << "\n--- DOSYADAN OKUNAN KATALOG KAYITLARI (" << dosyaAdi << ") ---\n";
        string satir;
        int satirNo = 0;
        while (getline(giris, satir)) {
            if (satir.empty()) {
                continue;
            }
            stringstream ss(satir);
            string idStr, baslik, yazar, sayfaStr;
            if (getline(ss, idStr, '|') &&
                getline(ss, baslik, '|') &&
                getline(ss, yazar, '|') &&
                getline(ss, sayfaStr, '|')) {
                satirNo++;
                cout << satirNo << ". ID: " << idStr
                     << " | Kitap: " << baslik
                     << " | Yazar: " << yazar
                     << " | Sayfa: " << sayfaStr << "\n";
            }
        }

        giris.close();
        if (satirNo == 0) {
            cout << "[BILGI] Dosyada gecerli kayit bulunamadi.\n";
        }
        return true;
    }

    void bellekTemizle() {
        KitapDugum* kCurr = bas;
        while (kCurr != nullptr) {
            KitapDugum* silinecek = kCurr;
            kCurr = kCurr->sonraki;
            delete silinecek;
        }
        bas = son = nullptr;

        if (duyuruBas != nullptr) {
            DuyuruDugum* dCurr = duyuruBas->sonraki;
            while (dCurr != duyuruBas) {
                DuyuruDugum* silinecek = dCurr;
                dCurr = dCurr->sonraki;
                delete silinecek;
            }
            delete duyuruBas;
            duyuruBas = nullptr;
        }
    }
};

// ============================================================================
// MODUL 2: BAGLI LISTE TABANLI YIGIN (STACK) VE KUYRUK (QUEUE)
// ============================================================================

struct StackDugum {
    string islemAciklamasi;
    StackDugum* sonraki;

    StackDugum(const string& aciklama) : islemAciklamasi(aciklama), sonraki(nullptr) {}
};

struct QueueDugum {
    OgrenciTalebi veri;
    QueueDugum* sonraki;

    QueueDugum(const OgrenciTalebi& t) : veri(t), sonraki(nullptr) {}
};

class Modul2Yonetici {
private:
    StackDugum* stackTop;
    QueueDugum* queueFront;
    QueueDugum* queueRear;

public:
    Modul2Yonetici() : stackTop(nullptr), queueFront(nullptr), queueRear(nullptr) {}

    ~Modul2Yonetici() {
        bellekTemizle();
    }

    // Stack Push
    void push(const string& islem) {
        StackDugum* yeni = new StackDugum(islem);
        yeni->sonraki = stackTop;
        stackTop = yeni;
    }

    // Stack Pop
    bool pop(string& cikarilanIslem) {
        if (stackTop == nullptr) {
            return false;
        }
        StackDugum* silinecek = stackTop;
        cikarilanIslem = silinecek->islemAciklamasi;
        stackTop = stackTop->sonraki;
        delete silinecek;
        return true;
    }

    // Stack Peek / Top
    bool peek(string& ustIslem) const {
        if (stackTop == nullptr) {
            return false;
        }
        ustIslem = stackTop->islemAciklamasi;
        return true;
    }

    // Stack Listeleme (LIFO)
    void stackListele() const {
        if (stackTop == nullptr) {
            cout << "[BILGI] Islem gecmisi yigini (Stack) bos.\n";
            return;
        }
        cout << "\n--- ISLEM GECMISI YIGINI (STACK - LIFO) ---\n";
        StackDugum* curr = stackTop;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". " << curr->islemAciklamasi;
            if (curr == stackTop) {
                cout << "  <-- TOP";
            }
            cout << "\n";
            curr = curr->sonraki;
        }
    }

    // Queue Enqueue (Sona ekleme)
    void enqueue(const OgrenciTalebi& talep) {
        QueueDugum* yeni = new QueueDugum(talep);
        if (queueRear == nullptr) {
            queueFront = queueRear = yeni;
        } else {
            queueRear->sonraki = yeni;
            queueRear = yeni;
        }
        cout << "[OK] Ogrenci odunc sirasina eklendi: " << talep.adSoyad
             << " (" << talep.ogrenciNo << ") -> " << talep.kitapAdi << "\n";
        push("Enqueue: " + talep.ogrenciNo + " - " + talep.kitapAdi);
    }

    // Queue Dequeue (Bastan hizmet verip cikarma)
    bool dequeue(OgrenciTalebi& cikanTalep) {
        if (queueFront == nullptr) {
            cout << "[UYARI] Odunc bekleme kuyrugu (Queue) bos.\n";
            return false;
        }
        QueueDugum* silinecek = queueFront;
        cikanTalep = silinecek->veri;
        queueFront = queueFront->sonraki;
        if (queueFront == nullptr) {
            queueRear = nullptr;
        }
        delete silinecek;
        push("Dequeue: " + cikanTalep.ogrenciNo + " kitabini aldi (" + cikanTalep.kitapAdi + ")");
        return true;
    }

    // Queue Listeleme (FIFO)
    void queueListele() const {
        if (queueFront == nullptr) {
            cout << "[BILGI] Bekleyen ogrenci kuyrugu (Queue) bos.\n";
            return;
        }
        cout << "\n--- ODUNC BEKLEYEN OGRENCI KUYRUGU (QUEUE - FIFO) ---\n";
        QueueDugum* curr = queueFront;
        int sira = 1;
        while (curr != nullptr) {
            cout << sira++ << ". No: " << curr->veri.ogrenciNo
                 << " | Ad Soyad: " << curr->veri.adSoyad
                 << " | Kitap: " << curr->veri.kitapAdi << "\n";
            curr = curr->sonraki;
        }
    }

    void bellekTemizle() {
        while (stackTop != nullptr) {
            StackDugum* silinecek = stackTop;
            stackTop = stackTop->sonraki;
            delete silinecek;
        }
        while (queueFront != nullptr) {
            QueueDugum* silinecek = queueFront;
            queueFront = queueFront->sonraki;
            delete silinecek;
        }
        queueRear = nullptr;
    }
};

// ============================================================================
// MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI (DIZI UZERINDE)
// ============================================================================

class Modul3Yonetici {
public:
    static vector<Kitap> bagliListedenDiziyeAktar(KitapDugum* bas) {
        vector<Kitap> dizi;
        KitapDugum* curr = bas;
        while (curr != nullptr) {
            dizi.push_back(curr->veri);
            curr = curr->sonraki;
        }
        return dizi;
    }

    static void diziYazdir(const vector<Kitap>& dizi, const string& baslik) {
        cout << "\n--- " << baslik << " ---\n";
        for (size_t i = 0; i < dizi.size(); i++) {
            cout << "[" << i << "] ID: " << dizi[i].id
                 << " | Sayfa: " << dizi[i].sayfaSayisi
                 << " | Baslik: " << dizi[i].baslik << "\n";
        }
    }

    // Bubble Sort: Sayfa sayisina gore kucukten buyuge (karsilastirma + takas)
    static void bubbleSortSayfa(vector<Kitap> dizi, long long& karsilastirma, long long& takas) {
        karsilastirma = 0;
        takas = 0;
        size_t n = dizi.size();
        for (size_t i = 0; i < n; i++) {
            bool degisti = false;
            for (size_t j = 0; j + 1 < n - i; j++) {
                karsilastirma++;
                if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                    swap(dizi[j], dizi[j + 1]);
                    takas++;
                    degisti = true;
                }
            }
            if (!degisti) {
                break;
            }
        }
        diziYazdir(dizi, "BUBBLE SORT SONUCU (SAYFA SAYISINA GORE ARTAN)");
        cout << "Karsilastirma Sayisi: " << karsilastirma
             << " | Takas (Swap) Sayisi: " << takas << "\n";
    }

    // Insertion Sort: Sayfa sayisina gore kucukten buyuge (karsilastirma + kaydirma)
    static void insertionSortSayfa(vector<Kitap> dizi, long long& karsilastirma, long long& kaydirma) {
        karsilastirma = 0;
        kaydirma = 0;
        size_t n = dizi.size();
        for (size_t i = 1; i < n; i++) {
            Kitap anahtar = dizi[i];
            int j = static_cast<int>(i) - 1;
            while (j >= 0) {
                karsilastirma++;
                if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                    dizi[j + 1] = dizi[j];
                    kaydirma++;
                    j--;
                } else {
                    break;
                }
            }
            dizi[j + 1] = anahtar;
        }
        diziYazdir(dizi, "INSERTION SORT SONUCU (SAYFA SAYISINA GORE ARTAN)");
        cout << "Karsilastirma Sayisi: " << karsilastirma
             << " | Kaydirma (Shift) Sayisi: " << kaydirma << "\n";
    }

    // Quick Sort yardimci fonksiyonlari: Kitap ID'sine gore artan siralama
    static int quickSortBol(vector<Kitap>& dizi, int low, int high,
                            long long& karsilastirma, long long& takas) {
        int pivot = dizi[high].id;
        int i = low - 1;
        for (int j = low; j < high; j++) {
            karsilastirma++;
            if (dizi[j].id <= pivot) {
                i++;
                if (i != j) {
                    swap(dizi[i], dizi[j]);
                    takas++;
                }
            }
        }
        if (i + 1 != high) {
            swap(dizi[i + 1], dizi[high]);
            takas++;
        }
        return i + 1;
    }

    static void quickSortIdRekursif(vector<Kitap>& dizi, int low, int high,
                                    long long& karsilastirma, long long& takas) {
        if (low < high) {
            int pi = quickSortBol(dizi, low, high, karsilastirma, takas);
            quickSortIdRekursif(dizi, low, pi - 1, karsilastirma, takas);
            quickSortIdRekursif(dizi, pi + 1, high, karsilastirma, takas);
        }
    }

    static void quickSortId(vector<Kitap>& dizi, long long& karsilastirma, long long& takas) {
        karsilastirma = 0;
        takas = 0;
        if (!dizi.empty()) {
            quickSortIdRekursif(dizi, 0, static_cast<int>(dizi.size()) - 1, karsilastirma, takas);
        }
        diziYazdir(dizi, "QUICK SORT SONUCU (KITAP ID'SINE GORE ARTAN)");
        cout << "Karsilastirma Sayisi: " << karsilastirma
             << " | Takas (Swap) Sayisi: " << takas << "\n";
    }

    // Binary Search: ID'ye gore siralanmis dizide arama
    static void binarySearchId(const vector<Kitap>& siraliDizi, int arananId) {
        int sol = 0;
        int sag = static_cast<int>(siraliDizi.size()) - 1;
        int adimSayisi = 0;
        int bulunanIndeks = -1;

        while (sol <= sag) {
            adimSayisi++;
            int orta = sol + (sag - sol) / 2;
            if (siraliDizi[orta].id == arananId) {
                bulunanIndeks = orta;
                break;
            } else if (siraliDizi[orta].id < arananId) {
                sol = orta + 1;
            } else {
                sag = orta - 1;
            }
        }

        cout << "\n--- BINARY SEARCH SONUCU (ARANAN ID: " << arananId << ") ---\n";
        cout << "Arama Adim Sayisi: " << adimSayisi << "\n";
        if (bulunanIndeks != -1) {
            cout << "Durum: BULUNDU (Indeks: " << bulunanIndeks << ") -> "
                 << siraliDizi[bulunanIndeks].baslik << " ("
                 << siraliDizi[bulunanIndeks].yazar << ", "
                 << siraliDizi[bulunanIndeks].sayfaSayisi << " sayfa)\n";
        } else {
            cout << "Durum: BULUNAMADI (ID " << arananId << " katalogda mevcut degil).\n";
        }
    }
};

// ============================================================================
// MODUL 4: GRAF (KOMSULUK MATRISI), BFS, DFS VE DIJKSTRA ROTA ANALIZI
// ============================================================================

class Modul4Yonetici {
private:
    static const int BIRIM_SAYISI = 6;
    static const int INF = 1000000000;
    string birimler[BIRIM_SAYISI];
    int matris[BIRIM_SAYISI][BIRIM_SAYISI];

public:
    Modul4Yonetici() {
        birimler[0] = "Merkez Kutuphane";
        birimler[1] = "MYO Bilgisayar Lab";
        birimler[2] = "Muhendislik Binasi";
        birimler[3] = "Ogrenci Isleri";
        birimler[4] = "Yemekhane ve Sosyal Alan";
        birimler[5] = "Konferans Salonu";

        // 0 = ayni birim, INF = dogrudan yol yok, pozitif deger = yurume mesafesi (metre)
        int baslangicMatris[BIRIM_SAYISI][BIRIM_SAYISI] = {
            {0,   120, 200, 150, INF, INF},
            {120, 0,   90,  INF, 240, INF},
            {200, 90,  0,   180, INF, 140},
            {150, INF, 180, 0,   110, 220},
            {INF, 240, INF, 110, 0,   130},
            {INF, INF, 140, 220, 130, 0}
        };

        for (int i = 0; i < BIRIM_SAYISI; i++) {
            for (int j = 0; j < BIRIM_SAYISI; j++) {
                matris[i][j] = baslangicMatris[i][j];
            }
        }
    }

    int getBirimSayisi() const { return BIRIM_SAYISI; }

    void birimleriListele() const {
        cout << "\nKampus Birimleri:\n";
        for (int i = 0; i < BIRIM_SAYISI; i++) {
            cout << "  [" << i << "] " << birimler[i] << "\n";
        }
    }

    // Iki boyutlu komsuluk matrisini tablo halinde yazdirir
    void komsulukMatrisiniYazdir() const {
        birimleriListele();
        cout << "\n--- KAMPUS KOMSULUK MATRISI (YURUME MESAFESI - METRE) ---\n";
        cout << left << setw(8) << "Birim";
        for (int j = 0; j < BIRIM_SAYISI; j++) {
            cout << right << setw(7) << ("[" + to_string(j) + "]");
        }
        cout << "\n";

        for (int i = 0; i < BIRIM_SAYISI; i++) {
            cout << left << setw(8) << ("[" + to_string(i) + "]");
            for (int j = 0; j < BIRIM_SAYISI; j++) {
                if (matris[i][j] == INF) {
                    cout << right << setw(7) << "INF";
                } else {
                    cout << right << setw(7) << matris[i][j];
                }
            }
            cout << "\n";
        }
    }

    // BFS: Genislik Oncelikli Arama
    void bfsGezin(int baslangic) const {
        if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
            cout << "[HATA] Gecersiz kampus birimi indeksi.\n";
            return;
        }

        bool ziyaretEdildi[BIRIM_SAYISI] = {false};
        queue<int> q;

        ziyaretEdildi[baslangic] = true;
        q.push(baslangic);

        cout << "\n--- BFS GEZINME SIRASI (Baslangic: " << birimler[baslangic] << ") ---\n";
        bool ilk = true;
        while (!q.empty()) {
            int aktif = q.front();
            q.pop();

            if (!ilk) {
                cout << " -> ";
            }
            cout << "[" << aktif << "] " << birimler[aktif];
            ilk = false;

            for (int komsu = 0; komsu < BIRIM_SAYISI; komsu++) {
                if (aktif != komsu && matris[aktif][komsu] != INF && !ziyaretEdildi[komsu]) {
                    ziyaretEdildi[komsu] = true;
                    q.push(komsu);
                }
            }
        }
        cout << "\n";
    }

    // DFS yardimci fonksiyonu
    void dfsRekursif(int aktif, bool ziyaretEdildi[], bool& ilk) const {
        ziyaretEdildi[aktif] = true;
        if (!ilk) {
            cout << " -> ";
        }
        cout << "[" << aktif << "] " << birimler[aktif];
        ilk = false;

        for (int komsu = 0; komsu < BIRIM_SAYISI; komsu++) {
            if (aktif != komsu && matris[aktif][komsu] != INF && !ziyaretEdildi[komsu]) {
                dfsRekursif(komsu, ziyaretEdildi, ilk);
            }
        }
    }

    // DFS: Derinlik Oncelikli Arama
    void dfsGezin(int baslangic) const {
        if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
            cout << "[HATA] Gecersiz kampus birimi indeksi.\n";
            return;
        }

        bool ziyaretEdildi[BIRIM_SAYISI] = {false};
        bool ilk = true;

        cout << "\n--- DFS GEZINME SIRASI (Baslangic: " << birimler[baslangic] << ") ---\n";
        dfsRekursif(baslangic, ziyaretEdildi, ilk);
        cout << "\n";
    }

    // Dijkstra: En kisa mesafe ve izlenen rota
    void dijkstraEnKisaRota(int baslangic, int hedef) const {
        if (baslangic < 0 || baslangic >= BIRIM_SAYISI ||
            hedef < 0 || hedef >= BIRIM_SAYISI) {
            cout << "[HATA] Gecersiz baslangic veya hedef birim indeksi.\n";
            return;
        }

        int mesafe[BIRIM_SAYISI];
        int onceki[BIRIM_SAYISI];
        bool kesinlesmis[BIRIM_SAYISI];

        for (int i = 0; i < BIRIM_SAYISI; i++) {
            mesafe[i] = INF;
            onceki[i] = -1;
            kesinlesmis[i] = false;
        }
        mesafe[baslangic] = 0;

        for (int sayac = 0; sayac < BIRIM_SAYISI; sayac++) {
            int u = -1;
            int enKucuk = INF;
            for (int i = 0; i < BIRIM_SAYISI; i++) {
                if (!kesinlesmis[i] && mesafe[i] < enKucuk) {
                    enKucuk = mesafe[i];
                    u = i;
                }
            }

            if (u == -1 || u == hedef) {
                break;
            }
            kesinlesmis[u] = true;

            for (int v = 0; v < BIRIM_SAYISI; v++) {
                if (!kesinlesmis[v] && matris[u][v] != INF && mesafe[u] != INF) {
                    if (mesafe[u] + matris[u][v] < mesafe[v]) {
                        mesafe[v] = mesafe[u] + matris[u][v];
                        onceki[v] = u;
                    }
                }
            }
        }

        cout << "\n--- DIJKSTRA EN KISA ROTA ANALIZI ---\n";
        cout << "Baslangic: " << birimler[baslangic] << "\n";
        cout << "Hedef    : " << birimler[hedef] << "\n";

        if (mesafe[hedef] == INF) {
            cout << "Sonuc: Iki birim arasinda ulasilabilir rota bulunamadi.\n";
            return;
        }

        vector<int> rota;
        for (int adim = hedef; adim != -1; adim = onceki[adim]) {
            rota.push_back(adim);
        }
        reverse(rota.begin(), rota.end());

        cout << "En Kisa Mesafe: " << mesafe[hedef] << " metre\n";
        cout << "Izlenen Rota  : ";
        for (size_t i = 0; i < rota.size(); i++) {
            if (i > 0) {
                cout << " -> ";
            }
            cout << birimler[rota[i]];
        }
        cout << "\n";
    }
};

// ============================================================================
// GIRIS YARDIMCILARI VE ORNEK VERI YUKLEYICI
// ============================================================================

int tamSayiOku(const string& mesaj) {
    int deger;
    while (true) {
        cout << mesaj;
        if (cin >> deger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        }
        cout << "[HATA] Lutfen gecerli bir tam sayi giriniz.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string satirOku(const string& mesaj) {
    string girdi;
    cout << mesaj;
    getline(cin, girdi);
    while (girdi.empty()) {
        cout << "[HATA] Alan bos birakilamaz. Tekrar giriniz: ";
        getline(cin, girdi);
    }
    return girdi;
}

void ornekVerileriYukle(Modul1Yonetici& m1, Modul2Yonetici& m2) {
    m1.kitapSonaEkle({103, "Veri Yapilari ve Algoritmalar", "A. Yilmaz", 420});
    m1.kitapSonaEkle({101, "C++ Programlama Temelleri", "E. Kaya", 310});
    m1.kitapSonaEkle({105, "Isletim Sistemleri", "M. Demir", 540});
    m1.kitapSonaEkle({102, "Bilgisayar Aglari", "S. Arslan", 275});
    m1.kitapSonaEkle({104, "Veritabani Sistemleri", "Z. Celik", 385});

    m1.duyuruEkle({1, "Final Teslimi", "BLP 205 proje teslim tarihi 6 Aralik 2026'dir."});
    m1.duyuruEkle({2, "Kutuphane Saati", "Final doneminde Merkez Kutuphane 22:00'ye kadar aciktir."});
    m1.duyuruEkle({3, "Laboratuvar Duyurusu", "MYO Bilgisayar Lab sunumlari pazartesi baslayacaktir."});

    m2.enqueue({"240101011", "Ali Demir", "Veri Yapilari ve Algoritmalar"});
    m2.enqueue({"240101024", "Ayse Yilmaz", "Isletim Sistemleri"});
    m2.enqueue({"240101039", "Mehmet Kaya", "C++ Programlama Temelleri"});

    cout << "\n[OK] Tum moduller icin ornek veriler basariyla bellege yuklendi!\n";
}

// ============================================================================
// ALT MENULER VE HIZLI TAM DEMO
// ============================================================================

void modul1Menu(Modul1Yonetici& m1, Modul2Yonetici& m2) {
    const string DOSYA_ADI = "katalog_kayitlari.txt";
    int secim = -1;
    do {
        cout << "\n[MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI]\n";
        cout << "1. Kitap Basa Ekle (Cift Yonlu Bagli Liste)\n";
        cout << "2. Kitap Sona Ekle (Cift Yonlu Bagli Liste)\n";
        cout << "3. Kitap Araya Ekle (Hedef ID Oncesine)\n";
        cout << "4. Kitap Sil (ID ile)\n";
        cout << "5. Kitaplari Bastan Sona Listele (next ile Ileri)\n";
        cout << "6. Kitaplari Sondan Basa Listele (prev ile Ters)\n";
        cout << "7. Katalog Istatistik Analizi (Toplam, Ortalama, Min, Max, Filtre)\n";
        cout << "8. Dairesel Bagli Liste Duyuru Panosunu Goruntule / Ekle\n";
        cout << "9. Katalogu Dosyaya Yaz (ofstream) ve Dosyadan Oku (ifstream)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        switch (secim) {
            case 1: {
                Kitap k;
                k.id = tamSayiOku("Kitap ID: ");
                k.baslik = satirOku("Kitap Adi: ");
                k.yazar = satirOku("Yazar Adi: ");
                k.sayfaSayisi = tamSayiOku("Sayfa Sayisi: ");
                if (k.sayfaSayisi <= 0) {
                    cout << "[HATA] Sayfa sayisi pozitif olmalidir.\n";
                    break;
                }
                if (m1.kitapBasaEkle(k)) {
                    m2.push("Modul 1: Kitap basa eklendi (ID: " + to_string(k.id) + ")");
                }
                break;
            }
            case 2: {
                Kitap k;
                k.id = tamSayiOku("Kitap ID: ");
                k.baslik = satirOku("Kitap Adi: ");
                k.yazar = satirOku("Yazar Adi: ");
                k.sayfaSayisi = tamSayiOku("Sayfa Sayisi: ");
                if (k.sayfaSayisi <= 0) {
                    cout << "[HATA] Sayfa sayisi pozitif olmalidir.\n";
                    break;
                }
                if (m1.kitapSonaEkle(k)) {
                    m2.push("Modul 1: Kitap sona eklendi (ID: " + to_string(k.id) + ")");
                }
                break;
            }
            case 3: {
                int hedefId = tamSayiOku("Hangi Kitap ID'sinden once eklensin: ");
                Kitap k;
                k.id = tamSayiOku("Yeni Kitap ID: ");
                k.baslik = satirOku("Kitap Adi: ");
                k.yazar = satirOku("Yazar Adi: ");
                k.sayfaSayisi = tamSayiOku("Sayfa Sayisi: ");
                if (k.sayfaSayisi <= 0) {
                    cout << "[HATA] Sayfa sayisi pozitif olmalidir.\n";
                    break;
                }
                if (m1.kitapArayaEkleOncesine(hedefId, k)) {
                    m2.push("Modul 1: ID " + to_string(k.id) + " araya eklendi (hedef: " + to_string(hedefId) + ")");
                }
                break;
            }
            case 4: {
                int silId = tamSayiOku("Silinecek Kitap ID: ");
                if (m1.kitapSilById(silId)) {
                    m2.push("Modul 1: Kitap silindi (ID: " + to_string(silId) + ")");
                }
                break;
            }
            case 5:
                m1.bastanSonaListele();
                break;
            case 6:
                m1.sondanBasaListele();
                break;
            case 7: {
                int esik = tamSayiOku("Filtre icin sayfa esigini giriniz: ");
                m1.katalogAnalizi(esik);
                break;
            }
            case 8: {
                m1.duyurulariTamTurYazdir();
                int ekleMi = tamSayiOku("Yeni duyuru eklemek ister misiniz? (1: Evet, 0: Hayir): ");
                if (ekleMi == 1) {
                    Duyuru d;
                    d.id = tamSayiOku("Duyuru ID: ");
                    d.baslik = satirOku("Duyuru Basligi: ");
                    d.icerik = satirOku("Duyuru Icerigi: ");
                    m1.duyuruEkle(d);
                    m2.push("Modul 1: Duyuru eklendi (ID: " + to_string(d.id) + ")");
                }
                break;
            }
            case 9:
                if (m1.dosyayaYaz(DOSYA_ADI)) {
                    m1.dosyadanOkuVeGoster(DOSYA_ADI);
                }
                break;
            case 0:
                cout << "[BILGI] Ana menuye donuluyor.\n";
                break;
            default:
                cout << "[HATA] Gecersiz secim. Lutfen 0-9 arasinda bir deger giriniz.\n";
                break;
        }
    } while (secim != 0);
}

void modul2Menu(Modul2Yonetici& m2) {
    int secim = -1;
    do {
        cout << "\n[MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)]\n";
        cout << "1. Odunc Sirasina Ogrenci Ekle (Queue Enqueue)\n";
        cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue Dequeue)\n";
        cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n";
        cout << "4. Islem Gecmisi Yiginini Goruntule (Stack LIFO)\n";
        cout << "5. En Son Yapilan Islemi Gor (Stack Peek/Top)\n";
        cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack Pop/Undo)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        switch (secim) {
            case 1: {
                OgrenciTalebi t;
                t.ogrenciNo = satirOku("Ogrenci No: ");
                t.adSoyad = satirOku("Ogrenci Ad Soyad: ");
                t.kitapAdi = satirOku("Talep Edilen Kitap: ");
                m2.enqueue(t);
                break;
            }
            case 2: {
                OgrenciTalebi cikan;
                if (m2.dequeue(cikan)) {
                    cout << "[OK] Hizmet verildi: " << cikan.adSoyad
                         << " (" << cikan.ogrenciNo << ") -> '" << cikan.kitapAdi
                         << "' odunc verildi ve kuyruktan cikarildi.\n";
                }
                break;
            }
            case 3:
                m2.queueListele();
                break;
            case 4:
                m2.stackListele();
                break;
            case 5: {
                string ust;
                if (m2.peek(ust)) {
                    cout << "[PEEK / TOP] En son islem: " << ust << "\n";
                } else {
                    cout << "[BILGI] Yigin (Stack) su anda bos.\n";
                }
                break;
            }
            case 6: {
                string geriAlinan;
                if (m2.pop(geriAlinan)) {
                    cout << "[POP / UNDO] Yigindan cikarilan islem: " << geriAlinan << "\n";
                } else {
                    cout << "[UYARI] Yigin (Stack) bos, geri alinacak islem yok.\n";
                }
                break;
            }
            case 0:
                cout << "[BILGI] Ana menuye donuluyor.\n";
                break;
            default:
                cout << "[HATA] Gecersiz secim. Lutfen 0-6 arasinda bir deger giriniz.\n";
                break;
        }
    } while (secim != 0);
}

void modul3Menu(Modul1Yonetici& m1) {
    int secim = -1;
    do {
        cout << "\n[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]\n";
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n";
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        switch (secim) {
            case 1: {
                vector<Kitap> dizi = Modul3Yonetici::bagliListedenDiziyeAktar(m1.getBas());
                if (dizi.empty()) {
                    cout << "[BILGI] Siralanacak kitap kaydi bulunamadi.\n";
                    break;
                }
                long long bKars = 0, bTakas = 0;
                long long iKars = 0, iKaydirma = 0;
                Modul3Yonetici::bubbleSortSayfa(dizi, bKars, bTakas);
                Modul3Yonetici::insertionSortSayfa(dizi, iKars, iKaydirma);
                cout << "\n--- OZET KARSILASTIRMA ---\n";
                cout << "Bubble Sort    -> Karsilastirma: " << bKars << ", Takas: " << bTakas << "\n";
                cout << "Insertion Sort -> Karsilastirma: " << iKars << ", Kaydirma: " << iKaydirma << "\n";
                break;
            }
            case 2: {
                vector<Kitap> dizi = Modul3Yonetici::bagliListedenDiziyeAktar(m1.getBas());
                if (dizi.empty()) {
                    cout << "[BILGI] Siralanacak veya aranacak kitap kaydi bulunamadi.\n";
                    break;
                }
                long long qKars = 0, qTakas = 0;
                Modul3Yonetici::quickSortId(dizi, qKars, qTakas);
                int arananId = tamSayiOku("Binary Search ile aranacak Kitap ID: ");
                Modul3Yonetici::binarySearchId(dizi, arananId);
                break;
            }
            case 0:
                cout << "[BILGI] Ana menuye donuluyor.\n";
                break;
            default:
                cout << "[HATA] Gecersiz secim. Lutfen 0-2 arasinda bir deger giriniz.\n";
                break;
        }
    } while (secim != 0);
}

void modul4Menu(Modul4Yonetici& m4) {
    int secim = -1;
    do {
        cout << "\n[MODUL 4: GRAF (GRAPH) VERI YAPISI & KAMPUS ROTA ANALIZI]\n";
        cout << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n";
        cout << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n";
        cout << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n";
        cout << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n";
        cout << "0. Ana Menuye Don\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        switch (secim) {
            case 1:
                m4.komsulukMatrisiniYazdir();
                break;
            case 2: {
                m4.birimleriListele();
                int bas = tamSayiOku("BFS baslangic birimi indeksi: ");
                m4.bfsGezin(bas);
                break;
            }
            case 3: {
                m4.birimleriListele();
                int bas = tamSayiOku("DFS baslangic birimi indeksi: ");
                m4.dfsGezin(bas);
                break;
            }
            case 4: {
                m4.birimleriListele();
                int bas = tamSayiOku("Baslangic birim indeksi: ");
                int hedef = tamSayiOku("Hedef birim indeksi: ");
                m4.dijkstraEnKisaRota(bas, hedef);
                break;
            }
            case 0:
                cout << "[BILGI] Ana menuye donuluyor.\n";
                break;
            default:
                cout << "[HATA] Gecersiz secim. Lutfen 0-4 arasinda bir deger giriniz.\n";
                break;
        }
    } while (secim != 0);
}

void hizliTamDemo(Modul1Yonetici& m1, Modul2Yonetici& m2, Modul4Yonetici& m4) {
    cout << "\n================ HIZLI TAM DEMO BASLATILDI ================\n";
    m1.bastanSonaListele();
    m1.sondanBasaListele();
    m1.katalogAnalizi(350);
    m1.duyurulariTamTurYazdir();
    m1.dosyayaYaz("katalog_kayitlari.txt");
    m1.dosyadanOkuVeGoster("katalog_kayitlari.txt");

    m2.queueListele();
    OgrenciTalebi verilen;
    if (m2.dequeue(verilen)) {
        cout << "[DEMO DEQUEUE] " << verilen.adSoyad << " -> " << verilen.kitapAdi << "\n";
    }
    m2.stackListele();

    vector<Kitap> dizi = Modul3Yonetici::bagliListedenDiziyeAktar(m1.getBas());
    long long k1 = 0, t1 = 0, k2 = 0, s2 = 0, k3 = 0, t3 = 0;
    Modul3Yonetici::bubbleSortSayfa(dizi, k1, t1);
    Modul3Yonetici::insertionSortSayfa(dizi, k2, s2);
    Modul3Yonetici::quickSortId(dizi, k3, t3);
    Modul3Yonetici::binarySearchId(dizi, 102);
    Modul3Yonetici::binarySearchId(dizi, 999);

    m4.komsulukMatrisiniYazdir();
    m4.bfsGezin(0);
    m4.dfsGezin(0);
    m4.dijkstraEnKisaRota(0, 4);
    cout << "\n================ HIZLI TAM DEMO TAMAMLANDI ================\n";
}

// ============================================================================
// ANA PROGRAM
// ============================================================================

int main() {
    Modul1Yonetici m1;
    Modul2Yonetici m2;
    Modul4Yonetici m4;

    ornekVerileriYukle(m1, m2);

    int secim = -1;
    do {
        cout << "\n==========================================================\n";
        cout << "DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI FINAL PROJESI\n";
        cout << "KAMPUS KUTUPHANE VE OGRENCI HIZMETLERI OTOMASYONU (C++11)\n";
        cout << "==========================================================\n";
        cout << "[1] MODUL 1 (1. Ogrenci): Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya\n";
        cout << "[2] MODUL 2 (2. Ogrenci): Yigin (Stack Undo) ve Kuyruk (Queue Sira)\n";
        cout << "[3] MODUL 3 (3. Ogrenci): Siralama ve Arama Algoritmalari\n";
        cout << "[4] MODUL 4 (4. Ogrenci): Graf (Graph Matris, BFS, DFS, En Kisa Yol)\n";
        cout << "[5] HIZLI TAM DEMO: 4 Modulun Tum Fonksiyonlarini Sirayla Calistir\n";
        cout << "[0] Bellegi Temizle (delete) ve Cikis\n";
        secim = tamSayiOku("Seciminiz: ");

        switch (secim) {
            case 1:
                modul1Menu(m1, m2);
                break;
            case 2:
                modul2Menu(m2);
                break;
            case 3:
                modul3Menu(m1);
                break;
            case 4:
                modul4Menu(m4);
                break;
            case 5:
                hizliTamDemo(m1, m2, m4);
                break;
            case 0:
                m1.bellekTemizle();
                m2.bellekTemizle();
                cout << "[OK] Dinamik bellek dugumleri (delete) temizlendi. Program kapatiliyor.\n";
                break;
            default:
                cout << "[HATA] Gecersiz secim. Lutfen 0-5 arasinda bir deger giriniz.\n";
                break;
        }
    } while (secim != 0);

    return 0;
}