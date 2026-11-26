#include "Pelanggan.h"
#include <iostream>
using namespace std;

void createQueuePelanggan(QueuePelanggan& queue) {
    queue.front = nullptr;
    queue.rear = nullptr;
}

void createStackUndo(StackUndo& stack) {
    stack.top = nullptr;
}

void menuPelanggan() {
    cout << "\n[Antrean Pelanggan]\n";
    cout << "Modul antrean pelanggan masih berupa kerangka. Implementasi Queue belum tersedia.\n";
}

void menuUndo() {
    cout << "\n[Undo Operasi]\n";
    cout << "Modul Undo masih berupa kerangka. Implementasi Stack dan pembatalan aksi belum tersedia.\n";
}
