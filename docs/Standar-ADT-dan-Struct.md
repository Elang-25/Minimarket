# Standar ADT dan Struktur Data
## Sistem Manajemen Minimarket Berbasis CLI

Dokumen ini menjadi acuan bersama sebelum setiap anggota mulai membuat file `.h` dan `.cpp`. Tujuannya agar nama data, tipe data, pointer, dan hubungan antar-modul konsisten.

> **Penting:** Jangan mengganti nama field atau tipe data bersama secara sepihak. Jika ada perubahan, diskusikan dahulu dengan Elang dan anggota modul yang terdampak.

---

## 1. Aturan Penulisan Bersama

1. Bahasa pemrograman: C++.
2. Setiap modul memiliki file deklarasi `.h` dan implementasi `.cpp`.
3. Gunakan `struct` untuk menyimpan data.
4. Gunakan `string` untuk ID dan nama. ID disimpan sebagai teks agar bisa memuat huruf atau angka nol di depan.
5. Gunakan `double` untuk harga dan nilai uang.
6. Gunakan `int` untuk stok, jumlah barang, dan pilihan menu.
7. Nama struct menggunakan PascalCase, sedangkan nama variabel dan fungsi menggunakan camelCase.
8. Setiap pointer yang dibuat dengan `new` harus memiliki proses penghapusan yang sesuai.
9. Data disimpan di memori selama program berjalan; belum menggunakan database atau penyimpanan permanen.
10. Jangan membuat salinan struct yang memiliki pointer tanpa memahami kepemilikan pointer tersebut.

## 2. Struktur Data Utama

### A. Produk — Fino

Produk disimpan dalam **Singly Linked List (SLL)**. Satu node mewakili satu produk.

```cpp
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
```

Keterangan:
- `idProduk`: kode unik produk.
- `namaProduk`: nama produk.
- `harga`: harga satuan produk.
- `stok`: jumlah stok tersedia.
- `next`: alamat node produk berikutnya.
- `first`: alamat node pertama pada daftar produk.

Aturan:
- `idProduk` tidak boleh duplikat.
- Penghapusan produk harus memeriksa apakah produk masih dipakai dalam transaksi aktif atau relasi kategori.
- Riwayat transaksi menyimpan salinan nama dan harga saat transaksi terjadi, bukan bergantung pada node produk yang masih ada.

### B. Kategori dan Relasi Produk — Naima

Kategori memiliki daftar relasi menuju node produk. Pola ini digunakan sebagai **Multi Linked List**: satu kategori dapat terhubung dengan banyak produk, sedangkan data produk utama tetap disimpan pada SLL milik Fino.

```cpp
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
```

Keterangan:
- `idKategori`: kode unik kategori.
- `namaKategori`: nama kategori.
- `firstProduk`: relasi produk pertama pada kategori tersebut.
- `alamatProduk`: pointer menuju node Produk pada SLL utama.
- `next`: relasi produk berikutnya.
- `nextKategori`: kategori berikutnya.

Aturan:
- Produk tidak disalin ke dalam node relasi; relasi hanya menyimpan pointer ke produk utama.
- Saat produk dihapus, semua relasi yang menunjuk produk tersebut harus dihapus terlebih dahulu.
- Kategori tidak boleh dihapus jika masih memiliki produk, kecuali seluruh relasinya dipindahkan atau dihapus sesuai keputusan tim.
- Untuk versi awal, satu produk hanya boleh masuk ke satu kategori. Jika tim ingin satu produk masuk ke beberapa kategori, aturan ini harus disepakati dan validasi disesuaikan.

### C. Transaksi dan Detail Transaksi — Fatimah

Riwayat transaksi disimpan dalam **Doubly Linked List (DLL)**. Setiap transaksi memiliki daftar detail barang yang dibeli.

```cpp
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
```

Keterangan:
- `idTransaksi`: kode unik transaksi.
- `namaPelanggan`: nama pelanggan pada transaksi.
- `waktuTransaksi`: waktu transaksi dalam bentuk teks.
- `total`: jumlah seluruh subtotal.
- `firstDetail`: detail barang pertama.
- `prev` dan `next`: pointer transaksi sebelumnya dan berikutnya.
- `hargaSatuan` dan `namaProduk` merupakan snapshot saat transaksi dilakukan.

Aturan:
- `subtotal = jumlah * hargaSatuan`.
- `total` adalah penjumlahan seluruh subtotal.
- Stok produk dikurangi hanya setelah transaksi dinyatakan berhasil.
- Jumlah pembelian tidak boleh melebihi stok yang tersedia.
- Detail transaksi menyimpan snapshot agar riwayat tetap benar walaupun nama atau harga produk berubah kemudian.

### D. Antrean Pelanggan — Satrio

Antrean pelanggan menggunakan **Queue** dengan prinsip FIFO (First In, First Out).

```cpp
struct Pelanggan {
    string idPelanggan;
    string namaPelanggan;
    Pelanggan* next;
};

struct QueuePelanggan {
    Pelanggan* front;
    Pelanggan* rear;
};
```

Keterangan:
- `front`: pelanggan yang akan dilayani lebih dahulu.
- `rear`: pelanggan yang terakhir masuk antrean.
- `next`: pelanggan berikutnya dalam antrean.

Aturan:
- Pelanggan baru masuk melalui operasi enqueue.
- Pelanggan yang dilayani keluar melalui operasi dequeue.
- Jika antrean kosong, `front` dan `rear` bernilai `nullptr`.

### E. Stack Undo — Satrio dengan integrasi anggota terkait

