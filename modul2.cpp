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
