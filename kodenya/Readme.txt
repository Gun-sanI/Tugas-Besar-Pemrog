SiPus – SISTEM PEMINJAMAN PERPUSTAKAAN MINI

1. DESKRIPSI PROGRAM
SiPus (Sistem Peminjaman Perpustakaan Mini) merupakan aplikasi berbasis terminal yang dibuat menggunakan bahasa pemrograman C++ untuk membantu petugas dalam mengelola kegiatan perpustakaan. Program ini menyediakan fitur pengelolaan data buku dan anggota, transaksi peminjaman dan pengembalian, pencarian dan pengurutan buku, serta laporan peminjaman dan perhitungan denda.
Dalam pengembangannya, program ini menerapkan konsep Pemrograman dan Struktur Data, seperti struct, array dinamis, pointer, reference, array dua dimensi, string, dan fungsi rekursif.

2. IDENTITAS KELOMPOK

Anggota 1:
Nama : Ni Putu Cinta Bunga Cahyani
NIM  : 260530911013

Anggota 2:
Nama : I Gde Arya Wiguna
NIM  : 260530911021

Repository GitHub:
https://github.com/Gun-sanI/Tugas-Besar-Pemrog.git


3. FITUR PROGRAM

F1 - Pengelolaan Buku
Menambahkan, mengubah, menghapus, dan menampilkan data buku.
F2 - Pengelolaan Anggota
Menambahkan, mengubah, dan menampilkan data anggota.
F3 - Peminjaman Buku
Mencatat peminjaman dengan memeriksa ketersediaan stok, data anggota, dan batas maksimal tiga buku.
F4 - Pengembalian Buku
Mencatat pengembalian serta menghitung keterlambatan dan denda.
F5 - Pencarian Buku
Mencari buku berdasarkan kode dan potongan judul tanpa membedakan huruf besar dan kecil.
F6 - Pengurutan Buku
Mengurutkan buku berdasarkan kode, judul, dan jumlah peminjaman.
F7 - Laporan Bulanan
Menampilkan rekap peminjaman berdasarkan kategori dan bulan.
F8 - Riwayat dan Total Denda
Menampilkan riwayat transaksi anggota dan menghitung total denda.


4. ATURAN PEMINJAMAN

- Kode buku menggunakan format BK-xxx.
- ID anggota menggunakan format AG-xxx.
- Setiap anggota dapat meminjam maksimal tiga buku secara bersamaan.
- Buku hanya dapat dipinjam apabila stok tersedia.
- Lama peminjaman adalah tujuh hari.
- Denda keterlambatan sebesar Rp1.000 per hari.
- Buku yang masih dipinjam tidak dapat dihapus.


5. SUSUNAN FILE PROGRAM

- gambaran.hpp     : Berisi definisi struct, konstanta, dan prototipe fungsi.
- MainKode.cpp     : Mengatur menu utama dan jalannya program.
- ModBuku.cpp      : Mengelola data buku, pencarian, pengurutan, dan penghapusan.
- ModAnggota.cpp   : Mengelola data anggota.
- ModTransaksi.cpp : Mengelola peminjaman, pengembalian, perhitungan denda, dan laporan.
- uji.cpp          : Berisi pengujian otomatis untuk memeriksa fungsi program.


6. PERSYARATAN PROGRAM

- Sistem operasi Windows.
- Visual Studio Code atau terminal.
- Kompilator GCC/MinGW.
- Bahasa pemrograman C++ dengan standar C++17.


7. CARA KOMPILASI DAN MENJALANKAN PROGRAM

Buka folder kodenya melalui Visual Studio Code, kemudian buka terminal dengan memilih Terminal > New Terminal.

A. Kompilasi Program Utama
g++ -std=c++17 -Wall -Wextra MainKode.cpp ModBuku.cpp ModAnggota.cpp ModTransaksi.cpp something.cpp -o sipus.exe

B. Menjalankan Program Utama
.\sipus.exe

C. Kompilasi Program Pengujian
g++ -std=c++17 -Wall -Wextra ModBuku.cpp ModAnggota.cpp ModTransaksi.cpp uji.cpp -o uji.exe

D. Menjalankan Program Pengujian
.\uji.exe


8. HASIL PENGUJIAN

Pengujian dilakukan menggunakan berkas uji.cpp untuk memeriksa fungsi pengelolaan buku, anggota, peminjaman, pengembalian, pencarian, pengurutan, laporan, perhitungan denda, dan pengelolaan memori.
Berdasarkan hasil pengujian melalui terminal, diperoleh hasil sebagai berikut:
Jumlah pengujian : 46
Pengujian lulus  : 46
Pengujian gagal  : 0
Seluruh 46 kasus pengujian berhasil dijalankan tanpa ditemukan kegagalan pada pengujian fungsional tersebut.