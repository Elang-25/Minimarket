#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <string>
#include "../Produk/Produk.h"
#include "../Pelanggan/Pelanggan.h"
using namespace std;

struct DetailTransaksi {
    string idProduk;
    string namaProduk;
    int jumlah;
    double hargaSatuan;
    double subtotal;
    DetailTransaksi* next;
};

struct Transaksi {
    string idTransaksi;
    string namaPelanggan;
    string waktuTransaksi;
    double total;
    DetailTransaksi* firstDetail;
    Transaksi* prev;
    Transaksi* next;
};

struct ListTransaksi {
    Transaksi* first;
    Transaksi* last;
};

void createListTransaksi(ListTransaksi& list);
void buatTransaksi(ListTransaksi& listTransaksi, ListProduk& listProduk, QueuePelanggan& antrean);
double hitungTotal(const DetailTransaksi* firstDetail);
void tampilRiwayat(const ListTransaksi& list);
void tampilDetailTransaksi(const Transaksi* trx);
Transaksi* cariTransaksi(ListTransaksi& list, const string& idTransaksi);
void hapusSemuaTransaksi(ListTransaksi& list);

// Signature berubah: menerima list transaksi, list produk, dan antrean pelanggan
void menuTransaksi(ListTransaksi& listTransaksi, ListProduk& listProduk, QueuePelanggan& antrean);

#endif