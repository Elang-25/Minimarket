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
void menuPelanggan();
void menuUndo();

#endif
