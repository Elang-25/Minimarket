#include "Laporan.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

namespace {

const int BATAS_STOK_MENIPIS = 5;

int bacaAngkaMenu(const string& prompt) {
    int pilihan;

    while (true) {
        cout << prompt;

        if (cin >> pilihan) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return pilihan;
        }

        cout << "Input tidak valid. Masukkan angka.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int hitungJumlahProduk(const ListProduk& list) {
    int jumlah = 0;
    Produk* bantu = list.first;

    while (bantu != nullptr) {
        jumlah++;
        bantu = bantu->next;
    }

    return jumlah;
}

Produk** salinPointerProduk(const ListProduk& list, int jumlah) {
    Produk** daftar = new Produk*[jumlah];
    Produk* bantu = list.first;
    int idx = 0;

    while (bantu != nullptr && idx < jumlah) {
        daftar[idx] = bantu;
        idx++;
        bantu = bantu->next;
    }

    return daftar;
}

void tampilTabelProduk(Produk* const* daftar, int jumlah, const string& judul) {
    cout << "\n====================================================================\n";
    cout << "  " << judul << "\n";
    cout << "====================================================================\n";
    cout << left
         << setw(4) << "No"
         << setw(10) << "ID"
         << setw(26) << "Nama Produk"
         << right
         << setw(14) << "Harga (Rp)"
         << setw(10) << "Stok" << "\n";
    cout << "--------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    for (int i = 0; i < jumlah; i++) {
        cout << left
             << setw(4) << (i + 1)
             << setw(10) << daftar[i]->idProduk
             << setw(26) << daftar[i]->namaProduk
             << right
             << setw(14) << daftar[i]->harga
             << setw(10) << daftar[i]->stok << "\n";
    }
    cout << "====================================================================\n";
}

string tentukanStatusStok(int stok) {
    if (stok <= 0) {
        return "HABIS";
    }
    if (stok <= BATAS_STOK_MENIPIS) {
        return "MENIPIS";
    }
    return "AMAN";
}

bool pilihUrutan(bool& ascending) {
    cout << "\nPilih arah pengurutan:\n";
    cout << "1. Naik (Terkecil ke Terbesar)\n";
    cout << "2. Turun (Terbesar ke Terkecil)\n";
    cout << "0. Batal\n";

    while (true) {
        int pilihan = bacaAngkaMenu("Pilihan urutan: ");
        if (pilihan == 1) {
            ascending = true;
            return true;
        }
        if (pilihan == 2) {
            ascending = false;
            return true;
        }
        if (pilihan == 0) {
            return false;
        }
        cout << "Pilihan tidak tersedia. Silakan pilih 0, 1, atau 2.\n";
    }
}

enum KriteriaSorting {
    SORT_HARGA,
    SORT_STOK
};

bool bandingkanProduk(const Produk* a, const Produk* b, KriteriaSorting kriteria, bool ascending) {
    if (kriteria == SORT_HARGA) {
        return ascending ? (a->harga > b->harga) : (a->harga < b->harga);
    }
    return ascending ? (a->stok > b->stok) : (a->stok < b->stok);
}

void urutDanTampilkanProduk(const ListProduk& list, KriteriaSorting kriteria, bool ascending, const string& judul) {
    int jumlah = hitungJumlahProduk(list);
    if (jumlah == 0) {
        cout << "\nDaftar produk masih kosong. Tidak ada data untuk diurutkan.\n";
        return;
    }

    Produk** daftar = salinPointerProduk(list, jumlah);

    // Insertion Sort pada array pointer agar urutan node SLL asli tidak berubah
    for (int i = 1; i < jumlah; i++) {
        Produk* key = daftar[i];
        int j = i - 1;

        while (j >= 0 && bandingkanProduk(daftar[j], key, kriteria, ascending)) {
            daftar[j + 1] = daftar[j];
            j--;
        }
        daftar[j + 1] = key;
    }

    tampilTabelProduk(daftar, jumlah, judul);

    delete[] daftar;
}

} // namespace

void urutProdukHarga(const ListProduk& list, bool ascending) {
    string judul = ascending ? "DAFTAR PRODUK (HARGA: TERMURAH - TERMAHAL)"
                             : "DAFTAR PRODUK (HARGA: TERMAHAL - TERMURAH)";
    urutDanTampilkanProduk(list, SORT_HARGA, ascending, judul);
}

void urutProdukStok(const ListProduk& list, bool ascending) {
    string judul = ascending ? "DAFTAR PRODUK (STOK: TERSEDIKIT - TERBANYAK)"
                             : "DAFTAR PRODUK (STOK: TERBANYAK - TERSEDIKIT)";
    urutDanTampilkanProduk(list, SORT_STOK, ascending, judul);
}

