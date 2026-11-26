# Tutorial GitHub untuk Anggota Kelompok

Repository proyek: https://github.com/Elang-25/Minimarket

Panduan ini menjelaskan cara mengambil proyek ke komputer, mengerjakan modul masing-masing, lalu mengirim hasilnya ke GitHub. Ikuti urutannya agar pekerjaan anggota tidak saling menimpa.

## A. Sebelum Memulai

Siapkan:
1. Akun GitHub.
2. Git yang sudah terpasang di komputer.
3. Visual Studio Code (disarankan) atau editor C++ lain.
4. Compiler C++ seperti g++.

Periksa apakah Git sudah terpasang dengan membuka Terminal atau CMD, lalu jalankan:

```bash
git --version
```

Jika muncul nomor versi Git, berarti Git sudah tersedia. Jika perintah tidak dikenali, pasang Git terlebih dahulu lalu buka ulang terminal.

**Penting:** Elang harus menambahkan akun GitHub setiap anggota sebagai collaborator repository. Pastikan undangan sudah diterima. Tanpa izin akses, anggota tidak bisa mengirim branch langsung ke repository kelompok.

## B. Clone Repository (Cukup Sekali di Setiap Komputer)

Clone berarti membuat salinan repository GitHub ke komputer sendiri.

1. Buka CMD, PowerShell, atau terminal VS Code.
2. Pindah ke folder tempat proyek ingin disimpan. Contoh:

```bash
cd Documents
```

3. Jalankan perintah:

```bash
git clone https://github.com/Elang-25/Minimarket.git
```

4. Masuk ke folder proyek:

```bash
cd Minimarket
```

5. Buka folder tersebut di VS Code:

```bash
code .
```

Jika perintah `code .` tidak tersedia, buka VS Code secara manual, pilih **File > Open Folder**, lalu pilih folder `Minimarket`.

Clone hanya perlu dilakukan satu kali pada komputer yang sama. Jangan clone ulang setiap kali ingin melanjutkan pekerjaan.

## C. Atur Identitas Git (Jika Baru Pertama Kali Menggunakan Git)

Ganti nama dan email dengan identitas GitHub masing-masing:

```bash
git config --global user.name "Nama Anggota"
git config --global user.email "email-github@example.com"
```

Gunakan email yang terhubung dengan akun GitHub agar commit dapat dikenali sebagai kontribusi akun tersebut.

## D. Ambil Versi Terbaru dan Buat Branch Sendiri

Sebelum mulai mengubah file, pastikan berada di folder `Minimarket`. Jalankan:

```bash
git switch main
git pull origin main
```

Kemudian buat branch sesuai tugas masing-masing. Setiap anggota menggunakan branch yang berbeda.

| Anggota | Nama branch |
|---|---|
| Elang | `setup-integrasi` |
| Fino | `fitur-produk` |
| Naima | `fitur-kategori` |
| Fatimah | `fitur-transaksi` |
| Satrio | `fitur-pelanggan-undo` |
| Haris | `fitur-sorting-laporan` |

Contoh untuk Fino:

```bash
git switch -c fitur-produk
```

Anggota lain mengganti nama branch sesuai tabel. Perintah `-c` membuat branch baru sekaligus berpindah ke branch tersebut.

Periksa branch aktif:

```bash
git branch
```

Tanda bintang (*) menunjukkan branch yang sedang digunakan.

## E. Kerjakan Modul Masing-Masing

Buka folder modul sesuai pembagian tugas:

| Anggota | Folder/file yang dikerjakan |
|---|---|
| Elang | `main.cpp`, dokumentasi, integrasi |
| Fino | `Produk/Produk.h`, `Produk/Produk.cpp` |
| Naima | `Kategori/Kategori.h`, `Kategori/Kategori.cpp` |
| Fatimah | `Transaksi/Transaksi.h`, `Transaksi/Transaksi.cpp` |
| Satrio | `Pelanggan/Pelanggan.h`, `Pelanggan/Pelanggan.cpp` |
| Haris | `Laporan/Laporan.h`, `Laporan/Laporan.cpp` |

Sebelum coding:
- Baca `docs/Standar-ADT-dan-Struct.md`.
- Pertahankan nama struct, field, dan fungsi yang sudah disepakati.
- Jika perlu mengubah kontrak ADT, diskusikan dahulu dengan anggota yang terdampak.
- Jangan mengerjakan file modul anggota lain tanpa koordinasi.

