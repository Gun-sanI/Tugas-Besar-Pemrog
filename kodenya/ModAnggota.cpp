#include "gambaran.hpp"
#include <iostream>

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
Anggota* MencariId(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }
    return nullptr;
}
// menambahkan anggota
bool TambahkanAnggota(DaftarAnggota& d, const Anggota& a) {
    // penambahan = untuk validasi
    if (!FormatValid(a.id, "AG-")){
        return false;
    }
    if (a.nama.empty()){
        return false;
    }
    if (MencariId(d, a.id) != nullptr) {
        return false;
    }
    if (d.n == d.kapasitas) {
        Perbesar(d);
    }
    d.data[d.n] = a;
    // penambahan = karena anggota baru jadi peminjaman 0
    d.data[d.n].SedangMeminjam = 0;
    d.n++;
    return true;
}
// mengubah data anggota
bool UbahAnggota(DaftarAnggota& d, const string& id,
                 const string& NamaBaru, const string& ProdiBaru) {
    Anggota* anggota = MencariId(d, id);

    if (anggota == nullptr) {
        return false;
    }
    anggota->nama = NamaBaru;
    anggota->prodi = ProdiBaru;

    return true;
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