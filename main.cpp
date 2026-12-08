#include <iostream>
#include <string>
#include "katalog.h"

using namespace std;

// Implementasi sementara fungsi inisialisasi agar kerangka bisa langsung di-compile
void initQueue(WatchlistQueue &Q) {
    Q.front = nullptr;
    Q.rear = nullptr;
}

bool isQueueEmpty(WatchlistQueue Q) {
    return Q.front == nullptr;
}

bool isStackEmpty(StackNode* top) {
    return top == nullptr;
}

// Fungsi membersihkan layar CMD
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main() {
    // Inisialisasi akar BST, antrean Watchlist (Queue), dan tumpukan Riwayat (Stack)
    FilmNode* rootCatalog = nullptr;
    WatchlistQueue watchlist;
    initQueue(watchlist);
    StackNode* historyTop = nullptr;

    int pilihanMenu;

    do {
        clearScreen();
        cout << "====================================================\n";
        cout << "       SISTEM MANAJEMEN KATALOG FILM KELOMPOK 2          \n";
        cout << "   [BST | Multiple Linked List | Queue | Stack]     \n";
        cout << "====================================================\n";
        cout << "1. Kelola Katalog Film (BST - CRUD & Traversal)\n";
        cout << "2. Kelola Aktor Film (Multiple Linked List)\n";
        cout << "3. Watchlist / Antrean Tontonan (Queue)\n";
        cout << "4. Riwayat Tontonan / Watch History (Stack)\n";
        cout << "5. Statistik Katalog Film (Count, Min/Max, Avg)\n";
        cout << "0. Keluar Program\n";
        cout << "====================================================\n";
        cout << "Pilih menu (0-5): ";
        cin >> pilihanMenu;

        // Validasi jika input bukan angka
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihanMenu = -1;
        }

        switch (pilihanMenu) {
            case 1:
                cout << "\n[Menu 1: Katalog Film - Siap diisi modul BST]\n";
                // Sub-menu: Tambah, Edit, Hapus, Cari, Tampil In/Pre/Post/Level Order
                break;
            case 2:
                cout << "\n[Menu 2: Aktor Film - Siap diisi modul MLL]\n";
                // Sub-menu: Tambah Aktor ke Film, Hapus Aktor, Cari Film by Aktor
                break;
            case 3:
                cout << "\n[Menu 3: Watchlist - Siap diisi modul Queue]\n";
                // Sub-menu: Enqueue Film, Tonton Film (Dequeue -> Push Stack), Lihat Antrean
                break;
            case 4:
                cout << "\n[Menu 4: Riwayat Tontonan - Siap diisi modul Stack]\n";
                // Sub-menu: Lihat Riwayat (Top to Bottom), Undo Riwayat (Pop)
                break;
            case 5:
                cout << "\n[Menu 5: Statistik - Siap diisi modul Statistika]\n";
                // Menampilkan Total Film, Rata-rata Rating, Durasi & Rating Min/Max
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan Sistem Katalog Film.\n";
                break;
            default:
                cout << "\nPilihan tidak valid. Silakan masukkan angka 0-5.\n";
        }

        if (pilihanMenu != 0) {
            cout << "\nTekan Enter untuk kembali ke menu utama...";
            cin.ignore();
            cin.get();
        }

    } while (pilihanMenu != 0);

    return 0;
}