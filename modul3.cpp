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
