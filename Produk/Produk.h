#ifndef PRODUK_H
#define PRODUK_H

#include <string>
using namespace std;

struct Produk {
    string idProduk;
    string namaProduk;
    double harga;
    int stok;
    Produk* next;
};

struct ListProduk {
    Produk* first;
};

void createListProduk(ListProduk& list);
void menuProduk(ListProduk& list);
Produk* cariProdukID(ListProduk& list, string id);
void hapusSemuaProduk(ListProduk& list);

#endif
