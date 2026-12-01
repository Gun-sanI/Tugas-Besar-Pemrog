#include "gambaran.hpp"
#include <iostream>
#include <string>
using namespace std;

// membuat array anggota
void inisialisasi(DaftarAnggota& d, int KapasitasAwal) {
    if (KapasitasAwal < 1) KapasitasAwal = 1;
    d.data = new Anggota[KapasitasAwal];
    d.n = 0;
    d.kapasitas = KapasitasAwal;
}
// membebaskan memori
void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}
// memperbesar array jika penuh
static void Perbesar(DaftarAnggota& d) {
    int KapasitasBaru = d.kapasitas * 2;
    Anggota* dataBaru = new Anggota[KapasitasBaru];
    for (int i = 0; i < d.n; i++) {
        dataBaru[i] = d.data[i];
    }
    delete[] d.data;
    d.data = dataBaru;
    d.kapasitas = KapasitasBaru;
}
// mencari anggota berdasarkan ID
int MencariId(const DaftarAnggota& d, string id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) {
            return i;
        }
    }
    return -1;
}
// menambahkan anggota
void TambahkanAnggota(DaftarAnggota& d) {
    Anggota anggotaBaru;
    cout << "\n=== TAMBAH ANGGOTA ===\n";
    cout << "ID Anggota : ";
    cin >> anggotaBaru.id;
    // mengecek ID yang sudah digunakan
    if (MencariId(d, anggotaBaru.id) != -1) {
        cout << "ID anggota sudah terdaftar!\n";
        return;
    }
    cin.ignore();
    cout << "Nama       : ";
    getline(cin, anggotaBaru.nama);
    cout << "Prodi      : ";
    getline(cin, anggotaBaru.prodi);
    anggotaBaru.SedangMeminjam = 0;
    // memperbesar array jika penuh
    if (d.n == d.kapasitas) {
        Perbesar(d);
    }
    d.data[d.n] = anggotaBaru;
    d.n++;

    cout << "Anggota berhasil ditambahkan!\n";
}
// mengubah data anggota
void UbahAnggota(DaftarAnggota& d) {
    string id;
    cout << "\n=== UBAH ANGGOTA ===\n";
    cout << "Masukkan ID anggota : ";
    cin >> id;
    int posisi = MencariId(d, id);

    if (posisi == -1) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }
    cin.ignore();
    cout << "Nama baru  : ";
    getline(cin, d.data[posisi].nama);
    cout << "Prodi baru : ";
    getline(cin, d.data[posisi].prodi);

    cout << "Data anggota berhasil diubah!\n";
}
// menampilkan data anggota
void TampilkanHeaderAnggota(const DaftarAnggota& d) {
    cout << "\n========== DATA ANGGOTA ==========\n";
    if (d.n == 0) {
        cout << "Belum ada data anggota.\n";
        return;
    }
    cout << "ID\t\tNama\t\tProdi\t\tPinjaman\n";
    cout << "-----------------------------------------------\n";

    for (int i = 0; i < d.n; i++) {
        cout << d.data[i].id << "\t"
             << d.data[i].nama << "\t"
             << d.data[i].prodi << "\t"
             << d.data[i].SedangMeminjam << endl;
    }
}