#include "Pelanggan.h"
#include <iostream>
#include <limits>
using namespace std;

namespace {
    int bacaPilihanLokal(const string& label) {
        int pilihan;
        while (true) {
            cout << label;
            if (cin >> pilihan) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return pilihan;
            }
            cout << "Input tidak valid. Masukkan angka.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    string bacaBarisTeks(const string& label) {
        string teks;
        cout << label;
        getline(cin, teks);
        return teks;
    }

    double bacaHarga(const string& label) {
        double nilai;
        while (true) {
            cout << label;
            if (cin >> nilai && nilai >= 0.0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return nilai;
            }
            cout << "Input tidak valid. Masukkan angka >= 0.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    int bacaStok(const string& label) {
        int nilai;
        while (true) {
            cout << label;
            if (cin >> nilai && nilai >= 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return nilai;
            }
            cout << "Input tidak valid. Masukkan bilangan bulat >= 0.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void createQueuePelanggan(QueuePelanggan& queue) {
    queue.front = nullptr;
    queue.rear = nullptr;
}

void createStackUndo(StackUndo& stack) {
    stack.top = nullptr;
}

bool isQueuePelangganEmpty(const QueuePelanggan& queue) {
    return queue.front == nullptr;
}

void enqueuePelanggan(QueuePelanggan& queue, const string& idPelanggan, const string& namaPelanggan) {
    Pelanggan* baru = new Pelanggan;
    baru->idPelanggan = idPelanggan;
    baru->namaPelanggan = namaPelanggan;
    baru->next = nullptr;

    if (isQueuePelangganEmpty(queue)) {
        queue.front = baru;
        queue.rear = baru;
    } else {
        queue.rear->next = baru;
        queue.rear = baru;
    }
}

bool dequeuePelanggan(QueuePelanggan& queue, Pelanggan& pelangganKeluar) {
    if (isQueuePelangganEmpty(queue)) {
        return false;
    }

    Pelanggan* hapus = queue.front;
    pelangganKeluar = *hapus;
    queue.front = queue.front->next;

    if (queue.front == nullptr) {
        queue.rear = nullptr;
    }

    delete hapus;
    return true;
}

void tampilQueuePelanggan(const QueuePelanggan& queue) {
    if (isQueuePelangganEmpty(queue)) {
        cout << "Antrean pelanggan sedang kosong.\n";
        return;
    }

    cout << "\n--- Daftar Antrean Pelanggan (FIFO: Depan -> Belakang) ---\n";
    Pelanggan* current = queue.front;
    int nomor = 1;
    while (current != nullptr) {
        cout << nomor << ". [" << current->idPelanggan << "] " << current->namaPelanggan << "\n";
        current = current->next;
        nomor++;
    }
}

void clearQueuePelanggan(QueuePelanggan& queue) {
    Pelanggan dummy;
    while (dequeuePelanggan(queue, dummy)) {
    }
}

bool isStackUndoEmpty(const StackUndo& stack) {
    return stack.top == nullptr;
}

void pushUndo(StackUndo& stack, const AksiUndo& aksi) {
    AksiUndo* baru = new AksiUndo;
    *baru = aksi;
    baru->next = stack.top;
    stack.top = baru;
}

bool popUndo(StackUndo& stack, AksiUndo& aksiKeluar) {
    if (isStackUndoEmpty(stack)) {
        return false;
    }

    AksiUndo* hapus = stack.top;
    aksiKeluar = *hapus;
    stack.top = stack.top->next;
    delete hapus;
    return true;
}

void tampilStackUndo(const StackUndo& stack) {
    if (isStackUndoEmpty(stack)) {
        cout << "Riwayat aksi undo masih kosong.\n";
        return;
    }

    cout << "\n--- Riwayat Aksi (LIFO: Paling Baru -> Paling Lama) ---\n";
    AksiUndo* current = stack.top;
    int nomor = 1;
    while (current != nullptr) {
        cout << nomor << ". [" << current->jenisData << " | " << current->jenisAksi
             << "] Target: " << current->idTarget;
        if (!current->namaProduk.empty()) {
            cout << " | Produk: " << current->namaProduk
                 << " (ID: " << current->idProduk
                 << ", Harga: " << current->hargaProduk
                 << ", Stok: " << current->stokProduk << ")";
        }
        if (!current->namaKategori.empty()) {
            cout << " | Kategori: " << current->namaKategori
                 << " (ID: " << current->idKategori << ")";
        }
        cout << "\n";
        current = current->next;
        nomor++;
    }
}

void clearStackUndo(StackUndo& stack) {
    AksiUndo dummy;
    while (popUndo(stack, dummy)) {
    }
}

void menuPelanggan() {
    QueuePelanggan queue;
    createQueuePelanggan(queue);

    int pilihan;
    do {
        cout << "\n========================================\n";
        cout << "          MENU ANTREAN PELANGGAN\n";
        cout << "========================================\n";
        cout << "1. Tambah Pelanggan ke Antrean (Enqueue)\n";
        cout << "2. Layani Pelanggan Terdepan (Dequeue)\n";
        cout << "3. Tampilkan Semua Antrean\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilihan = bacaPilihanLokal("Pilih menu pelanggan: ");

        switch (pilihan) {
            case 1: {
                string id = bacaBarisTeks("Masukkan ID Pelanggan: ");
                string nama = bacaBarisTeks("Masukkan Nama Pelanggan: ");
                if (id.empty() || nama.empty()) {
                    cout << "ID dan Nama Pelanggan tidak boleh kosong.\n";
                } else {
                    enqueuePelanggan(queue, id, nama);
                    cout << "Pelanggan [" << id << "] " << nama << " masuk ke antrean.\n";
                }
                break;
            }
            case 2: {
                Pelanggan dilayani;
                if (dequeuePelanggan(queue, dilayani)) {
                    cout << "Pelanggan yang dilayani: [" << dilayani.idPelanggan
                         << "] " << dilayani.namaPelanggan << "\n";
                } else {
                    cout << "Tidak ada pelanggan dalam antrean.\n";
                }
                break;
            }
            case 3:
                tampilQueuePelanggan(queue);
                break;
            case 0:
                clearQueuePelanggan(queue);
                cout << "Kembali ke menu utama.\n";
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 0);
}

void menuUndo() {
    StackUndo stack;
    createStackUndo(stack);

    int pilihan;
    do {
        cout << "\n========================================\n";
        cout << "            MENU UNDO OPERASI\n";
        cout << "========================================\n";
        cout << "1. Catat Aksi Baru (Push)\n";
        cout << "2. Batalkan Aksi Terakhir (Pop / Undo)\n";
        cout << "3. Lihat Riwayat Aksi\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "========================================\n";

        pilihan = bacaPilihanLokal("Pilih menu undo: ");

        switch (pilihan) {
            case 1: {
                AksiUndo aksi{};
                aksi.jenisData = bacaBarisTeks("Jenis Data (Produk/Kategori): ");
                aksi.jenisAksi = bacaBarisTeks("Jenis Aksi (Tambah/Ubah/Hapus): ");
                aksi.idTarget = bacaBarisTeks("ID Target: ");
                aksi.idProduk = bacaBarisTeks("ID Produk (kosongkan jika bukan produk): ");
                aksi.namaProduk = bacaBarisTeks("Nama Produk (kosongkan jika bukan produk): ");
                if (!aksi.namaProduk.empty() || !aksi.idProduk.empty()) {
                    aksi.hargaProduk = bacaHarga("Harga Produk: ");
                    aksi.stokProduk = bacaStok("Stok Produk: ");
                } else {
                    aksi.hargaProduk = 0.0;
                    aksi.stokProduk = 0;
                }
                aksi.idKategori = bacaBarisTeks("ID Kategori (kosongkan jika bukan kategori): ");
                aksi.namaKategori = bacaBarisTeks("Nama Kategori (kosongkan jika bukan kategori): ");

                pushUndo(stack, aksi);
                cout << "Aksi [" << aksi.jenisData << " - " << aksi.jenisAksi << "] berhasil dicatat.\n";
                break;
            }
            case 2: {
                AksiUndo dibatalkan;
                if (popUndo(stack, dibatalkan)) {
                    cout << "Aksi terakhir dibatalkan: [" << dibatalkan.jenisData
                         << " | " << dibatalkan.jenisAksi << "] ID Target: "
                         << dibatalkan.idTarget << "\n";
                } else {
                    cout << "Tidak ada aksi yang dapat di-undo.\n";
                }
                break;
            }
            case 3:
                tampilStackUndo(stack);
                break;
            case 0:
                clearStackUndo(stack);
                cout << "Kembali ke menu utama.\n";
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 0);
}