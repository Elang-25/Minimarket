#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <string>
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
void menuTransaksi();

#endif
