#include "Transaksi.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <ctime>
#include <cctype>

using namespace std;

// ==========================================
// FUNGSI PEMBANTU
// ==========================================

static void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int bacaAngka(const string& prompt) {
    int nilai;

    while (true) {
        cout << prompt;

        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }

        cout << "Input tidak valid. Masukkan angka.\n";
        bersihkanInput();
    }
}

static string waktuSekarang() {
    time_t t = time(nullptr);
    tm* lt = localtime(&t);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", lt);
    return string(buf);
}

static string buatIdTransaksi(ListTransaksi& list) {
    static int counter = 0;
    string id;

    do {
        counter++;
        ostringstream oss;
        oss << "TRX" << setfill('0') << setw(3) << counter;
        id = oss.str();
    } while (cariTransaksi(list, id) != nullptr);

    return id;
}

static void hapusDaftarDetail(DetailTransaksi* first) {
    while (first != nullptr) {
        DetailTransaksi* hapus = first;
        first = first->next;
        delete hapus;
    }
}

static void tampilDetailBaris(const DetailTransaksi* first) {
    cout << left
         << setw(4) << "No"
         << setw(10) << "ID"
         << setw(24) << "Nama Produk"
         << right
         << setw(8) << "Jumlah"
         << setw(14) << "Harga (Rp)"
         << setw(16) << "Subtotal (Rp)" << "\n";
    cout << "------------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    int no = 0;
    for (const DetailTransaksi* d = first; d != nullptr; d = d->next) {
        no++;
        cout << left
             << setw(4) << no
             << setw(10) << d->idProduk
             << setw(24) << d->namaProduk
             << right
             << setw(8) << d->jumlah
             << setw(14) << d->hargaSatuan
             << setw(16) << d->subtotal << "\n";
    }
    cout << "------------------------------------------------------------------------\n";
}

// ==========================================
// INISIALISASI
// ==========================================

void createListTransaksi(ListTransaksi& list) {
    list.first = nullptr;
    list.last = nullptr;
}

// ==========================================
// HITUNG TOTAL
// ==========================================

double hitungTotal(const DetailTransaksi* firstDetail) {
    double total = 0.0;

    for (const DetailTransaksi* d = firstDetail; d != nullptr; d = d->next) {
        total += d->subtotal;
    }

    return total;
}

// ==========================================
// CARI TRANSAKSI
// ==========================================

Transaksi* cariTransaksi(ListTransaksi& list, const string& idTransaksi) {
    Transaksi* bantu = list.first;

    while (bantu != nullptr) {
        if (bantu->idTransaksi == idTransaksi) {
            return bantu;
        }
        bantu = bantu->next;
    }

    return nullptr;
}

// ==========================================
// BUAT TRANSAKSI
// ==========================================

