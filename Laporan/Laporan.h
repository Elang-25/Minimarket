#ifndef LAPORAN_H
#define LAPORAN_H

#include "../Produk/Produk.h"
#include "../Transaksi/Transaksi.h"

void urutProdukHarga(const ListProduk& list, bool ascending);
void urutProdukStok(const ListProduk& list, bool ascending);
void tampilLaporanStok(const ListProduk& list);
void tampilLaporanTransaksi(const ListTransaksi& list);

void menuSorting(const ListProduk& listProduk);
void menuLaporan(const ListProduk& listProduk, const ListTransaksi& listTransaksi);

#endif