void tampilLaporanStok(const ListProduk& list) {
    if (list.first == nullptr) {
        cout << "\n[Laporan Daftar Produk & Kondisi Stok]\n";
        cout << "Belum ada data produk yang tersimpan.\n";
        return;
    }

    int totalProduk = 0;
    int totalUnitStok = 0;
    int jumlahHabis = 0;
    int jumlahMenipis = 0;
    int jumlahAman = 0;
    double totalNilaiStok = 0.0;

    cout << "\n================================================================================\n";
    cout << "                   LAPORAN DAFTAR PRODUK DAN KONDISI STOK\n";
    cout << "================================================================================\n";
    cout << left
         << setw(4) << "No"
         << setw(10) << "ID"
         << setw(24) << "Nama Produk"
         << right
         << setw(14) << "Harga (Rp)"
         << setw(8) << "Stok"
         << setw(18) << "Nilai Stok (Rp)"
         << "  " << left << setw(10) << "Status" << "\n";
    cout << "--------------------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    Produk* bantu = list.first;
    while (bantu != nullptr) {
        totalProduk++;
        totalUnitStok += bantu->stok;
        double nilaiItem = bantu->harga * bantu->stok;
        totalNilaiStok += nilaiItem;

        string status = tentukanStatusStok(bantu->stok);
        if (status == "HABIS") {
            jumlahHabis++;
        } else if (status == "MENIPIS") {
            jumlahMenipis++;
        } else {
            jumlahAman++;
        }

        cout << left
             << setw(4) << totalProduk
             << setw(10) << bantu->idProduk
             << setw(24) << bantu->namaProduk
             << right
             << setw(14) << bantu->harga
             << setw(8) << bantu->stok
             << setw(18) << nilaiItem
             << "  " << left << setw(10) << status << "\n";

        bantu = bantu->next;
    }

    cout << "--------------------------------------------------------------------------------\n";
    cout << "Ringkasan Kondisi Stok:\n";
    cout << "  Total Jenis Produk : " << totalProduk << "\n";
    cout << "  Total Unit Stok    : " << totalUnitStok << "\n";
    cout << "  Total Nilai Aset   : Rp" << totalNilaiStok << "\n";
    cout << "  Stok Aman (> " << BATAS_STOK_MENIPIS << ")    : " << jumlahAman << " produk\n";
    cout << "  Stok Menipis (1-" << BATAS_STOK_MENIPIS << ") : " << jumlahMenipis << " produk\n";
    cout << "  Stok Habis (0)     : " << jumlahHabis << " produk\n";
    cout << "================================================================================\n";
}

void tampilLaporanTransaksi(const ListTransaksi& list) {
    if (list.first == nullptr) {
        cout << "\n[Rekap Transaksi dan Pendapatan]\n";
        cout << "Belum ada transaksi yang tercatat.\n";
        return;
    }

    int totalTransaksi = 0;
    int totalItemTerjual = 0;
    double totalPendapatan = 0.0;

    cout << "\n================================================================================\n";
    cout << "                       REKAP TRANSAKSI DAN PENDAPATAN\n";
    cout << "================================================================================\n";
    cout << left
         << setw(4) << "No"
         << setw(12) << "ID Trx"
         << setw(20) << "Pelanggan"
         << setw(20) << "Waktu"
         << right
         << setw(8) << "Item"
         << setw(16) << "Total (Rp)" << "\n";
    cout << "--------------------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    Transaksi* trx = list.first;
    while (trx != nullptr) {
        totalTransaksi++;

        int itemTransaksi = 0;
        DetailTransaksi* det = trx->firstDetail;
        while (det != nullptr) {
            itemTransaksi += det->jumlah;
            det = det->next;
        }

        totalItemTerjual += itemTransaksi;
        totalPendapatan += trx->total;

        cout << left
             << setw(4) << totalTransaksi
             << setw(12) << trx->idTransaksi
             << setw(20) << trx->namaPelanggan
             << setw(20) << trx->waktuTransaksi
             << right
             << setw(8) << itemTransaksi
             << setw(16) << trx->total << "\n";

        trx = trx->next;
    }

    double rataRata = totalPendapatan / totalTransaksi;

    cout << "--------------------------------------------------------------------------------\n";
    cout << "Ringkasan Pendapatan:\n";
    cout << "  Total Transaksi    : " << totalTransaksi << "\n";
    cout << "  Total Item Terjual : " << totalItemTerjual << "\n";
    cout << "  Total Pendapatan   : Rp" << totalPendapatan << "\n";
    cout << "  Rata-rata / Trx    : Rp" << rataRata << "\n";
    cout << "================================================================================\n";
}

void menuSorting(const ListProduk& listProduk) {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "            SORTING PRODUK\n";
        cout << "========================================\n";
        cout << "1. Urutkan Produk Berdasarkan Harga\n";
        cout << "2. Urutkan Produk Berdasarkan Stok\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilihan = bacaAngkaMenu("Pilih menu sorting: ");

        switch (pilihan) {
            case 1: {
                bool ascending = true;
                if (pilihUrutan(ascending)) {
                    urutProdukHarga(listProduk, ascending);
                }
                break;
            }
            case 2: {
                bool ascending = true;
                if (pilihUrutan(ascending)) {
                    urutProdukStok(listProduk, ascending);
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak tersedia. Silakan pilih 0 sampai 2.\n";
        }
    } while (pilihan != 0);
}

void menuLaporan(const ListProduk& listProduk, const ListTransaksi& listTransaksi) {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "          LAPORAN MINIMARKET\n";
        cout << "========================================\n";
        cout << "1. Laporan Daftar Produk & Kondisi Stok\n";
        cout << "2. Rekap Transaksi & Pendapatan\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilihan = bacaAngkaMenu("Pilih menu laporan: ");

        switch (pilihan) {
            case 1:
                tampilLaporanStok(listProduk);
                break;
            case 2:
                tampilLaporanTransaksi(listTransaksi);
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak tersedia. Silakan pilih 0 sampai 2.\n";
        }
    } while (pilihan != 0);
}
