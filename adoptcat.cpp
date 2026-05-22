// ============================================================
// PROGRAM ADOPTCAT - SISTEM MANAJEMEN DATA KUCING
// Dibuat oleh: Aryni & Younove
// ============================================================

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// ------------------------------------------------------------
// STRUKTUR DATA NODE LINKED LIST
// [Aryni] - Mendefinisikan struct Kucing sebagai node
// ------------------------------------------------------------
struct Kucing {
    int id;               // ID unik kucing
    string nama;          // Nama kucing
    string ras;           // Ras (Persia/Domestik/Anggora)
    int umur;             // Umur dalam bulan
    Kucing* next;         // Pointer ke node berikutnya
};

Kucing* head = NULL;      // Pointer global ke awal linked list

// ------------------------------------------------------------
// FUNGSI KONVERSI STRING KE HURUF KECIL (CASE-INSENSITIVE)
// [Younove] - Digunakan untuk validasi & pencarian
// ------------------------------------------------------------
string toLower(string str) {
    for (size_t i = 0; i < str.length(); i++) {
        // Konversi huruf besar (ASCII 65-90) ke kecil (+32)
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + 32;
        }
    }
    return str;
}

// ------------------------------------------------------------
// 1. FITUR LOGIN (maksimal 3 kali percobaan)
// [Aryni] - Mengamankan akses ke sistem
// ------------------------------------------------------------
bool login() {
    string username, password;
    int kesempatan = 3;
    while (kesempatan > 0) {
        cout << "=== LOGIN SISTEM ADOPTCAT ===\n";
        cout << "Username: "; cin >> username;
        cout << "Password: "; cin >> password;
        if (username == "admin" && password == "admin123") {
            cout << "Login berhasil!\n\n";
            return true;
        } else {
            kesempatan--;
            cout << "Login gagal! Kesempatan tersisa: " << kesempatan << "\n\n";
        }
    }
    return false;
}

// ------------------------------------------------------------
// 2. FITUR TAMBAH DATA (INSERT AT TAIL)
// [Younove] - Menambahkan node baru di akhir linked list
// ------------------------------------------------------------
bool isAngka(string str) {
    if (str.empty()) return false;
    size_t mulai = (str[0] == '-') ? 1 : 0;
    if (mulai >= str.length()) return false;
    for (size_t i = mulai; i < str.length(); i++) {
        if (str[i] < '0' || str[i] > '9') return false;
    }
    return true;
}
bool idSudahAda(int id) {
    Kucing* temp = head;
    while (temp != NULL) {
        if (temp->id == id) return true;
        temp = temp->next;
    }
    return false;
}
bool namaSudahAda(string nama) {
    Kucing* temp = head;
    while (temp != NULL) {
        if (toLower(temp->nama) == toLower(nama)) return true;
        temp = temp->next;
    }
    return false;
}

void tambahData() {
    Kucing* nodeBaru = new Kucing();
    cout << "\n--- Tambah Data Kucing ---\n";
//input id
    string inputId;
bool idValid = false;
do {
    cout << "ID Kucing: "; cin >> inputId;
    if (!isAngka(inputId))
        cout << "Masukkan ID dengan angka!\n";
    else if (stoi(inputId) < 0)
        cout << "ID tidak boleh negatif!\n";
    else if (idSudahAda(stoi(inputId)))
        cout << "ID " << inputId << " sudah digunakan! Gunakan ID lain.\n";
    else
        idValid = true;
} while (!idValid);
nodeBaru->id = stoi(inputId);
//input nama 
    string inputNama;
bool namaValid = false;
do {
    cout << "Nama Kucing: "; cin >> inputNama;
    if (namaSudahAda(inputNama))
        cout << "Nama " << inputNama << " sudah digunakan! Gunakan nama lain.\n";
    else
        namaValid = true;
} while (!namaValid);
nodeBaru->nama = inputNama;

    // Validasi ras menggunakan toLower()
    bool rasValid = false;
    while (!rasValid) {
        cout << "Ras (Persia/Domestik/Anggora): "; cin >> nodeBaru->ras;
        string rasLower = toLower(nodeBaru->ras);
        if (rasLower == "persia" || rasLower == "domestik" || rasLower == "anggora") {
            rasValid = true;
        } else {
            cout << "Ras tidak valid! Hanya boleh Persia, Domestik, atau Anggora.\n";
        }
    }

  string inputUmur;
bool umurValid = false;
do {
    cout << "Umur (Bulan): "; cin >> inputUmur;
    if (!isAngka(inputUmur))
        cout << "Masukkan umur dengan angka!\n";
    else if (stoi(inputUmur) < 0)
        cout << "Umur tidak boleh negatif!\n";
    else
        umurValid = true;
} while (!umurValid);
nodeBaru->umur = stoi(inputUmur);

    // Sisipkan di akhir linked list
    if (head == NULL) {
        head = nodeBaru;
    } else {
        Kucing* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = nodeBaru;
    }
    cout << "Data kucing berhasil ditambahkan!\n";
}

