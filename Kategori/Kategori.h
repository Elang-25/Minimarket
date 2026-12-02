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

// ---------- Inisialisasi & pencarian ----------
void createListKategori(ListKategori& list);
Kategori* cariKategori(const ListKategori& list, const string& idKategori);
Kategori* cariKategoriDariProduk(const ListKategori& list, const Produk* produk);

// ---------- Operasi kategori ----------
bool tambahKategori(ListKategori& list, const string& id, const string& nama);
bool ubahKategori(ListKategori& list, const string& id, const string& namaBaru);
bool hapusKategori(ListKategori& list, const string& id);   // gagal jika masih punya produk

// ---------- Relasi kategori - produk ----------
bool hubungkanProduk(ListKategori& list, const string& idKategori, Produk* produk);
bool lepasProduk(ListKategori& list, Produk* produk);

// DIPANGGIL MODUL PRODUK (Fino) SEBELUM delete node produk,
// supaya tidak ada pointer relasi yang menggantung.
void hapusRelasiProduk(ListKategori& list, Produk* produk);

// ---------- Tampilan ----------
void tampilKategori(const ListKategori& list);
void tampilProdukKategori(const ListKategori& list, const string& idKategori);

// ---------- Pembersihan memori ----------
void hapusSemuaKategori(ListKategori& list);

// ---------- Menu ----------
void menuKategori(ListKategori& listKategori, ListProduk& listProduk);

#endif