Stack menggunakan prinsip LIFO (Last In, First Out). Setiap modul yang melakukan operasi yang dapat dibatalkan mengirim catatan aksi ke Stack.

Rancangan awal catatan undo:

```cpp
struct AksiUndo {
    string jenisData;
    string jenisAksi;
    string idTarget;

    // Snapshot data produk, jika aksi berkaitan dengan produk
    string idProduk;
    string namaProduk;
    double hargaProduk;
    int stokProduk;

    // Snapshot data kategori, jika aksi berkaitan dengan kategori
    string idKategori;
    string namaKategori;

    AksiUndo* next;
};

struct StackUndo {
    AksiUndo* top;
};
```

Aturan:
- `jenisData` diisi `"PRODUK"` atau `"KATEGORI"`.
- `jenisAksi` diisi sesuai aksi, misalnya `"TAMBAH"`, `"HAPUS"`, atau `"UBAH"`.
- Snapshot menyimpan data sebelum/sesudah aksi sesuai kebutuhan pembatalan.
- Setiap operasi harus menentukan dengan jelas data apa yang perlu disimpan agar bisa dibatalkan.
- Untuk tahap awal, fitur Undo diprioritaskan untuk tambah, hapus, dan ubah produk/kategori. Undo transaksi perlu dibahas terpisah karena harus mengembalikan stok dan riwayat secara konsisten.
- Satrio menangani struktur Stack dan operasi dasarnya; anggota pemilik modul bertanggung jawab mengirim serta menjalankan pembatalan aksi modulnya.

## 3. Hubungan Antar-Modul

1. **Produk–Kategori:** SLL Produk menyimpan data produk utama. Multi Linked List Kategori menyimpan pointer relasi ke produk.
2. **Produk–Transaksi:** Transaksi membaca harga dan stok produk. Detail transaksi menyimpan snapshot nama dan harga saat pembelian.
3. **Pelanggan–Transaksi:** Pelanggan terdepan pada Queue dapat diproses untuk transaksi berikutnya. Cara menghubungkan pelanggan dengan transaksi perlu memakai ID atau nama yang disepakati.
4. **Undo–Modul:** Modul Produk dan Kategori mengirim catatan aksi ke Stack. Pembatalan dilakukan oleh modul pemilik data agar aturan relasi dan stok tetap terjaga.
5. **Sorting dan Laporan:** Haris membaca data dari struktur utama tanpa membuat salinan yang mengubah data asli. Sorting hanya mengubah urutan tampilan, kecuali tim menyepakati pengurutan node.

## 4. Standar Antarmuka Fungsi

Nama berikut merupakan **usulan nama fungsi**. Anggota boleh mengusulkan perubahan sebelum semua mulai coding. Parameter final disesuaikan dengan ADT masing-masing.

| Modul | Fungsi yang disiapkan |
|---|---|
| Produk | `createListProduk()`, `tambahProduk()`, `cariProduk()`, `ubahProduk()`, `hapusProduk()`, `tampilProduk()` |
| Kategori | `createListKategori()`, `tambahKategori()`, `cariKategori()`, `hubungkanProduk()`, `tampilProdukKategori()`, `hapusKategori()` |
| Transaksi | `createListTransaksi()`, `buatTransaksi()`, `tampilRiwayat()`, `hitungTotal()` |
| Pelanggan | `createQueuePelanggan()`, `enqueuePelanggan()`, `dequeuePelanggan()`, `tampilAntrean()` |
| Undo | `createStackUndo()`, `pushUndo()`, `popUndo()`, `tampilUndoTerakhir()` |
| Laporan | `urutProdukHarga()`, `urutProdukStok()`, `tampilLaporanStok()`, `tampilLaporanTransaksi()` |

Standar fungsi:
- Fungsi inisialisasi mengatur pointer awal menjadi `nullptr`.
- Fungsi pencarian mengembalikan pointer node jika ditemukan, atau `nullptr` jika tidak ditemukan.
- Fungsi yang mengubah data harus memvalidasi input.
- Fungsi tampil harus menangani struktur kosong.
- Fungsi menu modul dipanggil dari `main.cpp`; detail operasi tetap berada di modul masing-masing.

## 5. Pembagian Tanggung Jawab Integrasi

| Anggota | Tanggung jawab integrasi |
|---|---|
| Elang | Menjaga standar bersama, `main.cpp`, menu utama, dan integrasi semua modul |
| Fino | Menjaga SLL Produk dan menyediakan akses data produk untuk modul lain |
| Naima | Menjaga relasi kategori-produk dan konsistensi pointer relasi |
| Fatimah | Menjaga DLL transaksi, detail transaksi, perhitungan total, dan perubahan stok |
| Satrio | Menjaga Queue pelanggan dan Stack Undo serta koordinasi pembatalan aksi |
| Haris | Membuat sorting, laporan, pengujian, dan memeriksa integrasi |

## 6. Kesepakatan yang Harus Dikonfirmasi Sebelum Coding

- [ ] Apakah satu produk hanya boleh memiliki satu kategori?
- [ ] Apakah Undo tahap awal hanya untuk Produk dan Kategori?
- [ ] Apakah transaksi menghubungkan pelanggan menggunakan ID pelanggan atau nama?
- [ ] Apakah riwayat transaksi boleh dihapus, atau hanya dapat ditampilkan?
- [ ] Apakah sorting hanya mengubah tampilan atau benar-benar mengubah urutan node?
- [ ] Setujui nama struct, field, dan fungsi pada dokumen ini.

**Setelah semua anggota menyetujui bagian ini, setiap anggota dapat mulai membuat file header dan implementasi berdasarkan kontrak yang sama.**