// ------------------------------------------------------------
// 3. FITUR TAMPIL DATA
// [Aryni] - Menampilkan seluruh isi linked list
// ------------------------------------------------------------
void tampilData() {
    if (head == NULL) {
        cout << "\nData masih kosong!\n";
        return;
    }
    cout << "\n--- Daftar Kucing AdoptCat ---\n";
    Kucing* temp = head;
    while (temp != NULL) {
        cout << "ID: " << temp->id << " | Nama: " << temp->nama
             << " | Ras: " << temp->ras << " | Umur: " << temp->umur << " bulan\n";
        temp = temp->next;
    }
}

// ------------------------------------------------------------
// FUNGSI BANTU MENUKAR DATA DUA NODE (UNTUK SORTING)
// [Younove] - Menukar semua field tanpa mengubah pointer next
// ------------------------------------------------------------
void swapData(Kucing* a, Kucing* b) {
    int tempId = a->id;
    a->id = b->id;
    b->id = tempId;

    string tempNama = a->nama;
    a->nama = b->nama;
    b->nama = tempNama;

    string tempRas = a->ras;
    a->ras = b->ras;
    b->ras = tempRas;

    int tempUmur = a->umur;
    a->umur = b->umur;
    b->umur = tempUmur;
}

// ------------------------------------------------------------
// 4. FITUR SORTING (BUBBLE SORT)
// [Aryni] - Mengurutkan data berdasarkan ID atau Nama (case-insensitive)
// ------------------------------------------------------------
void sortData() {
    if (head == NULL) {
        cout << "\nData masih kosong!\n";
        return;
    }
    int pilihan;
    cout << "\n--- Sorting Data ---\n";
    cout << "1. Berdasarkan ID\n2. Berdasarkan Nama\nPilih: "; cin >> pilihan;

    bool swapped;
    Kucing* ptr1;
    Kucing* lptr = NULL;

    do {
        swapped = false;
        ptr1 = head;
        while (ptr1->next != lptr) {
            bool condition = false;
            if (pilihan == 1)
                condition = ptr1->id > ptr1->next->id;
            else if (pilihan == 2)
                condition = toLower(ptr1->nama) > toLower(ptr1->next->nama);

            if (condition) {
                swapData(ptr1, ptr1->next);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    cout << "Data berhasil diurutkan! Silakan cek menu Tampil Data.\n";
}

// ------------------------------------------------------------
// 5. FITUR SEARCHING (BERDASARKAN NAMA)
// [Younove] - Mencari kucing dengan nama (case-insensitive)
// ------------------------------------------------------------
void searchData() {
    if (head == NULL) {
        cout << "\nData masih kosong!\n";
        return;
    }
    string cariNama;
    cout << "\nMasukkan Nama Kucing yang dicari: "; cin >> cariNama;

    Kucing* temp = head;
    bool found = false;
    while (temp != NULL) {
        if (toLower(temp->nama) == toLower(cariNama)) {
            cout << "Data Ditemukan -> ID: " << temp->id << " | Nama: " << temp->nama
                 << " | Ras: " << temp->ras << " | Umur: " << temp->umur << " bulan\n";
            found = true;
            break;
        }
        temp = temp->next;
    }
    if (!found) cout << "Data dengan nama " << cariNama << " tidak ditemukan.\n";
}

// ------------------------------------------------------------
// 6. FITUR HAPUS DATA (DELETE BY VALUE - NAMA)
// [Aryni] - Menghapus node berdasarkan nama (case-insensitive)
// ------------------------------------------------------------
void hapusData() {
    if (head == NULL) {
        cout << "\nData masih kosong!\n";
        return;
    }
    string hapusNama;
    cout << "\nMasukkan Nama Kucing yang akan dihapus: "; cin >> hapusNama;

    Kucing* temp = head;
    Kucing* prev = NULL;

    // Jika node yang dihapus adalah head
    if (temp != NULL && toLower(temp->nama) == toLower(hapusNama)) {
        head = temp->next;
        delete temp;
        cout << "Info: " << hapusNama << " telah dihapus!\n";
        return;
    }

    // Cari node yang akan dihapus
    while (temp != NULL && toLower(temp->nama) != toLower(hapusNama)) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Data tidak ditemukan!\n";
        return;
    }

    // Putuskan link dan hapus
    prev->next = temp->next;
    delete temp;
    cout << "Info: " << hapusNama << " telah dihapus!\n";
}

// ------------------------------------------------------------
// 7. FITUR EDIT DATA (UPDATE BERDASARKAN NAMA)
// [Younove] - Mengubah data kucing yang sudah ada
// ------------------------------------------------------------
void editData() {
    if (head == NULL) {
        cout << "\nData masih kosong!\n";
        return;
    }
    string editNama;
    cout << "\nMasukkan Nama Kucing yang akan diedit: "; cin >> editNama;

    Kucing* temp = head;
    bool found = false;
    while (temp != NULL) {
        if (toLower(temp->nama) == toLower(editNama)) {
            cout << "Masukkan Data Baru untuk " << temp->nama << "\n";
           string inputIdBaru;
bool idValid = false;
do {
    cout << "ID Baru: "; cin >> inputIdBaru;
    if (!isAngka(inputIdBaru))
        cout << "Masukkan ID dengan angka!\n";
    else if (stoi(inputIdBaru) < 0)
        cout << "ID tidak boleh negatif!\n";
    else if (idSudahAda(stoi(inputIdBaru)) && stoi(inputIdBaru) != temp->id)
        cout << "ID " << inputIdBaru << " sudah digunakan! Gunakan ID lain.\n";
    else
        idValid = true;
} while (!idValid);
temp->id = stoi(inputIdBaru);
//nama baru
            string inputNamaBaru;
bool namaValid = false;
do {
    cout << "Nama Baru: "; cin >> inputNamaBaru;
    if (namaSudahAda(inputNamaBaru) && toLower(inputNamaBaru) != toLower(temp->nama))
        cout << "Nama " << inputNamaBaru << " sudah digunakan! Gunakan nama lain.\n";
    else
        namaValid = true;
} while (!namaValid);
temp->nama = inputNamaBaru;

            // Validasi ras baru
            bool rasValid = false;
            while (!rasValid) {
                cout << "Ras Baru (Persia/Domestik/Anggora): "; cin >> temp->ras;
                string rasLower = toLower(temp->ras);
                if (rasLower == "persia" || rasLower == "domestik" || rasLower == "anggora") {
                    rasValid = true;
                } else {
                    cout << "Ras tidak valid!\n";
                }
            }
           string inputUmurBaru;
bool umurValid = false;
do {
    cout << "Umur Baru (Bulan): "; cin >> inputUmurBaru;
    if (!isAngka(inputUmurBaru))
        cout << "Masukkan umur dengan angka!\n";
    else if (stoi(inputUmurBaru) < 0)
        cout << "Umur tidak boleh negatif!\n";
    else
        umurValid = true;
} while (!umurValid);
temp->umur = stoi(inputUmurBaru);
            cout << "Data berhasil diupdate!\n";
            found = true;
            break;
        }
        temp = temp->next;
    }
    if (!found) cout << "Data tidak ditemukan!\n";
}

// ------------------------------------------------------------
// FUNGSI UTAMA (MAIN) - MENU INTERAKTIF
// [Aryni & Younove] - Menggabungkan seluruh fitur
// ------------------------------------------------------------
int main() {
    if (!login()) return 0;  // Gagal login -> keluar program

    int pilihan;
    do {
        cout << "\n=== MENU UTAMA ADOPTCAT ===\n";
        cout << "1. Input Data\n2. Tampil Data\n3. Sorting\n4. Searching\n5. Edit\n6. Hapus\n7. Keluar\n";
        cout << "Pilih menu (1-7): "; cin >> pilihan;

        switch (pilihan) {
            case 1: tambahData(); break;
            case 2: tampilData(); break;
            case 3: sortData(); break;
            case 4: searchData(); break;
            case 5: editData(); break;
            case 6: hapusData(); break;
            case 7: cout << "Keluar dari program. Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 7);

    return 0;
}