void buatTransaksi(ListTransaksi& listTransaksi, ListProduk& listProduk, QueuePelanggan& antrean) {
    cout << "\n========== BUAT TRANSAKSI BARU ==========\n";

    if (listProduk.first == nullptr) {
        cout << "Belum ada produk. Tambahkan produk terlebih dahulu.\n";
        return;
    }

    string namaPelanggan;
    bool dariAntrean = false;

    // Jika ada antrean, tawarkan pelanggan terdepan (FIFO)
    if (!isQueuePelangganEmpty(antrean)) {
        cout << "Pelanggan terdepan di antrean: ["
             << antrean.front->idPelanggan << "] "
             << antrean.front->namaPelanggan << "\n";

        char pakai;
        cout << "Layani pelanggan ini? (Y/N): ";
        cin >> pakai;
        bersihkanInput();

        if (toupper(static_cast<unsigned char>(pakai)) == 'Y') {
            namaPelanggan = antrean.front->namaPelanggan;
            dariAntrean = true;
        }
    }

    if (!dariAntrean) {
        cout << "Nama Pelanggan (kosongkan untuk 'Umum'): ";
        getline(cin, namaPelanggan);
        if (namaPelanggan.empty()) {
            namaPelanggan = "Umum";
        }
    }

    DetailTransaksi* firstDetail = nullptr;
    DetailTransaksi* lastDetail = nullptr;

    cout << "\nMasukkan barang yang dibeli. Ketik 0 pada ID Produk jika selesai.\n";

    while (true) {
        string idProduk;
        cout << "\nID Produk: ";
        getline(cin, idProduk);

        if (idProduk == "0") {
            break;
        }
        if (idProduk.empty()) {
            cout << "ID produk tidak boleh kosong!\n";
            continue;
        }

        Produk* produk = cariProdukID(listProduk, idProduk);
        if (produk == nullptr) {
            cout << "Produk tidak ditemukan!\n";
            continue;
        }

        cout << "Produk : " << produk->namaProduk
             << " | Rp" << fixed << setprecision(2) << produk->harga
             << " | Stok: " << produk->stok << "\n";

        // Cek apakah produk sudah ada di keranjang
        DetailTransaksi* sudahAda = nullptr;
        for (DetailTransaksi* d = firstDetail; d != nullptr; d = d->next) {
            if (d->idProduk == produk->idProduk) {
                sudahAda = d;
                break;
            }
        }
        int jumlahSebelumnya = (sudahAda != nullptr) ? sudahAda->jumlah : 0;

        int jumlah = bacaAngka("Jumlah : ");
        if (jumlah <= 0) {
            cout << "Jumlah harus lebih dari 0!\n";
            continue;
        }
        if (jumlah + jumlahSebelumnya > produk->stok) {
            cout << "Stok tidak mencukupi! Sisa stok yang bisa dibeli: "
                 << (produk->stok - jumlahSebelumnya) << "\n";
            continue;
        }

        if (sudahAda != nullptr) {
            sudahAda->jumlah += jumlah;
            sudahAda->subtotal = sudahAda->jumlah * sudahAda->hargaSatuan;
        } else {
            DetailTransaksi* baru = new DetailTransaksi;
            baru->idProduk = produk->idProduk;
            baru->namaProduk = produk->namaProduk;      // snapshot
            baru->jumlah = jumlah;
            baru->hargaSatuan = produk->harga;          // snapshot
            baru->subtotal = jumlah * produk->harga;
            baru->next = nullptr;

            if (firstDetail == nullptr) {
                firstDetail = baru;
            } else {
                lastDetail->next = baru;
            }
            lastDetail = baru;
        }

        cout << "Barang ditambahkan ke keranjang.\n";
    }

    if (firstDetail == nullptr) {
        cout << "\nKeranjang kosong. Transaksi dibatalkan.\n";
        return;
    }

    double total = hitungTotal(firstDetail);

    cout << "\n========== RINGKASAN TRANSAKSI ==========\n";
    cout << "Pelanggan : " << namaPelanggan << "\n\n";
    tampilDetailBaris(firstDetail);
    cout << "TOTAL     : Rp" << fixed << setprecision(2) << total << "\n";

    char konfirmasi;
    cout << "\nProses transaksi ini? (Y/N): ";
    cin >> konfirmasi;
    bersihkanInput();

    if (toupper(static_cast<unsigned char>(konfirmasi)) != 'Y') {
        hapusDaftarDetail(firstDetail);
        cout << "Transaksi dibatalkan. Stok tidak berubah.\n";
        return;
    }

    // Transaksi berhasil: baru kurangi stok
    for (DetailTransaksi* d = firstDetail; d != nullptr; d = d->next) {
        Produk* produk = cariProdukID(listProduk, d->idProduk);
        if (produk != nullptr) {
            produk->stok -= d->jumlah;
        }
    }

    Transaksi* baru = new Transaksi;
    baru->idTransaksi = buatIdTransaksi(listTransaksi);
    baru->namaPelanggan = namaPelanggan;
    baru->waktuTransaksi = waktuSekarang();
    baru->total = total;
    baru->firstDetail = firstDetail;
    baru->next = nullptr;
    baru->prev = listTransaksi.last;

    if (listTransaksi.first == nullptr) {
        listTransaksi.first = baru;
    } else {
        listTransaksi.last->next = baru;
    }
    listTransaksi.last = baru;

    // Pelanggan keluar dari antrean hanya setelah transaksi berhasil
    if (dariAntrean) {
        Pelanggan keluar;
        dequeuePelanggan(antrean, keluar);
    }

    cout << "\nTransaksi berhasil! ID Transaksi: " << baru->idTransaksi << "\n";
}

// ==========================================
// TAMPIL DETAIL & RIWAYAT
// ==========================================

