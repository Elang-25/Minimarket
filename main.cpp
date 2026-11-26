#include <iostream>
#include <limits>
using namespace std;

// Menu utama sementara.
// Pemanggilan fungsi modul akan ditambahkan setelah kontrak ADT
// dan nama fungsi disepakati seluruh anggota.

int main() {
    int pilihan;

    do {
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
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cout << "Input harus berupa angka.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (pilihan) {
            case 1:
                cout << "Modul Manajemen Produk belum diintegrasikan.\n";
                break;
            case 2:
                cout << "Modul Manajemen Kategori belum diintegrasikan.\n";
                break;
            case 3:
                cout << "Modul Transaksi dan Riwayat belum diintegrasikan.\n";
                break;
            case 4:
                cout << "Modul Antrean Pelanggan belum diintegrasikan.\n";
                break;
            case 5:
                cout << "Modul Undo belum diintegrasikan.\n";
                break;
            case 6:
                cout << "Modul Sorting belum diintegrasikan.\n";
                break;
            case 7:
                cout << "Modul Laporan belum diintegrasikan.\n";
                break;
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak tersedia. Silakan coba lagi.\n";
        }

    } while (pilihan != 0);

    return 0;
}