## F. Simpan dan Kirim Perubahan ke GitHub

Setelah membuat perubahan, buka terminal di folder proyek dan periksa:

```bash
git status
```

Tambahkan perubahan:

```bash
git add .
```

Buat commit dengan pesan yang menjelaskan pekerjaan. Contoh Fino:

```bash
git commit -m "Implementasi manajemen produk"
```

Kirim branch ke GitHub:

```bash
git push -u origin fitur-produk
```

Ganti `fitur-produk` dengan branch milik masing-masing anggota.

Jika diminta autentikasi, ikuti proses login GitHub yang muncul. Jangan membagikan password atau kode autentikasi kepada anggota lain.

Jika muncul pesan bahwa tidak ada perubahan untuk di-commit, periksa `git status`. Bisa jadi file belum disimpan atau memang belum ada perubahan baru.

## G. Buat Pull Request (PR)

Setelah branch berhasil di-push:

1. Buka https://github.com/Elang-25/Minimarket.
2. Pilih menu **Pull requests**.
3. Klik **New pull request**.
4. Atur **base** ke `main`.
5. Atur **compare** ke branch milik sendiri, misalnya `fitur-produk`.
6. Periksa daftar file yang berubah.
7. Beri judul dan deskripsi singkat tentang fitur yang dibuat.
8. Klik **Create pull request**.
9. Beri tahu Elang agar perubahan dapat diperiksa dan diintegrasikan.

Pull Request adalah usulan untuk menggabungkan perubahan branch ke `main`. Jangan menganggap pekerjaan sudah masuk ke `main` sebelum PR benar-benar di-merge.

## H. Jika Ingin Melanjutkan Pekerjaan di Hari Berikutnya

Clone tidak perlu diulang. Buka folder proyek yang sudah ada.

Sebelum mulai bekerja, pastikan perubahan lokal sebelumnya sudah disimpan dalam commit. Kemudian perbarui branch utama:

```bash
git switch main
git pull origin main
```

Kembali ke branch sendiri:

```bash
git switch fitur-produk
```

Jika ingin mengambil perubahan terbaru dari `main` ke branch sendiri:

```bash
git merge main
```

Ganti nama branch sesuai milik sendiri. Jika Git menampilkan konflik, jangan asal menghapus perubahan. Minta bantuan Elang atau anggota yang memiliki file terkait untuk menyelesaikannya.

## I. Kompilasi dan Uji Program

Dari folder utama repository, jalankan:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Produk/Produk.cpp Kategori/Kategori.cpp Transaksi/Transaksi.cpp Pelanggan/Pelanggan.cpp Laporan/Laporan.cpp -o minimarket
```

Jalankan hasil kompilasi:
- Windows: `minimarket.exe`
- Linux/macOS: `./minimarket`

Jika menambahkan file implementasi `.cpp` baru, file tersebut juga harus dimasukkan ke perintah kompilasi.

Saat ini file modul merupakan kerangka awal. Setiap anggota perlu melengkapi implementasi sesuai tugasnya dan menguji modul sebelum mengirim Pull Request.

## J. Kebiasaan yang Wajib Dijaga

- Satu anggota mengerjakan branch miliknya sendiri.
- Jangan mengerjakan langsung di branch `main`.
- Jangan melakukan clone ulang untuk pekerjaan harian.
- Jangan mengirim file hasil kompilasi seperti `.exe` ke repository.
- Lakukan commit secara bertahap dengan pesan yang jelas.
- Sebelum mulai coding, ambil perubahan terbaru dari `main`.
- Jangan mengubah struct atau nama fungsi bersama tanpa diskusi.
- Pastikan program dapat dikompilasi sebelum membuat Pull Request.
- Jika mengalami masalah Git atau konflik, berhenti sejenak dan koordinasikan dengan Elang.

## Referensi

- [GitHub Docs — About Git](https://docs.github.com/en/get-started/using-git/about-git)
- [GitHub Docs — Pull Request Quickstart](https://docs.github.com/en/pull-requests/get-started/pull-request-quickstart)
- [Standar ADT dan Struct proyek](Standar-ADT-dan-Struct.md)
