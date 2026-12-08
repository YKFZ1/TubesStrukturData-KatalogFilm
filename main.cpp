#include <iostream>
#include <string>
#include <iomanip>
#include "katalog.h"
#include "bst_mll.cpp"
#include "queue_stack_stat.cpp"

using namespace std;

// Fungsi membersihkan layar CMD
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
//data dummy
void muatDataAwal(FilmNode* &root, WatchlistQueue &Q, StackNode* &top) {
    root = insertFilm(root, "Inception", "Sci-Fi", 2010, 148, 8.8);
    root = insertFilm(root, "Interstellar", "Sci-Fi", 2014, 169, 8.7);
    root = insertFilm(root, "Avengers: Endgame", "Action", 2019, 181, 8.4);
    root = insertFilm(root, "Parasite", "Thriller", 2019, 132, 8.5);
    root = insertFilm(root, "The Dark Knight", "Action", 2008, 152, 9.0);
    root = insertFilm(root, "Dead Poets Society", "Drama", 1989, 128, 8.1);

    // Menambahkan relasi aktor (Multiple Linked List)
    tambahAktor(searchFilm(root, "Inception"), "Leonardo DiCaprio");
    tambahAktor(searchFilm(root, "Inception"), "Cillian Murphy");
    tambahAktor(searchFilm(root, "Interstellar"), "Matthew McConaughey");
    tambahAktor(searchFilm(root, "Interstellar"), "Anne Hathaway");
    tambahAktor(searchFilm(root, "The Dark Knight"), "Christian Bale");
    tambahAktor(searchFilm(root, "The Dark Knight"), "Heath Ledger");
    tambahAktor(searchFilm(root, "Avengers: Endgame"), "Robert Downey Jr.");
    tambahAktor(searchFilm(root, "Parasite"), "Song Kang-ho");
    tambahAktor(searchFilm(root, "Dead Poets Society"), "Robin Williams");
    tambahAktor(searchFilm(root, "Dead Poets Society"), "Ethan Hawke");

    // Mengisi contoh awal Watchlist (Queue) & History (Stack)
    enqueueWatchlist(Q, "Interstellar");
    enqueueWatchlist(Q, "Dead Poets Society");
    pushHistory(top, "The Dark Knight");
}

