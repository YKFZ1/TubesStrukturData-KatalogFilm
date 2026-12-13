#include <iostream>
#include <string>
#include <queue> // Digunakan khusus sebagai alat bantu traversal Level-Order BST
#include "katalog.h"

using namespace std;

// ============================================================================
// MODUL 1: BINARY SEARCH TREE (CRUD & TRAVERSAL KATALOG FILM)
// MODUL 1: BINARY SEARCH TREE [PIC: Rachmadiaz]
// ============================================================================
// ============================================================================

// Alokasi node baru untuk Film (Parent MLL sekaligus Node BST)
FilmNode* createFilmNode(string judul, string genre, int tahun, int durasi, float rating) {
    FilmNode* newNode = new FilmNode;
    newNode->judul = judul;
    newNode->genre = genre;
    newNode->tahunRilis = tahun;
    newNode->durasi = durasi;
    newNode->rating = rating;
    newNode->headAktor = nullptr; // Awalnya belum memiliki aktor (MLL kosong)
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

// Menyisipkan film baru ke dalam BST secara terurut berdasarkan Judul (Unik)
FilmNode* insertFilm(FilmNode* root, string judul, string genre, int tahun, int durasi, float rating) {
    if (root == nullptr) {
        return createFilmNode(judul, genre, tahun, durasi, rating);
    }
    if (judul < root->judul) {
        root->left = insertFilm(root->left, judul, genre, tahun, durasi, rating);
    } else if (judul > root->judul) {
        root->right = insertFilm(root->right, judul, genre, tahun, durasi, rating);
    } else {
        cout << "[!] Film dengan judul \"" << judul << "\" sudah terdaftar di katalog.\n";
    }
    return root;
}

// Mencari node film berdasarkan Judul pada BST
FilmNode* searchFilm(FilmNode* root, string judul) {
    if (root == nullptr || root->judul == judul) {
        return root;
    }
    if (judul < root->judul) {
        return searchFilm(root->left, judul);
    }
    return searchFilm(root->right, judul);
}

// Helper untuk mencetak detail satu film beserta seluruh aktornya (MLL)
void cetakDetailFilm(FilmNode* film) {
    if (film == nullptr) return;
    cout << "- " << film->judul << " (" << film->tahunRilis << ") | Genre: " << film->genre
         << " | Durasi: " << film->durasi << " mnt | Rating: " << film->rating << "/10\n";
    cout << "  Aktor: ";
    AktorNode* curr = film->headAktor;
    if (curr == nullptr) {
        cout << "(Belum ada data aktor)";
    } else {
        while (curr != nullptr) {
            cout << curr->namaAktor;
            if (curr->next != nullptr) cout << ", ";
            curr = curr->next;
        }
    }
    cout << "\n";
}

// Traversal In-Order (Left - Root - Right) -> Menampilkan katalog urut abjad A-Z
void tampilInOrder(FilmNode* root) {
    if (root != nullptr) {
        tampilInOrder(root->left);
        cetakDetailFilm(root);
        tampilInOrder(root->right);
    }
}

// Traversal Pre-Order (Root - Left - Right)
void tampilPreOrder(FilmNode* root) {
    if (root != nullptr) {
        cetakDetailFilm(root);
        tampilPreOrder(root->left);
        tampilPreOrder(root->right);
    }
}

// Traversal Post-Order (Left - Right - Root)
void tampilPostOrder(FilmNode* root) {
    if (root != nullptr) {
        tampilPostOrder(root->left);
        tampilPostOrder(root->right);
        cetakDetailFilm(root);
    }
}

// Traversal Level-Order (Per tingkat kedalaman pohon dari atas ke bawah)
void tampilLevelOrder(FilmNode* root) {
    if (root == nullptr) return;
    queue<FilmNode*> q;
    q.push(root);
    while (!q.empty()) {
        FilmNode* curr = q.front();
        q.pop();
        cetakDetailFilm(curr);
        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);
    }
}

