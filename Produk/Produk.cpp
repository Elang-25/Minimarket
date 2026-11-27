
#include "Produk.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// ==========================================
// FUNGSI PEMBANTU
// ==========================================

// Membersihkan input
static void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Mengubah string menjadi huruf kecil
static string hurufKecil(string teks) {
    for (char& c : teks) {
        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    return teks;
}

// ==========================================
// INISIALISASI LINKED LIST
// ==========================================

void createListProduk(ListProduk& list) {
    list.first = nullptr;
}

// ==========================================
// SEARCHING PRODUK BERDASARKAN ID
// ==========================================

Produk* cariProdukID(ListProduk& list, string id) {
    Produk* bantu = list.first;

    while (bantu != nullptr) {
        if (bantu->idProduk == id) {
            return bantu;
        }

        bantu = bantu->next;
    }

    return nullptr;
}

// ==========================================
// MEMILIH PRODUK BERDASARKAN ID ATAU NAMA
// ==========================================

static Produk* pilihProduk(ListProduk& list, string judul) {
    string keyword;

    cout << "\n========== " << judul << " ==========\n";
    cout << "Masukkan ID atau Nama Produk: ";
    getline(cin, keyword);

    if (keyword.empty()) {
        cout << "Kata kunci tidak boleh kosong!\n";
        return nullptr;
    }

    string keywordKecil = hurufKecil(keyword);

    Produk* bantu = list.first;
    int jumlah = 0;

    // Menampilkan hasil pencarian
    while (bantu != nullptr) {
        string id = hurufKecil(bantu->idProduk);
        string nama = hurufKecil(bantu->namaProduk);

        if (id.find(keywordKecil) != string::npos ||
            nama.find(keywordKecil) != string::npos) {

            jumlah++;

            cout << jumlah << ". "
                 << bantu->idProduk << " | "
                 << bantu->namaProduk
                 << " | Rp" << fixed << setprecision(2)
                 << bantu->harga
                 << " | Stok: " << bantu->stok << endl;
        }

        bantu = bantu->next;
    }

    if (jumlah == 0) {
        cout << "Produk tidak ditemukan!\n";
        return nullptr;
    }

    // Jika hanya ditemukan satu produk
    if (jumlah == 1) {
        bantu = list.first;

        while (bantu != nullptr) {
            string id = hurufKecil(bantu->idProduk);
            string nama = hurufKecil(bantu->namaProduk);

            if (id.find(keywordKecil) != string::npos ||
                nama.find(keywordKecil) != string::npos) {
                return bantu;
            }

            bantu = bantu->next;
        }
    }

    // Memilih produk jika hasil lebih dari satu
    int pilihan;

    cout << "\nPilih nomor produk (0 untuk batal): ";

    if (!(cin >> pilihan)) {
        cout << "Input tidak valid!\n";
        bersihkanInput();
        return nullptr;
    }

    bersihkanInput();

    if (pilihan == 0) {
        cout << "Operasi dibatalkan.\n";
        return nullptr;
    }

    if (pilihan < 1 || pilihan > jumlah) {
        cout << "Nomor produk tidak tersedia!\n";
        return nullptr;
    }

    // Mencari kembali node yang dipilih
    bantu = list.first;
    int nomor = 0;

    while (bantu != nullptr) {
        string id = hurufKecil(bantu->idProduk);
        string nama = hurufKecil(bantu->namaProduk);

        if (id.find(keywordKecil) != string::npos ||
            nama.find(keywordKecil) != string::npos) {

            nomor++;

            if (nomor == pilihan) {
                return bantu;
            }
        }

        bantu = bantu->next;
    }

    return nullptr;
}

// ==========================================
// TAMBAH PRODUK
// ==========================================

static void tambahProduk(ListProduk& list) {
    Produk data;

    cout << "\n========== TAMBAH PRODUK ==========\n";

    cout << "ID Produk   : ";
    getline(cin, data.idProduk);

    if (data.idProduk.empty()) {
        cout << "ID produk tidak boleh kosong!\n";
        return;
    }

    // Validasi ID agar tidak duplikat
    if (cariProdukID(list, data.idProduk) != nullptr) {
        cout << "ID produk sudah digunakan!\n";
        return;
    }

    cout << "Nama Produk : ";
    getline(cin, data.namaProduk);

    if (data.namaProduk.empty()) {
        cout << "Nama produk tidak boleh kosong!\n";
        return;
    }

    cout << "Harga       : ";

    if (!(cin >> data.harga) || data.harga < 0) {
        cout << "Harga tidak valid!\n";
        bersihkanInput();
        return;
    }

    cout << "Stok        : ";

    if (!(cin >> data.stok) || data.stok < 0) {
        cout << "Stok tidak valid!\n";
        bersihkanInput();
        return;
    }

    bersihkanInput();

    // Membuat node baru
    Produk* baru = new Produk;

    baru->idProduk = data.idProduk;
    baru->namaProduk = data.namaProduk;
    baru->harga = data.harga;
    baru->stok = data.stok;
    baru->next = nullptr;

    // Memasukkan node ke Linked List
    if (list.first == nullptr) {
        list.first = baru;
    } else {
        Produk* bantu = list.first;

        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }

        bantu->next = baru;
    }

    cout << "\nProduk berhasil ditambahkan!\n";
}

