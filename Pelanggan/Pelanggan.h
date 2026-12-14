#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <string>
using namespace std;

struct Pelanggan {
    string idPelanggan;
    string namaPelanggan;
    Pelanggan* next;
};

struct QueuePelanggan {
    Pelanggan* front;
    Pelanggan* rear;
};

struct AksiUndo {
    string jenisData;
    string jenisAksi;
    string idTarget;
    string idProduk;
    string namaProduk;
    double hargaProduk;
    int stokProduk;
    string idKategori;
    string namaKategori;
    AksiUndo* next;
};

struct StackUndo {
    AksiUndo* top;
};

void createQueuePelanggan(QueuePelanggan& queue);
void createStackUndo(StackUndo& stack);

bool isQueuePelangganEmpty(const QueuePelanggan& queue);
void enqueuePelanggan(QueuePelanggan& queue, const string& idPelanggan, const string& namaPelanggan);
bool dequeuePelanggan(QueuePelanggan& queue, Pelanggan& pelangganKeluar);
void tampilQueuePelanggan(const QueuePelanggan& queue);
void clearQueuePelanggan(QueuePelanggan& queue);

bool isStackUndoEmpty(const StackUndo& stack);
void pushUndo(StackUndo& stack, const AksiUndo& aksi);
bool popUndo(StackUndo& stack, AksiUndo& aksiKeluar);
void tampilStackUndo(const StackUndo& stack);
void clearStackUndo(StackUndo& stack);

// Signature berubah: menerima antrean yang dipakai bersama menuTransaksi
void menuPelanggan(QueuePelanggan& antrean);
void menuUndo();

#endif
