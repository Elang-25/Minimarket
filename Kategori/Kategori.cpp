#include "Kategori.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

// ==========================================
// FUNGSI PEMBANTU (lokal)
// ==========================================

namespace {

int bacaPilihanKategori(const string& label) {
    int pilihan;
    while (true) {
        cout << label;
        if (cin >> pilihan) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return pilihan;
        }
        if (cin.eof()) {        // input habis: kembali, jangan berulang terus
            return 0;
        }
        cout << "Input tidak valid. Masukkan angka.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string bacaTeks(const string& label) {
    string teks;
    cout << label;
    getline(cin, teks);
    return teks;
}

bool konfirmasiYa(const string& label) {
    string jawab = bacaTeks(label);
    return !jawab.empty() && (jawab[0] == 'Y' || jawab[0] == 'y');
}

void hapusDaftarRelasi(RelasiProduk* first) {
    while (first != nullptr) {
        RelasiProduk* hapus = first;
        first = first->next;
        delete hapus;
    }
}

// Menghapus node kategori dari list (relasi ikut dibebaskan)
void lepasNodeKategori(ListKategori& list, Kategori* target) {
    Kategori* sebelumnya = nullptr;
    Kategori* cari = list.first;

    while (cari != nullptr && cari != target) {
        sebelumnya = cari;
        cari = cari->nextKategori;
    }
    if (cari == nullptr) {
        return;
    }

    if (sebelumnya == nullptr) {
        list.first = cari->nextKategori;
    } else {
        sebelumnya->nextKategori = cari->nextKategori;
    }

    hapusDaftarRelasi(cari->firstProduk);
    delete cari;
}

} // namespace

// ==========================================
// INISIALISASI & PENCARIAN
// ==========================================

void createListKategori(ListKategori& list) {
    list.first = nullptr;
}

Kategori* cariKategori(const ListKategori& list, const string& idKategori) {
    Kategori* bantu = list.first;
    while (bantu != nullptr) {
        if (bantu->idKategori == idKategori) {
            return bantu;
        }
        bantu = bantu->nextKategori;
    }
    return nullptr;
}

// Mencari kategori yang memuat produk tertentu (nullptr jika belum dikategorikan)
Kategori* cariKategoriDariProduk(const ListKategori& list, const Produk* produk) {
    Kategori* k = list.first;
    while (k != nullptr) {
        RelasiProduk* r = k->firstProduk;
        while (r != nullptr) {
            if (r->alamatProduk == produk) {
                return k;
            }
            r = r->next;
        }
        k = k->nextKategori;
    }
    return nullptr;
}

// ==========================================
// OPERASI KATEGORI
// ==========================================

bool tambahKategori(ListKategori& list, const string& id, const string& nama) {
    if (id.empty() || nama.empty()) {
        return false;
    }
    if (cariKategori(list, id) != nullptr) {   // ID tidak boleh duplikat
        return false;
    }

    Kategori* baru = new Kategori;
    baru->idKategori = id;
    baru->namaKategori = nama;
    baru->firstProduk = nullptr;
    baru->nextKategori = nullptr;

    if (list.first == nullptr) {
        list.first = baru;
    } else {
        Kategori* bantu = list.first;
        while (bantu->nextKategori != nullptr) {
            bantu = bantu->nextKategori;
        }
        bantu->nextKategori = baru;
    }
    return true;
}

bool ubahKategori(ListKategori& list, const string& id, const string& namaBaru) {
    Kategori* k = cariKategori(list, id);
    if (k == nullptr || namaBaru.empty()) {
        return false;
    }
    k->namaKategori = namaBaru;
    return true;
}

// Kategori tidak boleh dihapus jika masih memiliki produk
bool hapusKategori(ListKategori& list, const string& id) {
    Kategori* k = cariKategori(list, id);
    if (k == nullptr || k->firstProduk != nullptr) {
        return false;
    }
    lepasNodeKategori(list, k);
    return true;
}

// ==========================================
// RELASI KATEGORI - PRODUK
// ==========================================