int main() {
    FilmNode* rootCatalog = nullptr;
    WatchlistQueue watchlist;
    initQueue(watchlist);
    StackNode* historyTop = nullptr;

    // Muat data awal secara otomatis
    muatDataAwal(rootCatalog, watchlist, historyTop);

    int pilihanMenu;

    do {
        clearScreen();
        cout << "====================================================\n";
        cout << "       SISTEM MANAJEMEN KATALOG FILM KELOMPOK 2     \n";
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

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihanMenu = -1;
        }

        switch (pilihanMenu) {
            case 1: {
                int sub;
                cout << "\n--- MENU KATALOG FILM (BST) ---\n";
                cout << "1. Tambah Film Baru (Create)\n";
                cout << "2. Tampilkan Katalog (In-Order / A-Z)\n";
                cout << "3. Tampilkan Katalog (Pre-Order)\n";
                cout << "4. Tampilkan Katalog (Post-Order)\n";
                cout << "5. Tampilkan Katalog (Level-Order)\n";
                cout << "6. Cari Film berdasarkan Judul (Search)\n";
                cout << "7. Update Data Film (Edit Durasi & Rating)\n";
                cout << "8. Hapus Film dari Katalog (Delete)\n";
                cout << "Pilih aksi (1-8): ";
                cin >> sub;
                cin.ignore();

                if (sub == 1) {
                    string judul, genre;
                    int tahun, durasi;
                    float rating;
                    cout << "Judul Film    : "; getline(cin, judul);
                    cout << "Genre         : "; getline(cin, genre);
                    cout << "Tahun Rilis   : "; cin >> tahun;
                    cout << "Durasi (menit): "; cin >> durasi;
                    cout << "Rating (0-10) : "; cin >> rating;
                    rootCatalog = insertFilm(rootCatalog, judul, genre, tahun, durasi, rating);
                    cout << "[+] Proses tambah film selesai.\n";
                } else if (sub == 2) {
                    cout << "\n--- KATALOG FILM (IN-ORDER / URUT ABJAD) ---\n";
                    if (rootCatalog == nullptr) cout << "Katalog kosong.\n";
                    else tampilInOrder(rootCatalog);
                } else if (sub == 3) {
                    cout << "\n--- KATALOG FILM (PRE-ORDER) ---\n";
                    if (rootCatalog == nullptr) cout << "Katalog kosong.\n";
                    else tampilPreOrder(rootCatalog);
                } else if (sub == 4) {
                    cout << "\n--- KATALOG FILM (POST-ORDER) ---\n";
                    if (rootCatalog == nullptr) cout << "Katalog kosong.\n";
                    else tampilPostOrder(rootCatalog);
                } else if (sub == 5) {
                    cout << "\n--- KATALOG FILM (LEVEL-ORDER) ---\n";
                    if (rootCatalog == nullptr) cout << "Katalog kosong.\n";
                    else tampilLevelOrder(rootCatalog);
                } else if (sub == 6) {
                    string judul;
                    cout << "Masukkan Judul Film yang dicari: ";
                    getline(cin, judul);
                    FilmNode* hasil = searchFilm(rootCatalog, judul);
                    if (hasil != nullptr) {
                        cout << "\n[+] Film Ditemukan:\n";
                        cout << "Judul  : " << hasil->judul << " (" << hasil->tahunRilis << ")\n";
                        cout << "Genre  : " << hasil->genre << "\n";
                        cout << "Durasi : " << hasil->durasi << " menit\n";
                        cout << "Rating : " << hasil->rating << "/10\n";
                    } else {
                        cout << "[!] Film \"" << judul << "\" tidak ditemukan.\n";
                    }
                } else if (sub == 7) {
                    string judul;
                    cout << "Masukkan Judul Film yang ingin diubah: ";
                    getline(cin, judul);
                    FilmNode* target = searchFilm(rootCatalog, judul);
                    if (target != nullptr) {
                        cout << "Durasi baru (menit) [sebelumnya " << target->durasi << "]: ";
                        cin >> target->durasi;
                        cout << "Rating baru (0-10)  [sebelumnya " << target->rating << "]: ";
                        cin >> target->rating;
                        cout << "[+] Data film \"" << judul << "\" berhasil diperbarui.\n";
                    } else {
                        cout << "[!] Film tidak ditemukan.\n";
                    }
                } else if (sub == 8) {
                    string judul;
                    cout << "Masukkan Judul Film yang akan dihapus: ";
                    getline(cin, judul);
                    if (searchFilm(rootCatalog, judul) != nullptr) {
                        rootCatalog = deleteFilm(rootCatalog, judul);
                        cout << "[-] Film \"" << judul << "\" beserta data aktornya berhasil dihapus.\n";
                    } else {
                        cout << "[!] Film tidak ditemukan.\n";
                    }
                }
                break;
            }
            case 2: {
                int sub;
                cout << "\n--- MENU AKTOR FILM (MULTIPLE LINKED LIST) ---\n";
                cout << "1. Tambah Aktor ke Film\n";
                cout << "2. Hapus Aktor dari Film\n";
                cout << "3. Cari Daftar Film berdasarkan Nama Aktor\n";
                cout << "Pilih aksi (1-3): ";
                cin >> sub;
                cin.ignore();

                if (sub == 1) {
                    string judul, aktor;
                    cout << "Judul Film : "; getline(cin, judul);
                    FilmNode* film = searchFilm(rootCatalog, judul);
                    if (film != nullptr) {
                        cout << "Nama Aktor : "; getline(cin, aktor);
                        tambahAktor(film, aktor);
                    } else {
                        cout << "[!] Film \"" << judul << "\" tidak ditemukan di katalog.\n";
                    }
                } else if (sub == 2) {
                    string judul, aktor;
                    cout << "Judul Film : "; getline(cin, judul);
                    FilmNode* film = searchFilm(rootCatalog, judul);
                    if (film != nullptr) {
                        cout << "Nama Aktor yang dihapus: "; getline(cin, aktor);
                        hapusAktor(film, aktor);
                    } else {
                        cout << "[!] Film tidak ditemukan.\n";
                    }
                } else if (sub == 3) {
                    string aktor;
                    cout << "Masukkan Nama Aktor: "; getline(cin, aktor);
                    bool ditemukan = false;
                    cout << "\n--- FILM YANG DIBINTANGI " << aktor << " ---\n";
                    cariFilmByAktor(rootCatalog, aktor, ditemukan);
                    if (!ditemukan) {
                        cout << "[!] Tidak ada film dengan aktor \"" << aktor << "\".\n";
                    }
                }
                break;
            }
            case 3: {
                int sub;
                cout << "\n--- MENU WATCHLIST (QUEUE - FIFO) ---\n";
                cout << "1. Tambah Film ke Antrean Watchlist (Enqueue)\n";
                cout << "2. Tonton Film Terdepan (Dequeue -> Masuk ke History)\n";
                cout << "3. Lihat Daftar Antrean Watchlist\n";
                cout << "Pilih aksi (1-3): ";
                cin >> sub;
                cin.ignore();

                if (sub == 1) {
                    string judul;
                    cout << "Masukkan Judul Film dari Katalog: ";
                    getline(cin, judul);
                    if (searchFilm(rootCatalog, judul) != nullptr) {
                        enqueueWatchlist(watchlist, judul);
                    } else {
                        cout << "[!] Film tidak ada di katalog. Tambahkan ke katalog dulu.\n";
                    }
                } else if (sub == 2) {
                    string ditonton = dequeueWatchlist(watchlist);
                    if (ditonton != "") {
                        pushHistory(historyTop, ditonton);
                        cout << "[>] Sedang menonton: \"" << ditonton << "\".\n";
                        cout << "[+] Otomatis dipindahkan ke Riwayat Tontonan (Stack).\n";
                    } else {
                        cout << "[!] Antrean Watchlist kosong.\n";
                    }
                } else if (sub == 3) {
                    tampilWatchlist(watchlist);
                }
                break;
            }
            case 4: {
                int sub;
                cout << "\n--- MENU RIWAYAT TONTONAN (STACK - LIFO) ---\n";
                cout << "1. Lihat Riwayat Tontonan (Top ke Bottom)\n";
                cout << "2. Hapus / Undo Riwayat Terakhir (Pop)\n";
                cout << "Pilih aksi (1-2): ";
                cin >> sub;
                cin.ignore();

                if (sub == 1) {
                    tampilHistory(historyTop);
                } else if (sub == 2) {
                    string dihapus = popHistory(historyTop);
                    if (dihapus != "") {
                        cout << "[-] Riwayat terakhir \"" << dihapus << "\" telah dihapus (Pop).\n";
                    } else {
                        cout << "[!] Riwayat tontonan sudah kosong.\n";
                    }
                }
                break;
            }
            case 5: {
                cout << "\n--- STATISTIK KATALOG FILM ---\n";
                int totalFilm = hitungTotalFilm(rootCatalog);
                if (totalFilm == 0) {
                    cout << "[!] Katalog film masih kosong.\n";
                } else {
                    float totalRating = hitungTotalRating(rootCatalog);
                    float rataRating = totalRating / totalFilm;

                    FilmNode* minDurasi = nullptr;
                    FilmNode* maxDurasi = nullptr;
                    cariMinMaxDurasi(rootCatalog, minDurasi, maxDurasi);

                    FilmNode* minRating = nullptr;
                    FilmNode* maxRating = nullptr;
                    cariMinMaxRating(rootCatalog, minRating, maxRating);

                    cout << fixed << setprecision(2);
                    cout << "Total Film Terdaftar : " << totalFilm << " film\n";
                    cout << "Rata-rata Rating     : " << rataRating << " / 10.00\n";
                    cout << "Rating Tertinggi     : " << maxRating->judul << " (" << maxRating->rating << ")\n";
                    cout << "Rating Terendah      : " << minRating->judul << " (" << minRating->rating << ")\n";
                    cout << "Durasi Terpanjang    : " << maxDurasi->judul << " (" << maxDurasi->durasi << " menit)\n";
                    cout << "Durasi Terpendek     : " << minDurasi->judul << " (" << minDurasi->durasi << " menit)\n";
                }
                break;
            }
            case 0:
                cout << "\nTerima kasih telah menggunakan Sistem Katalog Film.\n";
                break;
            default:
                cout << "\nPilihan tidak valid. Silakan masukkan angka 0-5.\n";
        }

        if (pilihanMenu != 0) {
            cout << "\nTekan Enter untuk kembali ke menu utama...";
            cin.ignore(1000, '\n');
            cin.get();
        }

    } while (pilihanMenu != 0);

    return 0;
}