// Helper menghapus seluruh Child Node (Aktor) milik sebuah Film sebelum node film dihapus
void hapusSemuaAktor(AktorNode* &head) {
    while (head != nullptr) {
        AktorNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// Helper mencari node terkecil di subtree kanan (untuk proses Delete BST 2 anak)
FilmNode* findMinNode(FilmNode* node) {
    FilmNode* curr = node;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

// Menghapus film dari BST beserta seluruh relasi aktornya di MLL
FilmNode* deleteFilm(FilmNode* root, string judul) {
    if (root == nullptr) return root;

    if (judul < root->judul) {
        root->left = deleteFilm(root->left, judul);
    } else if (judul > root->judul) {
        root->right = deleteFilm(root->right, judul);
    } else {
        // Kasus 1 & 2: Node memiliki 0 atau 1 anak
        
        if (root->left == nullptr) {
            FilmNode* temp = root->right;
            hapusSemuaAktor(root->headAktor);
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            FilmNode* temp = root->left;
            hapusSemuaAktor(root->headAktor);
            delete root;
            return temp;
        }
        // Kasus 3: Node memiliki 2 anak (ambil penerus terkecil di subtree kanan)
        FilmNode* temp = findMinNode(root->right);
        
        // Bersihkan aktor lama milik node yang akan ditimpa, lalu pindahkan data penerus
        hapusSemuaAktor(root->headAktor);
        root->judul = temp->judul;
        root->genre = temp->genre;
        root->tahunRilis = temp->tahunRilis;
        root->durasi = temp->durasi;
        root->rating = temp->rating;
        root->headAktor = temp->headAktor;
        
        // Putuskan kepemilikan pointer aktor pada node temp agar tidak ikut terhapus
        temp->headAktor = nullptr; 
        root->right = deleteFilm(root->right, temp->judul);
    }
    return root;
}

// ============================================================================
// MODUL 2: MULTIPLE LINKED LIST (MANAJEMEN AKTOR PER FILM)
// ============================================================================
// ============================================================================

// Menambahkan node aktor baru ke akhir Child List milik film tertentu
void tambahAktor(FilmNode* film, string namaAktor) {
    if (film == nullptr) return;
    
    // Cek duplikasi nama aktor di film yang sama
    AktorNode* cek = film->headAktor;
    while (cek != nullptr) {
        if (cek->namaAktor == namaAktor) {
            cout << "[!] Aktor \"" << namaAktor << "\" sudah terdaftar di film ini.\n";
            return;
        }
        cek = cek->next;
    }

    AktorNode* baru = new AktorNode{namaAktor, nullptr};
    if (film->headAktor == nullptr) {
        film->headAktor = baru;
    } else {
        AktorNode* curr = film->headAktor;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = baru;
    }
    cout << "[+] Aktor \"" << namaAktor << "\" berhasil ditambahkan ke film \"" << film->judul << "\".\n";
}

// Menghapus aktor tertentu dari Child List milik sebuah film
void hapusAktor(FilmNode* film, string namaAktor) {
    if (film == nullptr || film->headAktor == nullptr) {
        cout << "[!] Daftar aktor kosong atau film tidak ditemukan.\n";
        return;
    }

    AktorNode* curr = film->headAktor;
    AktorNode* prev = nullptr;

    while (curr != nullptr && curr->namaAktor != namaAktor) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[!] Aktor \"" << namaAktor << "\" tidak ditemukan pada film ini.\n";
        return;
    }

    if (prev == nullptr) {
        film->headAktor = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    cout << "[-] Aktor \"" << namaAktor << "\" berhasil dihapus dari film \"" << film->judul << "\".\n";
}

// Menelusuri seluruh BST dan MLL untuk mencari semua film yang dibintangi aktor tertentu
void cariFilmByAktor(FilmNode* root, string namaAktor, bool &ditemukan) {
    if (root == nullptr) return;
    
    cariFilmByAktor(root->left, namaAktor, ditemukan);
    
    AktorNode* curr = root->headAktor;
    while (curr != nullptr) {
        if (curr->namaAktor == namaAktor) {
            cetakDetailFilm(root);
            ditemukan = true;
            break;
        }
        curr = curr->next;
    }
    
    cariFilmByAktor(root->right, namaAktor, ditemukan);
}
