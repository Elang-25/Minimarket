#ifndef KATEGORI_H
#define KATEGORI_H

#include <string>
#include "../Produk/Produk.h"
using namespace std;

struct RelasiProduk {
    Produk* alamatProduk;
    RelasiProduk* next;
};

struct Kategori {
    string idKategori;
    string namaKategori;
    RelasiProduk* firstProduk;
    Kategori* nextKategori;
};

struct ListKategori {
    Kategori* first;
};

void createListKategori(ListKategori& list);
void menuKategori();

#endif
