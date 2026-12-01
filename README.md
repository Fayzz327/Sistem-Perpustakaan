# Sistem Perpustakaan (Mini Project 2)

Program C++ sederhana berbasis CLI untuk melacak peminjaman dan pengembalian buku di perpustakaan sekolah.

## Fitur

- **Lihat tabel buku (`T`)** — Menampilkan daftar buku beserta ID, judul, pengarang, penerbit, dan status ketersediaan.
- **Lihat pinjaman saya (`S`)** — Menampilkan daftar ID buku yang sedang dipinjam siswa.
- **Pinjam buku (`P`)** — Meminjam buku berdasarkan ID (maksimal 2 buku per siswa, hanya jika buku tersedia).
- **Kembalikan buku (`K`)** — Mengembalikan buku yang sedang dipinjam dan memperbarui status ketersediaan.
- **Keluar (`L`)** — Menutup program.

## Cara Menjalankan

Compile dengan `g++`:

```bash
g++ miniproject2.cpp -o miniproject2
```

Jalankan:

```bash
./miniproject2
```

Di Windows:

```cmd
miniproject2.exe
```
