// uji.cpp - pengujian otomatis untuk program SiPus
#include <iostream>
#include <string>
#include "gambaran.hpp"

using namespace std;

// Penyesuaian nama fungsi karena terdapat perbedaan penulisan
// antara header dan berkas implementasi yang ada di ZIP.
void TampilakanHeaderBuku();
void IsiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][Jumlah_Bulan]);

void TampilkanHeaderBuku() {
    TampilakanHeaderBuku();
}

void IsiRekapan(const DaftarTransaksi& t, const DaftarBuku& b,
                int rekap[][Jumlah_Bulan]) {
    IsiRekap(t, b, rekap);
}

// Menghitung jumlah pengujian yang berhasil dan gagal
int lulus = 0;
int gagal = 0;

// Menampilkan hasil dari setiap pengujian
void cek(bool kondisi, const string& nama) {
    if (kondisi) {
        cout << "[LULUS] " << nama << endl;
        lulus++;
    } else {
        cout << "[GAGAL] " << nama << endl;
        gagal++;
    }
}

int main() {
    // Siapkan tiga daftar dengan kapasitas awal kecil
    // agar proses pembesaran array dapat ikut diuji
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    inisialisasi(buku, 2);
    inisialisasi(anggota, 2);
    inisialisasi(transaksi, 2);

    // Data buku untuk pengujian
    Buku b1 = {"BK-001", "Algoritma Dasar", "Budi", 0, 2023, 2, 0};
    Buku b2 = {"BK-002", "Basis Data", "Sari", 1, 2024, 1, 0};
    Buku b3 = {"BK-003", "Jaringan Komputer", "Wati", 2, 2022, 1, 0};
    Buku b4 = {"BK-004", "Matematika Diskrit", "Doni", 3, 2021, 1, 0};
    Buku b5 = {"BK-005", "Pengantar Komputer", "Rina", 4, 2020, 0, 0};

    // Data anggota untuk pengujian
    Anggota a1 = {"AG-001", "Andi", "Teknologi Informasi", 0};
    Anggota a2 = {"AG-002", "Bela", "Teknologi Informasi", 0};

    cout << "===== PENGUJIAN SiPus =====" << endl;

    // F1 - Pengelolaan data buku
    cek(TambahkanBuku(buku, b1), "F1 - Menambahkan buku pertama");
    cek(TambahkanBuku(buku, b2), "F1 - Menambahkan buku kedua");
    cek(TambahkanBuku(buku, b3), "F1 - Array buku bertambah saat kapasitas penuh");
    cek(buku.n == 3 && buku.kapasitas >= 3, "F1 - Jumlah data dan kapasitas buku sesuai");
    cek(!TambahkanBuku(buku, b1), "F1 - Kode buku yang sama ditolak");
    cek(!TambahkanBuku(buku, {"BK-00X", "Buku Salah", "Penulis", 0, 2024, 1, 0}),
        "F1 - Format kode buku yang salah ditolak");
    cek(UbahBuku(buku, "BK-002", "Basis Data Lanjut", "Sari", 4),
        "F1 - Mengubah data buku");
    Buku* bukuDiubah = MencariKode(buku, "BK-002");
    cek(bukuDiubah != nullptr && bukuDiubah->judul == "Basis Data Lanjut",
        "F1 - Perubahan judul buku tersimpan");

    // F2 - Pengelolaan data anggota
    cek(TambahkanAnggota(anggota, a1), "F2 - Menambahkan anggota pertama");
    cek(TambahkanAnggota(anggota, a2), "F2 - Menambahkan anggota kedua");
    cek(!TambahkanAnggota(anggota, a1), "F2 - ID anggota yang sama ditolak");
    cek(UbahAnggota(anggota, "AG-002", "Bella", "Sistem Informasi"),
        "F2 - Mengubah data anggota");
    cek(MencariId(anggota, "AG-002") != nullptr &&
        MencariId(anggota, "AG-002")->nama == "Bella",
        "F2 - Data anggota hasil perubahan dapat ditemukan");

    // Tambahkan dua buku lagi untuk pengujian transaksi dan pengurutan
    cek(TambahkanBuku(buku, b4), "F1 - Menambahkan buku keempat");
    cek(TambahkanBuku(buku, b5), "F1 - Menambahkan buku kelima");

    // F3 - Peminjaman buku
    Tanggal tglPinjam = {1, 11, 2026};
    cek(PinjamBuku(transaksi, buku, anggota, "AG-001", "BK-001", tglPinjam),
        "F3 - Peminjaman buku dengan data valid");
    cek(PinjamBuku(transaksi, buku, anggota, "AG-001", "BK-002", tglPinjam),
        "F3 - Anggota dapat meminjam buku kedua");
    cek(PinjamBuku(transaksi, buku, anggota, "AG-001", "BK-003", tglPinjam),
        "F3 - Anggota dapat meminjam buku ketiga");
    cek(!PinjamBuku(transaksi, buku, anggota, "AG-001", "BK-004", tglPinjam),
        "F3 - Peminjaman buku keempat ditolak");
    cek(!PinjamBuku(transaksi, buku, anggota, "AG-002", "BK-005", tglPinjam),
        "F3 - Peminjaman buku dengan stok habis ditolak");
    cek(!PinjamBuku(transaksi, buku, anggota, "AG-999", "BK-004", tglPinjam),
        "F3 - Peminjaman oleh anggota yang tidak terdaftar ditolak");
    cek(!PinjamBuku(transaksi, buku, anggota, "AG-002", "BK-999", tglPinjam),
        "F3 - Peminjaman buku yang tidak terdaftar ditolak");
    cek(anggota.data[0].SedangMeminjam == 3,
        "F3 - Jumlah pinjaman anggota tercatat dengan benar");

    // F4 - Pengembalian buku dan perhitungan denda
    Tanggal tglTepatWaktu = {8, 11, 2026};
    cek(KembalikanBuku(transaksi, buku, anggota, 1, tglTepatWaktu),
        "F4 - Pengembalian tepat waktu berhasil");
    cek(transaksi.data[0].denda == 0,
        "F4 - Pengembalian tepat waktu tidak dikenai denda");
    cek(!KembalikanBuku(transaksi, buku, anggota, 1, tglTepatWaktu),
        "F4 - Transaksi yang sudah selesai tidak dapat dikembalikan ulang");

    // Kembalikan transaksi kedua terlambat dua hari
    Tanggal tglTerlambat = {10, 11, 2026};
    cek(KembalikanBuku(transaksi, buku, anggota, 2, tglTerlambat),
        "F4 - Pengembalian terlambat berhasil");
    cek(transaksi.data[1].denda == 2000,
        "F4 - Denda keterlambatan dua hari sebesar Rp2.000");

    int hariTelat = 0;
    int denda = 0;
    HitungDenda(transaksi.data[1], tglTerlambat, hariTelat, denda);
    cek(hariTelat == 2 && denda == 2000,
        "F4 - Fungsi hitung denda menghasilkan nilai yang benar");
    cek(!TanggalValid({31, 2, 2026}),
        "F4 - Tanggal yang tidak valid ditolak");

    // F5 - Pencarian berdasarkan kode dan potongan judul
    UrutkanKode(buku);
    int posisi = BinarySearchKode(buku.data, 0, buku.n - 1, "BK-003");
    cek(posisi >= 0 && buku.data[posisi].kode == "BK-003",
        "F5 - Binary search menemukan kode buku");
    cek(BinarySearchKode(buku.data, 0, buku.n - 1, "BK-999") == -1,
        "F5 - Binary search tidak menemukan kode yang tidak ada");
    cek(Mengandung("Algoritma Dasar", "algoritma"),
        "F5 - Pencarian judul tidak membedakan huruf besar dan kecil");
    cek(!Mengandung("Algoritma Dasar", "jaringan"),
        "F5 - Pencarian judul memberikan hasil tidak cocok");

    // F6 - Pengurutan data buku
    UrutkanKode(buku);
    cek(buku.n >= 2 && buku.data[0].kode <= buku.data[1].kode,
        "F6 - Pengurutan buku berdasarkan kode");
    UrutkanBuku(buku, 2);
    cek(buku.n >= 2 && HurufKecil(buku.data[0].judul) <= HurufKecil(buku.data[1].judul),
        "F6 - Pengurutan buku berdasarkan judul");
    UrutkanBuku(buku, 3);
    cek(buku.n >= 2 && buku.data[0].TotalDiPinjam >= buku.data[1].TotalDiPinjam,
        "F6 - Pengurutan buku berdasarkan jumlah dipinjam");

    // F7 - Rekap peminjaman berdasarkan kategori dan bulan
    int rekap[Jumlah_Kategori][Jumlah_Bulan] = {};
    IsiRekapan(transaksi, buku, rekap);
    cek(rekap[0][10] >= 1 && rekap[1][10] >= 1,
        "F7 - Rekap peminjaman masuk ke kategori dan bulan yang sesuai");
    cek(KategoriTerpopuler(rekap) >= 0 &&
        KategoriTerpopuler(rekap) < Jumlah_Kategori,
        "F7 - Kategori terpopuler menghasilkan indeks kategori yang valid");

    // F8 - Perhitungan total denda dan riwayat anggota
    cek(TotalDenda(transaksi.data, transaksi.n) == 2000,
        "F8 - Total denda seluruh transaksi dihitung dengan benar");
    cek(Riwayat(transaksi.data, transaksi.n, "AG-001") == 3,
        "F8 - Riwayat transaksi anggota dihitung dengan benar");
    cek(Riwayat(transaksi.data, transaksi.n, "AG-999") == 0,
        "F8 - Riwayat anggota yang belum pernah meminjam bernilai nol");

    // Buku yang masih dipinjam tidak boleh dihapus
    cek(PinjamBuku(transaksi, buku, anggota, "AG-002", "BK-004", tglPinjam),
        "Aturan - Peminjaman buku untuk pengujian penghapusan");
    cek(!HapusBukuAman(buku, transaksi, "BK-004"),
        "Aturan - Buku yang masih dipinjam tidak dapat dihapus");
    cek(HapusBukuAman(buku, transaksi, "BK-005"),
        "Aturan - Buku yang tidak sedang dipinjam dapat dihapus");

    // Bebaskan seluruh array agar tidak terjadi kebocoran memori
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);

    cek(buku.data == nullptr && anggota.data == nullptr && transaksi.data == nullptr,
        "Memori - Seluruh array berhasil dibebaskan");

    // Tampilkan ringkasan hasil pengujian
    cout << "\n===== RINGKASAN PENGUJIAN =====" << endl;
    cout << "Jumlah pengujian : " << lulus + gagal << endl;
    cout << "Lulus            : " << lulus << endl;
    cout << "Gagal            : " << gagal << endl;

    // Program berhasil jika tidak ada pengujian yang gagal
    return (gagal == 0) ? 0 : 1;
}