// Aturan versi awal: satu produk hanya boleh berada di satu kategori
bool hubungkanProduk(ListKategori& list, const string& idKategori, Produk* produk) {
    Kategori* k = cariKategori(list, idKategori);
    if (k == nullptr || produk == nullptr) {
        return false;
    }
    if (cariKategoriDariProduk(list, produk) != nullptr) {
        return false;
    }

    RelasiProduk* baru = new RelasiProduk;
    baru->alamatProduk = produk;    // hanya pointer, produk tidak disalin
    baru->next = nullptr;

    if (k->firstProduk == nullptr) {
        k->firstProduk = baru;
    } else {
        RelasiProduk* bantu = k->firstProduk;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
    return true;
}

bool lepasProduk(ListKategori& list, Produk* produk) {
    Kategori* k = list.first;
    while (k != nullptr) {
        RelasiProduk* sebelumnya = nullptr;
        RelasiProduk* r = k->firstProduk;

        while (r != nullptr) {
            if (r->alamatProduk == produk) {
                if (sebelumnya == nullptr) {
                    k->firstProduk = r->next;
                } else {
                    sebelumnya->next = r->next;
                }
                delete r;
                return true;
            }
            sebelumnya = r;
            r = r->next;
        }
        k = k->nextKategori;
    }
    return false;
}

void hapusRelasiProduk(ListKategori& list, Produk* produk) {
    while (lepasProduk(list, produk)) {
        // ulangi sampai tidak ada relasi tersisa
    }
}

// ==========================================
// TAMPILAN
// ==========================================

void tampilKategori(const ListKategori& list) {
    cout << "\n================ DAFTAR KATEGORI ================\n";

    if (list.first == nullptr) {
        cout << "Belum ada kategori.\n";
        return;
    }

    cout << left
         << setw(4) << "No"
         << setw(12) << "ID"
         << setw(26) << "Nama Kategori"
         << setw(10) << "Produk" << "\n";
    cout << "-------------------------------------------------\n";

    int no = 0;
    for (Kategori* k = list.first; k != nullptr; k = k->nextKategori) {
        int jumlah = 0;
        for (RelasiProduk* r = k->firstProduk; r != nullptr; r = r->next) {
            jumlah++;
        }
        no++;
        cout << left
             << setw(4) << no
             << setw(12) << k->idKategori
             << setw(26) << k->namaKategori
             << setw(10) << jumlah << "\n";
    }
}

void tampilProdukKategori(const ListKategori& list, const string& idKategori) {
    Kategori* k = cariKategori(list, idKategori);
    if (k == nullptr) {
        cout << "Kategori tidak ditemukan!\n";
        return;
    }

    cout << "\n===== PRODUK DALAM KATEGORI: " << k->namaKategori
         << " (" << k->idKategori << ") =====\n";

    if (k->firstProduk == nullptr) {
        cout << "Kategori ini belum memiliki produk.\n";
        return;
    }

    cout << left
         << setw(4) << "No"
         << setw(12) << "ID"
         << setw(24) << "Nama Produk"
         << setw(14) << "Harga"
         << setw(8) << "Stok" << "\n";
    cout << "-------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    int no = 0;
    for (RelasiProduk* r = k->firstProduk; r != nullptr; r = r->next) {
        no++;
        cout << left
             << setw(4) << no
             << setw(12) << r->alamatProduk->idProduk
             << setw(24) << r->alamatProduk->namaProduk
             << setw(14) << r->alamatProduk->harga
             << setw(8) << r->alamatProduk->stok << "\n";
    }
}

// ==========================================
// PEMBERSIHAN MEMORI
// ==========================================

void hapusSemuaKategori(ListKategori& list) {
    Kategori* bantu = list.first;
    while (bantu != nullptr) {
        Kategori* hapus = bantu;
        bantu = bantu->nextKategori;
        hapusDaftarRelasi(hapus->firstProduk);
        delete hapus;
    }
    list.first = nullptr;
}

// ==========================================
// MENU MANAJEMEN KATEGORI
// ==========================================

namespace {

void aksiTambah(ListKategori& list) {
    cout << "\n========== TAMBAH KATEGORI ==========\n";
    string id = bacaTeks("ID Kategori   : ");
    if (id.empty()) {
        cout << "ID kategori tidak boleh kosong!\n";
        return;
    }
    if (cariKategori(list, id) != nullptr) {
        cout << "ID kategori sudah digunakan!\n";
        return;
    }
    string nama = bacaTeks("Nama Kategori : ");
    if (nama.empty()) {
        cout << "Nama kategori tidak boleh kosong!\n";
        return;
    }

    if (tambahKategori(list, id, nama)) {
        cout << "Kategori berhasil ditambahkan!\n";
    }
}

void aksiUbah(ListKategori& list) {
    cout << "\n========== UBAH KATEGORI ==========\n";
    string id = bacaTeks("ID Kategori : ");
    Kategori* k = cariKategori(list, id);
    if (k == nullptr) {
        cout << "Kategori tidak ditemukan!\n";
        return;
    }

    cout << "Nama saat ini : " << k->namaKategori << "\n";
    string namaBaru = bacaTeks("Nama baru     : ");
    if (namaBaru.empty()) {
        cout << "Nama tidak boleh kosong!\n";
        return;
    }
    ubahKategori(list, id, namaBaru);
    cout << "Kategori berhasil diperbarui!\n";
}

void aksiHapus(ListKategori& list) {
    cout << "\n========== HAPUS KATEGORI ==========\n";
    string id = bacaTeks("ID Kategori : ");
    Kategori* k = cariKategori(list, id);
    if (k == nullptr) {
        cout << "Kategori tidak ditemukan!\n";
        return;
    }
    if (k->firstProduk != nullptr) {
        cout << "Kategori masih memiliki produk! Lepaskan semua produknya terlebih dahulu.\n";
        return;
    }
    if (!konfirmasiYa("Yakin menghapus kategori '" + k->namaKategori + "'? (Y/N): ")) {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }
    hapusKategori(list, id);
    cout << "Kategori berhasil dihapus!\n";
}

void aksiHubungkan(ListKategori& listKategori, ListProduk& listProduk) {
    cout << "\n========== MASUKKAN PRODUK KE KATEGORI ==========\n";
    if (listKategori.first == nullptr) {
        cout << "Belum ada kategori.\n";
        return;
    }
    if (listProduk.first == nullptr) {
        cout << "Belum ada produk.\n";
        return;
    }

    string idKategori = bacaTeks("ID Kategori : ");
    if (cariKategori(listKategori, idKategori) == nullptr) {
        cout << "Kategori tidak ditemukan!\n";
        return;
    }

    string idProduk = bacaTeks("ID Produk   : ");
    Produk* produk = cariProdukID(listProduk, idProduk);
    if (produk == nullptr) {
        cout << "Produk tidak ditemukan!\n";
        return;
    }

    Kategori* sudah = cariKategoriDariProduk(listKategori, produk);
    if (sudah != nullptr) {
        cout << "Produk sudah berada di kategori '" << sudah->namaKategori
             << "'. Satu produk hanya boleh punya satu kategori.\n";
        return;
    }

    if (hubungkanProduk(listKategori, idKategori, produk)) {
        cout << "Produk '" << produk->namaProduk << "' berhasil dimasukkan ke kategori.\n";
    }
}

void aksiLepas(ListKategori& listKategori, ListProduk& listProduk) {
    cout << "\n========== LEPAS PRODUK DARI KATEGORI ==========\n";
    string idProduk = bacaTeks("ID Produk : ");
    Produk* produk = cariProdukID(listProduk, idProduk);
    if (produk == nullptr) {
        cout << "Produk tidak ditemukan!\n";
        return;
    }

    if (lepasProduk(listKategori, produk)) {
        cout << "Produk '" << produk->namaProduk << "' dilepas dari kategorinya.\n";
    } else {
        cout << "Produk ini belum berada di kategori mana pun.\n";
    }
}

} // namespace

void menuKategori(ListKategori& listKategori, ListProduk& listProduk) {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "        MANAJEMEN KATEGORI\n";
        cout << "====================================\n";
        cout << "1. Tambah Kategori\n";
        cout << "2. Tampilkan Semua Kategori\n";
        cout << "3. Ubah Kategori\n";
        cout << "4. Hapus Kategori\n";
        cout << "5. Masukkan Produk ke Kategori\n";
        cout << "6. Lepas Produk dari Kategori\n";
        cout << "7. Tampilkan Produk per Kategori\n";
        cout << "0. Kembali\n";
        cout << "====================================\n";

        pilihan = bacaPilihanKategori("Pilih menu: ");

        switch (pilihan) {
            case 1:
                aksiTambah(listKategori);
                break;
            case 2:
                tampilKategori(listKategori);
                break;
            case 3:
                aksiUbah(listKategori);
                break;
            case 4:
                aksiHapus(listKategori);
                break;
            case 5:
                aksiHubungkan(listKategori, listProduk);
                break;
            case 6:
                aksiLepas(listKategori, listProduk);
                break;
            case 7: {
                string id = bacaTeks("ID Kategori : ");
                tampilProdukKategori(listKategori, id);
                break;
            }
            case 0:
                cout << "Kembali ke menu utama...\n";
                break;
            default:
                cout << "Pilihan tidak tersedia. Silakan pilih 0 sampai 7.\n";
        }
    } while (pilihan != 0);
}
