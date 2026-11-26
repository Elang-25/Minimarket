# Sistem Manajemen Minimarket CLI

Proyek Tugas Besar Praktikum Struktur Data — Telkom University Kampus Jakarta.

## Deskripsi
Aplikasi manajemen minimarket berbasis Command Line Interface (CLI) menggunakan C++. Data disimpan di memori selama program berjalan (tanpa database).

## Anggota dan Tanggung Jawab
| Anggota | Modul |
|---|---|
| Elang | Setup proyek, GitHub, program utama, dan integrasi |
| Fino | Manajemen Produk |
| Naima | Manajemen Kategori |
| Fatimah | Transaksi dan Riwayat |
| Satrio | Antrean Pelanggan dan Undo |
| Haris | Sorting, Laporan, dan Pengujian |

## Struktur Data yang Direncanakan
- Singly Linked List (Produk)
- Multi Linked List (Kategori dan relasi produk)
- Doubly Linked List (Riwayat transaksi)
- Queue (Antrean pelanggan)
- Stack (Undo operasi)

Rincian struct dan aturan hubungan antar-modul terdapat pada `docs/Standar-ADT-dan-Struct.md`. Tutorial clone, branch, commit, push, Pull Request, dan kompilasi tersedia di `docs/Panduan-GitHub-Anggota.md`.

## Struktur Folder
- `Produk/` — ADT dan implementasi produk
- `Kategori/` — ADT dan implementasi kategori
- `Transaksi/` — ADT transaksi dan riwayat
- `Pelanggan/` — ADT antrean pelanggan dan Undo
- `Laporan/` — sorting dan laporan
- `docs/` — standar ADT dan kesepakatan integrasi
- `main.cpp` — menu utama dan pemanggilan menu modul

## Kompilasi
Pastikan compiler C++ (misalnya g++) sudah terpasang. Jalankan perintah berikut dari folder utama repository:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Produk/Produk.cpp Kategori/Kategori.cpp Transaksi/Transaksi.cpp Pelanggan/Pelanggan.cpp Laporan/Laporan.cpp -o minimarket
```

Jalankan program:

- Windows: `minimarket.exe`
- Linux/macOS: `./minimarket`

Jika menambahkan file `.cpp` baru, masukkan file tersebut ke perintah kompilasi.

## Alur Kolaborasi GitHub
1. Ambil perubahan terbaru dari branch `main` sebelum mulai bekerja.
2. Buat branch dengan nama yang menjelaskan modul atau tugas, misalnya `fitur-produk`.
3. Kerjakan hanya modul yang menjadi tanggung jawab masing-masing.
4. Commit perubahan dengan pesan yang jelas.
5. Push branch ke GitHub, lalu buat Pull Request ke `main`.
6. Pastikan program berhasil dikompilasi sebelum perubahan digabungkan.

Hindari mengubah nama struct, field, atau fungsi bersama tanpa koordinasi. Jika kontrak ADT perlu diubah, diskusikan dahulu dengan anggota yang terdampak.

## Status Pengerjaan
Repository dan kerangka integrasi awal sudah tersedia. Menu utama sudah terhubung ke menu setiap modul dan dapat dikompilasi. Fungsi CRUD, transaksi, antrean, undo, sorting, dan laporan masih harus diimplementasikan oleh anggota sesuai pembagian tugas.