void tampilDetailTransaksi(const Transaksi* trx) {
    if (trx == nullptr) {
        cout << "Transaksi tidak ditemukan.\n";
        return;
    }

    cout << "\n========== DETAIL TRANSAKSI ==========\n";
    cout << "ID Transaksi : " << trx->idTransaksi << "\n";
    cout << "Pelanggan    : " << trx->namaPelanggan << "\n";
    cout << "Waktu        : " << trx->waktuTransaksi << "\n\n";
    tampilDetailBaris(trx->firstDetail);
    cout << "TOTAL        : Rp" << fixed << setprecision(2) << trx->total << "\n";
}

void tampilRiwayat(const ListTransaksi& list) {
    cout << "\n=============================== RIWAYAT TRANSAKSI ===============================\n";

    if (list.first == nullptr) {
        cout << "Belum ada transaksi yang tercatat.\n";
        return;
    }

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
    int no = 0;
    for (const Transaksi* t = list.first; t != nullptr; t = t->next) {
        no++;
        int item = 0;
        for (const DetailTransaksi* d = t->firstDetail; d != nullptr; d = d->next) {
            item += d->jumlah;
        }

        cout << left
             << setw(4) << no
             << setw(12) << t->idTransaksi
             << setw(20) << t->namaPelanggan
             << setw(20) << t->waktuTransaksi
             << right
             << setw(8) << item
             << setw(16) << t->total << "\n";
    }
    cout << "--------------------------------------------------------------------------------\n";
}

static void tampilRiwayatTerbalik(const ListTransaksi& list) {
    cout << "\n======== RIWAYAT TRANSAKSI (TERBARU KE TERLAMA) ========\n";

    if (list.last == nullptr) {
        cout << "Belum ada transaksi yang tercatat.\n";
        return;
    }

    cout << fixed << setprecision(2);
    for (const Transaksi* t = list.last; t != nullptr; t = t->prev) {
        cout << t->idTransaksi << " | " << t->waktuTransaksi
             << " | " << t->namaPelanggan
             << " | Rp" << t->total << "\n";
    }
}

static void lihatDetailById(ListTransaksi& list) {
    if (list.first == nullptr) {
        cout << "\nBelum ada transaksi yang tercatat.\n";
        return;
    }

    string id;
    cout << "\nMasukkan ID Transaksi (contoh TRX001): ";
    getline(cin, id);

    if (id.empty()) {
        cout << "ID transaksi tidak boleh kosong!\n";
        return;
    }

    // Samakan huruf besar agar tidak sensitif huruf
    for (char& c : id) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }

    Transaksi* trx = cariTransaksi(list, id);
    if (trx == nullptr) {
        cout << "Transaksi dengan ID tersebut tidak ditemukan.\n";
        return;
    }

    tampilDetailTransaksi(trx);
}

// ==========================================
// HAPUS SELURUH DATA (dipanggil saat program selesai)
// ==========================================

void hapusSemuaTransaksi(ListTransaksi& list) {
    Transaksi* bantu = list.first;

    while (bantu != nullptr) {
        Transaksi* hapus = bantu;
        bantu = bantu->next;

        hapusDaftarDetail(hapus->firstDetail);
        delete hapus;
    }

    list.first = nullptr;
    list.last = nullptr;
}

// ==========================================
// MENU TRANSAKSI
// ==========================================

void menuTransaksi(ListTransaksi& listTransaksi, ListProduk& listProduk, QueuePelanggan& antrean) {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "       TRANSAKSI DAN RIWAYAT\n";
        cout << "====================================\n";
        cout << "1. Buat Transaksi Baru\n";
        cout << "2. Tampilkan Riwayat Transaksi\n";
        cout << "3. Riwayat Terbaru ke Terlama\n";
        cout << "4. Lihat Detail Transaksi\n";
        cout << "0. Kembali\n";
        cout << "====================================\n";

        pilihan = bacaAngka("Pilih menu: ");

        switch (pilihan) {
            case 1:
                buatTransaksi(listTransaksi, listProduk, antrean);
                break;
            case 2:
                tampilRiwayat(listTransaksi);
                break;
            case 3:
                tampilRiwayatTerbalik(listTransaksi);
                break;
            case 4:
                lihatDetailById(listTransaksi);
                break;
            case 0:
                cout << "Kembali ke menu utama...\n";
                break;
            default:
                cout << "Pilihan tidak tersedia. Silakan pilih 0 sampai 4.\n";
        }
    } while (pilihan != 0);
}