// ==========================================
// TAMPILKAN SEMUA PRODUK
// ==========================================

static void tampilProduk(ListProduk& list) {
    cout << "\n================ DAFTAR PRODUK ================\n";

    if (list.first == nullptr) {
        cout << "Belum ada produk.\n";
        return;
    }

    cout << left
         << setw(12) << "ID"
         << setw(22) << "Nama Produk"
         << setw(15) << "Harga"
         << setw(10) << "Stok" << endl;

    cout << "---------------------------------------------------\n";

    Produk* bantu = list.first;

    while (bantu != nullptr) {
        cout << left
             << setw(12) << bantu->idProduk
             << setw(22) << bantu->namaProduk
             << setw(15) << fixed << setprecision(2) << bantu->harga
             << setw(10) << bantu->stok << endl;

        bantu = bantu->next;
    }
}

// ==========================================
// EDIT PRODUK
// ==========================================

static void editProduk(ListProduk& list) {

    Produk* bantu = pilihProduk(list, "EDIT PRODUK");

    if (bantu == nullptr) {
        return;
    }

    cout << "\n========== DATA PRODUK ==========\n";
    cout << "ID    : " << bantu->idProduk << endl;
    cout << "Nama  : " << bantu->namaProduk << endl;
    cout << "Harga : Rp" << bantu->harga << endl;
    cout << "Stok  : " << bantu->stok << endl;

    string namaBaru;
    double hargaBaru;
    int stokBaru;

    cout << "\nNama baru  : ";
    getline(cin, namaBaru);

    if (namaBaru.empty()) {
        cout << "Nama tidak boleh kosong!\n";
        return;
    }

    cout << "Harga baru : ";

    if (!(cin >> hargaBaru) || hargaBaru < 0) {
        cout << "Harga tidak valid!\n";
        bersihkanInput();
        return;
    }

    cout << "Stok baru  : ";

    if (!(cin >> stokBaru) || stokBaru < 0) {
        cout << "Stok tidak valid!\n";
        bersihkanInput();
        return;
    }

    bersihkanInput();

    // Memperbarui data produk
    bantu->namaProduk = namaBaru;
    bantu->harga = hargaBaru;
    bantu->stok = stokBaru;

    cout << "\nProduk berhasil diperbarui!\n";
}

// ==========================================
// HAPUS PRODUK
// ==========================================

static void hapusProduk(ListProduk& list) {

    Produk* bantu = pilihProduk(list, "HAPUS PRODUK");

    if (bantu == nullptr) {
        return;
    }

    cout << "\n========== KONFIRMASI HAPUS ==========\n";
    cout << "ID   : " << bantu->idProduk << endl;
    cout << "Nama : " << bantu->namaProduk << endl;

    char konfirmasi;

    cout << "Yakin ingin menghapus produk? (Y/N): ";
    cin >> konfirmasi;
    bersihkanInput();

    if (toupper(static_cast<unsigned char>(konfirmasi)) != 'Y') {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }

    Produk* sebelumnya = nullptr;
    Produk* cari = list.first;

    // Mencari node dan node sebelumnya
    while (cari != nullptr && cari != bantu) {
        sebelumnya = cari;
        cari = cari->next;
    }

    if (cari == nullptr) {
        cout << "Produk tidak ditemukan!\n";
        return;
    }

    // Menghapus node pertama
    if (sebelumnya == nullptr) {
        list.first = cari->next;
    } else {
        sebelumnya->next = cari->next;
    }

    delete cari;

    cout << "\nProduk berhasil dihapus!\n";
}

