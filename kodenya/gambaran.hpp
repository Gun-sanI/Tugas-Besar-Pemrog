//sipus header

//di saat sipus_h belum terdefinisi, baca isi header ini
#ifndef Sipus_H
//definisikan sipus_h ini agar header tak dibaca berulang
#define Sipus_H
//penggunaan untuk string tipe data
#include <string>
//digunkan untuk mempermudah penulisan kode
using namespace std;

// banyak katrgoti buku yang ada nantinya
const int Jumlah_Kategori = 5;
// total bulan per tahun
const int Jumlah_Bulan = 12;
// banyaknya buku yg bisa di pinjam
const int Maks_Pinjaman = 3;
// penentuan denda terlambat
const int Denda_Tharina = 1000;
// lama maksimal peminjaman buku
const int Lama_Peminjaman = 7;

// struktur data untuk menyimpan tanggal
struct Tanggal{
    // ada variabel hari, bulan, dan tahun
    int hari, bulan, tahun;
};

// struktur data untuk menyimpan data anggota
struct Anggota{
    // variabel nomor anggota
    string id;
    // variabel nama anggota
    string nama;
    // program studi dari setiap anggota
    string prodi;
    // buku yang sedang ia pinjam
    int SedangMeminjam;
};

// struktur data untuk menyimpan data buku
struct Buku{
    // variabel kode dari buku iru sendiri
    string kode;
    // judul bukunya
    string judul;
    // penulis dari buku terkait
    string penulis;
    // nomor kategori dari buku yang dibatasi pada 5
    int kategori;
    // tahun terbit dari buku terkait
    int tahun;
    // stok buku yang masih tersedia
    int stok;
    // berapa kalikah si buku ini dipinjam
    int TotalDiPinjam;
};

// struktur data untuk menyimpan data transaksi dari peminjaman buku
struct Transaksi{
    // nomor dari transaksi
    int nomor;
    // nomor anggota yang meminjam buku
    string id_anggota;
    // buku yg dipinjam nya
    string KodeBuku;
    // tanggal dipinjam nya buku terkait
    Tanggal TglPinjam;
    // tanggal dikembalikan nya buku terkait
    Tanggal TglKembali;
    // mengecek kebenaran pengembalian buku terkait
    bool selesai;
    // denda yang dikenakan saat terlambat mengembalikan buku terkait
    int denda;
};

// pembungkus array untuk menemukan buku
struct DaftarBuku{
    // alamat array pada memori heap untuk menyimpan data buku
    Buku* data;
    // kapasitas array nya untuk banyaknya buku yang ada 
    int n, kapasitas;
};

// pembungkus array untuk menemukan anggota
struct DaftarAnggota{
    // alamat array dari memori heap untuk menyimpan data anggota
    Anggota* data;
    // kapasitas dari arraynya dan jumlah anggota yang ada
    int n, kapasitas;
};

// pembungkus array untuk menemukan daftar transaksi
struct DaftarTransaksi{
    // alamat array ny di memori heap untuk menyimpan data transaksi
    Transaksi* data;
    // sama sepeerti sebelumbya, jumal transaksi yang ada dan kapasitas array nya
    int n, kapasitas;
};

// rancangan untuk modul dari bukunya
// pertama-tama, siapkan array bukunya
void inisialisasi(DaftarBuku& d, int KapasitasAwal);
// kemudian kembalikan dulu memori array buku tdi agar tidak memicu memory leak
void bebaskan(DaftarBuku& d);
// baru tambahkan buku baru
bool TambahkanBuku(DaftarBuku& d, const Buku& b);
// menambahkan judul buku, penulis nua, hingg stok buku terkait
bool UbahBuku(DaftarBuku& d, const string& kode, const string& JudulBaru, const string& PenulisBaru, int StokBaru);
// jika ingin menghapus buku, buku akan dihapus berdasarkan kode bukunya
bool HapusBuku(DaftarBuku& d, const string& kode);
// jika buku tidak sedang dipinjam, hapus buku dari daftar buku di heap
bool HapusBukuAman(DaftarBuku& d, const DaftarTransaksi& t, const string& kode);
// penggunaan untu mencari buku dan mengembalikan nullptr jika tidak ditemukan
Buku* MencariKode(DaftarBuku& d, const string& kode);
// nantinya akan menampilkan buku yang judulnya cocok
void MencariJudul(const DaftarBuku& d, const string& kata);
// ini untuk mengurutkan buku berdasarkan kode nya nanti
void UrutkanKode(DaftarBuku& d);
// selanjutnya untuk mengurutkan varibel buku. misal nya: kode, setelah itu judul, dst
void UrutkanBuku(DaftarBuku& d, int mode);
// binary search untuk mencari buku berdasarkan kode bukunya pada data yang sudah diurutkan
int BinarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);
// kemudian, untuk menampilkan buku yang ada di daftar buku
void TampilkanHeaderBuku();
// cetak dulu datu baris dari data bukunya
void TampilkanBaris(const Buku& b);
// setelah itu, cetak keseluruhan buku dalam bentuk tabel
void TampilkanBuku(const DaftarBuku& d);
// dan, ubah semua huruf menjadi huruf kecil untuk mempermudah pencarian buku
string HurufKecil(const string& s);
// ini nanti akan bernilai benar saat judul memuat kata
bool Mengandung(const string& judul, const string& kata);
// dan ini, utamanya untuk mengecek format awalannya
bool FormatValid(const string& teks, const string& awalan);

