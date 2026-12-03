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
