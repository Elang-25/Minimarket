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

// Kategori
void createListKategori(ListKategori& list);
Kategori* createKategori(string id, string nama);
bool tambahKategori(ListKategori& list, string id, string nama);
Kategori* cariKategori(ListKategori list, string id);
bool hapusKategori(ListKategori& list, string id);
void tampilKategori(ListKategori list);

// Relasi kategori - produk
bool hubungkanProduk(Kategori* kat, Produk* prod);
void tampilProdukByKategori(Kategori* kat);
void lepasProdukDariSemuaKategori(ListKategori& list, Produk* prod);

void menuKategori();

#endif