#include <iostream>
#include <string>
#include "katalog.h"

using namespace std;

// ============================================================================
// INISIALISASI & PENGECEKAN QUEUE / STACK
// MODUL 3: QUEUE - WATCHLIST / ANTREAN TONTONAN [PIC: Syahrul]
// ============================================================================
// ============================================================================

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

// ============================================================================
// MODUL 3A: QUEUE (FIFO) - WATCHLIST / ANTREAN TONTONAN
// ============================================================================

// Menambahkan judul film ke bagian belakang antrean (Enqueue)
void enqueueWatchlist(WatchlistQueue &Q, string judulFilm) {
    QueueNode* baru = new QueueNode{judulFilm, nullptr};
    if (isQueueEmpty(Q)) {
        Q.front = baru;
        Q.rear = baru;
    } else {
        Q.rear->next = baru;
        Q.rear = baru;
    }
    cout << "[+] Film \"" << judulFilm << "\" berhasil masuk ke antrean Watchlist.\n";
}

// Mengeluarkan film paling depan dari antrean untuk ditonton (Dequeue)
string dequeueWatchlist(WatchlistQueue &Q) {
    if (isQueueEmpty(Q)) {
        return "";
    }
    QueueNode* temp = Q.front;
    string judulDitonton = temp->judulFilm;
    Q.front = Q.front->next;
    if (Q.front == nullptr) {
        Q.rear = nullptr;
    }
    delete temp;
    return judulDitonton;
}

// Menampilkan seluruh isi antrean Watchlist dari depan ke belakang
void tampilWatchlist(WatchlistQueue Q) {
    if (isQueueEmpty(Q)) {
        cout << "[!] Antrean Watchlist saat ini kosong.\n";
        return;
    }
    QueueNode* curr = Q.front;
    int nomor = 1;
    cout << "--- DAFTAR ANTREAN WATCHLIST (FRONT -> REAR) ---\n";
    while (curr != nullptr) {
        cout << nomor++ << ". " << curr->judulFilm << "\n";
        curr = curr->next;
    }
}

// ============================================================================
// MODUL 3B: STACK (LIFO) - WATCH HISTORY / RIWAYAT TONTONAN
// ============================================================================

// Menambahkan film ke puncak tumpukan riwayat (Push)
void pushHistory(StackNode* &top, string judulFilm) {
    StackNode* baru = new StackNode{judulFilm, top};
    top = baru;
}

// Menghapus/mengambil film terakhir dari puncak riwayat untuk Undo (Pop)
string popHistory(StackNode* &top) {
    if (isStackEmpty(top)) {
        return "";
    }
    StackNode* temp = top;
    string judulTerakhir = temp->judulFilm;
    top = top->next;
    delete temp;
    return judulTerakhir;
}

// Menampilkan riwayat tontonan dari yang paling baru ditonton (Top -> Bottom)
void tampilHistory(StackNode* top) {
    if (isStackEmpty(top)) {
        cout << "[!] Riwayat tontonan (Watch History) masih kosong.\n";
        return;
    }
    StackNode* curr = top;
    int nomor = 1;
    cout << "--- RIWAYAT TONTONAN TERAKHIR (TOP -> BOTTOM) ---\n";
    while (curr != nullptr) {
        cout << nomor++ << ". " << curr->judulFilm << "\n";
        curr = curr->next;
    }
}

// ============================================================================
// MODUL 4: PENGOLAHAN STATISTIKA DASAR PADA BST
// MODUL 4: STACK - WATCH HISTORY / RIWAYAT TONTONAN [PIC: Mirza]
// ============================================================================

// Menghitung total jumlah film yang tersimpan di katalog (Counting)
int hitungTotalFilm(FilmNode* root) {
    if (root == nullptr) return 0;
    return 1 + hitungTotalFilm(root->left) + hitungTotalFilm(root->right);
}

// Menjumlahkan seluruh rating film untuk kebutuhan perhitungan rata-rata (Average)
float hitungTotalRating(FilmNode* root) {
    if (root == nullptr) return 0.0f;
    return root->rating + hitungTotalRating(root->left) + hitungTotalRating(root->right);
}

// Mencari film dengan durasi terpendek (Min) dan terpanjang (Max)
void cariMinMaxDurasi(FilmNode* root, FilmNode* &minFilm, FilmNode* &maxFilm) {
    if (root == nullptr) return;

    if (minFilm == nullptr || root->durasi < minFilm->durasi) {
        minFilm = root;
    }
    if (maxFilm == nullptr || root->durasi > maxFilm->durasi) {
        maxFilm = root;
    }

    cariMinMaxDurasi(root->left, minFilm, maxFilm);
    cariMinMaxDurasi(root->right, minFilm, maxFilm);
}

// Mencari film dengan rating terendah (Min) dan tertinggi (Max)
void cariMinMaxRating(FilmNode* root, FilmNode* &minFilm, FilmNode* &maxFilm) {
    if (root == nullptr) return;

    if (minFilm == nullptr || root->rating < minFilm->rating) {
        minFilm = root;
    }
    if (maxFilm == nullptr || root->rating > maxFilm->rating) {
        maxFilm = root;
    }

    cariMinMaxRating(root->left, minFilm, maxFilm);
    cariMinMaxRating(root->right, minFilm, maxFilm);
}