//kemudian ini  untuk, modul anggota
// siapkan dulu array anggota nya
void inisialisasi(DaftarAnggota& d, int KapasitasAwal);
// kemudian ini untuk membebaskan memori array anggota agar tidak memicu memory leak
void bebaskan(DaftarAnggota& d);
// ini untuk menambahkan anggota baru
bool TambahkanAnggota(DaftarAnggota& d, const Anggota& a);
// lalu ini untuk mengubah data anggota yang sudah ada
bool UbahAnggota(DaftarAnggota& d, const string& id, const string& NamaBaru, const string& ProdiBaru);
// ini untuk mencari anggota, dan nantinya akan mengembalikan nullptr jika tidak ditemukan
Anggota* MencariId(DaftarAnggota& d, const string& id);
// kemudian untuk mencetak seluruh anggota dalam bentuk tabel digunakan ini
void TampilkanHeaderAnggota(const DaftarAnggota& d);

//untuk modul transaksi nya akan berbentuk seperti ini
// siapakan dulu array transaksi nya
void inisialisasi(DaftarTransaksi& d, int KapasitasAwal);
// kemudian ini untuk membebaskan memori array transaksi agar tidak memicu memory leak
void bebaskan(DaftarTransaksi& d);
// ini untuk proses peminjaman bukunya
bool PinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a, const string& idAg, const string& KodeBK, const Tanggal& tgl);
// dan bagian ini untuk memproses pengembalian buku yang dipinjam
bool KembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a, int nomor, const Tanggal& tgl);
// jika pengembalian terlamabat maka denda akan dihitung
void HitungDenda(const Transaksi& tr, const Tanggal& tgl, int& HariTelat, int& Denda);
// lalu untuk pengecekan bukunya akan dilakukan seperti ini
bool SedangPinjam(const DaftarTransaksi& t, const string& kode);
// dan memeriksa taanggal nya valid pada transaksi
bool TanggalValid(const Tanggal& t);
// ini akan digunakan jika, nanti selisih pengembalian nya itu dua hari
int SelisihHari(const Tanggal& awal, const Tanggal& akhir);
// lalu ini digunakan untuk menghitung tanggal setelah hari pengembalian 
Tanggal TabmbahHari(const Tanggal& tgl, int jumalh);
// kemudian untuk mencetak tanggal nya agar berbentuk day/month/year
void CetakTanggal(const Tanggal& t);
// dan ini digunakan untuk menjumlahkan jumlah semua denda
int TotalDenda(const Transaksi arr[], int n);
// lalu kemudian, untuk mencetak riwayat anggota yang melakukan transaksi
int Riwayat(const Transaksi arr[], int n, const string& idAg);

//dan ini untuk modul laporan nya
// kita buat rekapan nya terlebih dahulu dengan
void IsiRekapan(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][Jumlah_Bulan]);
// kemudian ini untuk menghitung nomor kategori buku dengan pinjaman terbanyak
int KategoriTerpopuler(const int rekap[][Jumlah_Bulan]);
// lalu untuk mencetak rekap total nya yaitu dengan
void TampilkanRekap(const int rekap[][Jumlah_Bulan], const string NamaKategori[]);

// kemudian untuk ini untuk menandakan akhiran dari header nya itu sendiri
#endif