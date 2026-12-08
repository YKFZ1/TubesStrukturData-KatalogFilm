#ifndef KATALOG_H
#define KATALOG_H

#include <iostream>
#include <string>
using namespace std;

// ============================================================================
// 1. MULTIPLE LINKED LIST (CHILD NODE) - Menyimpan Daftar Aktor per Film
// ============================================================================
struct AktorNode {
    string namaAktor;
    AktorNode* next;
};

// ============================================================================
// 2. BINARY SEARCH TREE (PARENT NODE) - Menyimpan Data Utama Film
// ============================================================================
struct FilmNode {
    string judul;           // Primary key BST (unik, diurutkan secara alfabetis)
    string genre;           // Genre utama film (Action, Drama, Sci-Fi, dll.)
    int tahunRilis;         // Tahun rilis film
    int durasi;             // Durasi film dalam satuan menit
    float rating;           // Rating film (skala 0.0 - 10.0)
    
    AktorNode* headAktor;   // Pointer ke Child List (Relasi Multiple Linked List)
    FilmNode* left;         // Subtree kiri (judul lebih kecil secara alfabet)
    FilmNode* right;        // Subtree kanan (judul lebih besar secara alfabet)
};

// ============================================================================
// 3. QUEUE (FIFO) - Menyimpan Daftar Antrean Tontonan (Watchlist)
// ============================================================================
struct QueueNode {
    string judulFilm;
    QueueNode* next;
};

struct WatchlistQueue {
    QueueNode* front;       // Elemen paling depan (pertama masuk, pertama ditonton)
    QueueNode* rear;        // Elemen paling belakang (terakhir masuk)
};

// ============================================================================
// 4. STACK (LIFO) - Menyimpan Riwayat Film yang Sudah Ditonton (Watch History)
// ============================================================================
struct StackNode {
    string judulFilm;
    StackNode* next;
};

// ============================================================================
// DEKLARASI PROTOTYPE FUNGSI (Akan diisi pada tahap implementasi modul)
// ============================================================================

// Inisialisasi Struktur Data
void initQueue(WatchlistQueue &Q);
bool isQueueEmpty(WatchlistQueue Q);
bool isStackEmpty(StackNode* top);

// Modul 1: BST (CRUD & Traversal Film)
FilmNode* createFilmNode(string judul, string genre, int tahun, int durasi, float rating);
FilmNode* insertFilm(FilmNode* root, string judul, string genre, int tahun, int durasi, float rating);
FilmNode* searchFilm(FilmNode* root, string judul);
void tampilInOrder(FilmNode* root);
void tampilPreOrder(FilmNode* root);
void tampilPostOrder(FilmNode* root);
void tampilLevelOrder(FilmNode* root);
FilmNode* deleteFilm(FilmNode* root, string judul);

// Modul 2: MLL (Manajemen Aktor pada Film)
void tambahAktor(FilmNode* film, string namaAktor);
void hapusAktor(FilmNode* film, string namaAktor);
void cariFilmByAktor(FilmNode* root, string namaAktor, bool &ditemukan);

// Modul 3: Queue & Stack (Watchlist & Watch History)
void enqueueWatchlist(WatchlistQueue &Q, string judulFilm);
string dequeueWatchlist(WatchlistQueue &Q);
void tampilWatchlist(WatchlistQueue Q);

void pushHistory(StackNode* &top, string judulFilm);
string popHistory(StackNode* &top);
void tampilHistory(StackNode* top);

// Modul 4: Statistika Dasar
int hitungTotalFilm(FilmNode* root);
float hitungTotalRating(FilmNode* root);
void cariMinMaxDurasi(FilmNode* root, FilmNode* &minFilm, FilmNode* &maxFilm);
void cariMinMaxRating(FilmNode* root, FilmNode* &minFilm, FilmNode* &maxFilm);

#endif