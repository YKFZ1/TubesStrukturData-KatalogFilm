#ifndef KATALOG_H
#define KATALOG_H

#include <string>
using namespace std;

// ============================================================================
// DEFINISI STRUKTUR DATA
// ============================================================================

// [PIC: Adib - Multiple Linked List (Child Node)]
struct AktorNode {
    string namaAktor;
    AktorNode* next;
};

// [PIC: Rachmadiaz - Binary Search Tree (Parent Node)]
struct FilmNode {
    string judul;
    string genre;
    int tahunRilis;
    int durasi;
    float rating;
    AktorNode* headAktor; // Pointer penghubung ke MLL (Adib)
    FilmNode* left;
    FilmNode* right;
};

// [PIC: Syahrul - Queue (Antrean Watchlist)]
struct QueueNode {
    string judulFilm;
    QueueNode* next;
};

struct WatchlistQueue {
    QueueNode* front;
    QueueNode* rear;
};

// [PIC: Mirza - Stack (Riwayat Tontonan / Watch History)]
struct StackNode {
    string judulFilm;
    StackNode* next;
};

// ============================================================================
// DEKLARASI FUNGSI PER MODUL
// ============================================================================

// --- Modul 1: Binary Search Tree [PIC: Rachmadiaz] ---
FilmNode* createFilmNode(string judul, string genre, int tahun, int durasi, float rating);
FilmNode* insertFilm(FilmNode* root, string judul, string genre, int tahun, int durasi, float rating);
FilmNode* searchFilm(FilmNode* root, string judul);
void cetakDetailFilm(FilmNode* film);
void tampilInOrder(FilmNode* root);
void tampilPreOrder(FilmNode* root);
void tampilPostOrder(FilmNode* root);
void tampilLevelOrder(FilmNode* root);
FilmNode* deleteFilm(FilmNode* root, string judul);

// --- Modul 2: Multiple Linked List [PIC: Adib] ---
void tambahAktor(FilmNode* film, string namaAktor);
void hapusAktor(FilmNode* film, string namaAktor);
void cariFilmByAktor(FilmNode* root, string namaAktor, bool &ditemukan);

// --- Modul 3: Queue [PIC: Syahrul] ---
void initQueue(WatchlistQueue &Q);
bool isQueueEmpty(WatchlistQueue Q);
void enqueueWatchlist(WatchlistQueue &Q, string judulFilm);
string dequeueWatchlist(WatchlistQueue &Q);
void tampilWatchlist(WatchlistQueue Q);

// --- Modul 4: Stack [PIC: Mirza] ---
bool isStackEmpty(StackNode* top);
void pushHistory(StackNode* &top, string judulFilm);
string popHistory(StackNode* &top);
void tampilHistory(StackNode* top);

// --- Modul 5: Statistik & Integrasi [PIC: Rachmadiaz & Tim] ---
int hitungTotalFilm(FilmNode* root);
float hitungTotalRating(FilmNode* root);
void cariMinMaxDurasi(FilmNode* root, FilmNode* &minFilm, FilmNode* &maxFilm);
void cariMinMaxRating(FilmNode* root, FilmNode* &minFilm, FilmNode* &maxFilm);

#endif
