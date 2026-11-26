# Panduan GitHub untuk Anggota Kelompok

Repository: https://github.com/Elang-25/Minimarket

## 1. Persiapan
Pastikan Git sudah terpasang dan repository sudah di-clone ke komputer masing-masing.

```bash
git clone https://github.com/Elang-25/Minimarket.git
cd Minimarket
git switch main
git pull origin main
```

## 2. Buat Branch Sendiri
Gunakan nama branch sesuai tugas:

| Anggota | Contoh branch |
|---|---|
| Elang | `setup-integrasi` |
| Fino | `fitur-produk` |
| Naima | `fitur-kategori` |
| Fatimah | `fitur-transaksi` |
| Satrio | `fitur-pelanggan-undo` |
| Haris | `fitur-sorting-laporan` |

Contoh membuat branch:

```bash
git switch -c fitur-produk
```

## 3. Simpan Perubahan
Setelah mengubah file, periksa perubahan dan lakukan commit:

```bash
git status
git add .
git commit -m "Implementasi fitur produk"
git push -u origin fitur-produk
```

Sesuaikan nama branch dan pesan commit dengan pekerjaan masing-masing.

## 4. Gabungkan ke Main
1. Buka repository di GitHub.
2. Pilih tombol untuk membuat Pull Request dari branch yang sudah di-push.
3. Pilih tujuan branch `main`.
4. Jelaskan perubahan yang dibuat.
5. Minta anggota lain memeriksa perubahan sebelum di-merge.

Jangan langsung mengerjakan fitur di branch `main` jika beberapa orang sedang mengembangkan modul secara bersamaan.

## 5. Sebelum Mengirim Pull Request
- Pastikan file hanya berada di folder modul yang sesuai.
- Jangan menghapus atau mengganti struct dan field bersama tanpa diskusi.
- Pastikan file header dan implementasi (.h dan .cpp) saling cocok.
- Pastikan program dapat dikompilasi.
- Tulis commit message yang menjelaskan pekerjaan, bukan hanya "update".

## 6. Catatan Integrasi
Jika membutuhkan data dari modul lain, diskusikan terlebih dahulu cara mengaksesnya. Contohnya, modul Kategori menggunakan pointer ke node Produk, sedangkan modul Transaksi perlu membaca harga dan stok produk. Acuan awalnya ada di `docs/Standar-ADT-dan-Struct.md`.
