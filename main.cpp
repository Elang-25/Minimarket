#include <iostream>
#include <limits>
#include "Produk/Produk.h"
#include "Kategori/Kategori.h"
#include "Transaksi/Transaksi.h"
#include "Pelanggan/Pelanggan.h"
#include "Laporan/Laporan.h"

using namespace std;

int bacaPilihan() {
    int pilihan;

    while (true) {
        cout << "Pilih menu: ";

        if (cin >> pilihan) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return pilihan;
        }

        if (cin.eof()) {        // input habis: keluar, jangan berulang terus
            return 0;
        }

        cout << "Input tidak valid. Masukkan angka.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void tampilMenuUtama() {
    cout << "\n========================================\n";
    cout << "       SISTEM MANAJEMEN MINIMARKET\n";
    cout << "========================================\n";
    cout << "1. Manajemen Produk\n";
    cout << "2. Manajemen Kategori\n";
    cout << "3. Transaksi dan Riwayat\n";
    cout << "4. Antrean Pelanggan\n";
    cout << "5. Undo Operasi\n";
    cout << "6. Sorting Produk\n";
    cout << "7. Laporan Minimarket\n";
    cout << "0. Keluar\n";
    cout << "========================================\n";
}

int main() {
    int pilihan;

    ListProduk daftarProduk;
    createListProduk(daftarProduk);

    ListKategori daftarKategori;
    createListKategori(daftarKategori);

    ListTransaksi daftarTransaksi;
    createListTransaksi(daftarTransaksi);

    QueuePelanggan antrean;
    createQueuePelanggan(antrean);

    do {
        tampilMenuUtama();
        pilihan = bacaPilihan();

        switch (pilihan) {
            case 1:
                menuProduk(daftarProduk);
                break;
            case 2:
                menuKategori(daftarKategori, daftarProduk);
                break;
            case 3:
                menuTransaksi(daftarTransaksi, daftarProduk, antrean);
                break;
            case 4:
                menuPelanggan(antrean);
                break;
            case 5:
                menuUndo();
                break;
            case 6:
                menuSorting(daftarProduk);
                break;
            case 7:
                menuLaporan(daftarProduk, daftarTransaksi);
                break;
            case 0:
                cout << "Terima kasih. Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak tersedia. Silakan pilih 0 sampai 7.\n";
        }

    } while (pilihan != 0);

    // Bebaskan memori dinamis
    clearQueuePelanggan(antrean);
    hapusSemuaTransaksi(daftarTransaksi);
    hapusSemuaKategori(daftarKategori);

    return 0;
}
