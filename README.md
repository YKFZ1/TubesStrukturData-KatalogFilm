# Sistem Manajemen Katalog Film (CLI C++)

Aplikasi berbasis Command Line Interface (CLI) untuk mengelola katalog film, daftar aktor, antrean tontonan (*watchlist*), riwayat tontonan (*watch history*), serta statistik data film menggunakan 4 struktur data utama.

## Pembagian Modul & Struktur Data

| Anggota Kelompok | Struktur Data | Peran dalam Sistem | Lokasi Kode |
| :--- | :--- | :--- | :--- |
| **Rachmadiaz** | **Binary Search Tree (BST)** | Menyimpan data utama film terurut berdasarkan judul (CRUD, Traversal In/Pre/Post/Level-Order, & Statistik). | `katalog.h`, `bst_mll.cpp` (Modul 1), `queue_stack_stat.cpp` (Modul 5) |
| **Adib** | **Multiple Linked List (MLL)** | Menghubungkan setiap node film (*Parent*) dengan daftar aktor (*Child*) secara dinamis. | `katalog.h`, `bst_mll.cpp` (Modul 2) |
| **Syahrul** | **Queue (FIFO)** | Mengelola antrean film yang akan ditonton (*Watchlist*). | `katalog.h`, `queue_stack_stat.cpp` (Modul 3) |
| **Mirza** | **Stack (LIFO)** | Mengelola riwayat film yang terakhir selesai ditonton (*Watch History*) dan fitur *Undo*. | `katalog.h`, `queue_stack_stat.cpp` (Modul 4) |

## Penjelasan Singkat Alur Kode

1. **`katalog.h`** — Berisi definisi `struct` untuk keempat struktur data (`FilmNode`, `AktorNode`, `QueueNode`, `StackNode`) beserta deklarasi seluruh fungsi.
2. **`bst_mll.cpp`** — Berisi implementasi **BST (Rachmadiaz)** untuk manajemen data film dan **MLL (Adib)** untuk relasi aktor pada tiap film.
3. **`queue_stack_stat.cpp`** — Berisi implementasi **Queue (Syahrul)** untuk antrean tontonan, **Stack (Mirza)** untuk riwayat tontonan teratas, serta fungsi perhitungan statistik rekursif.
4. **`main.cpp`** — Berisi antarmuka menu interaktif CMD, data awal (*dummy*), serta integrasi antar-modul (seperti pemindahan otomatis film dari *Queue Watchlist* ke *Stack History* setelah ditonton).