// ==========================================
// SEQUENTIAL SEARCH PRODUK
// ==========================================

static void searchingProduk(ListProduk& list) {
    int pilihan;
    string keyword;

    cout << "\n========== SEARCHING PRODUK ==========\n";
    cout << "1. Cari berdasarkan ID\n";
    cout << "2. Cari berdasarkan Nama\n";
    cout << "3. Cari berdasarkan Harga\n";
    cout << "4. Cari berdasarkan Stok\n";
    cout << "0. Kembali\n";
    cout << "======================================\n";
    cout << "Pilih: ";

    if (!(cin >> pilihan)) {
        cout << "Input tidak valid!\n";
        bersihkanInput();
        return;
    }

    bersihkanInput();

    if (pilihan == 0) {
        return;
    }

    if (pilihan < 1 || pilihan > 4) {
        cout << "Pilihan tidak tersedia!\n";
        return;
    }

    double keywordHarga = 0;
    int keywordStok = 0;

    // Input kata kunci
    if (pilihan == 1 || pilihan == 2) {
        cout << "Masukkan kata kunci: ";
        getline(cin, keyword);

        if (keyword.empty()) {
            cout << "Kata kunci tidak boleh kosong!\n";
            return;
        }

        keyword = hurufKecil(keyword);
    }
    else if (pilihan == 3) {
        cout << "Masukkan harga produk: ";

        if (!(cin >> keywordHarga) || keywordHarga < 0) {
            cout << "Harga tidak valid!\n";
            bersihkanInput();
            return;
        }

        bersihkanInput();
    }
    else if (pilihan == 4) {
        cout << "Masukkan jumlah stok: ";

        if (!(cin >> keywordStok) || keywordStok < 0) {
            cout << "Stok tidak valid!\n";
            bersihkanInput();
            return;
        }

        bersihkanInput();
    }

    Produk* bantu = list.first;
    bool ditemukan = false;

    // Sequential Search
    while (bantu != nullptr) {

        bool cocok = false;

        switch (pilihan) {
            case 1:
                cocok = hurufKecil(bantu->idProduk).find(keyword)
                        != string::npos;
                break;

            case 2:
                cocok = hurufKecil(bantu->namaProduk).find(keyword)
                        != string::npos;
                break;

            case 3:
                cocok = (bantu->harga == keywordHarga);
                break;

            case 4:
                cocok = (bantu->stok == keywordStok);
                break;
        }

        if (cocok) {

            if (!ditemukan) {
                cout << "\nProduk ditemukan:\n";
                cout << "----------------------------------------\n";
            }

            cout << "ID    : " << bantu->idProduk << endl;
            cout << "Nama  : " << bantu->namaProduk << endl;
            cout << "Harga : Rp" << bantu->harga << endl;
            cout << "Stok  : " << bantu->stok << endl;

            cout << "----------------------------------------\n";

            ditemukan = true;
        }

        bantu = bantu->next;
    }

    if (!ditemukan) {
        cout << "\nProduk tidak ditemukan!\n";
    }
}

// ==========================================
// MENU MANAJEMEN PRODUK
// ==========================================

void menuProduk(ListProduk& list) {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "         MANAJEMEN PRODUK\n";
        cout << "====================================\n";
        cout << "1. Tambah Produk\n";
        cout << "2. Tampilkan Semua Produk\n";
        cout << "3. Cari Produk\n";
        cout << "4. Edit Produk\n";
        cout << "5. Hapus Produk\n";
        cout << "0. Kembali\n";
        cout << "====================================\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cout << "Input harus berupa angka!\n";
            bersihkanInput();
            continue;
        }

        bersihkanInput();

        switch (pilihan) {
            case 1:
                tambahProduk(list);
                break;

            case 2:
                tampilProduk(list);
                break;

            case 3:
                searchingProduk(list);
                break;

            case 4:
                editProduk(list);
                break;

            case 5:
                hapusProduk(list);
                break;

            case 0:
                cout << "Kembali ke menu utama...\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}

// ==========================================
// MENGHAPUS SELURUH DATA PRODUK
// ==========================================

void hapusSemuaProduk(ListProduk& list) {
    Produk* bantu = list.first;

    while (bantu != nullptr) {
        Produk* hapus = bantu;
        bantu = bantu->next;

        delete hapus;
    }

    list.first = nullptr;
}
