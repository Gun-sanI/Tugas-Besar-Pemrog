// library yang kami pakai, mulai dari kegunaan untuk cout
#include <iostream>
// kemudian untuk mengatur lebar kolom tabel yang kami gunakan
#include <iomanip>
// lalu untuk mengatur huruf pada pencarian nanitnya
#include <cctype>
// dan prototype fungsi yang kami buat
#include "gambaran.hpp"

// pertama-tama kami membuat fungsi untuk mengubah teks menjadi huruf kecil
string HurufKecil(const string& s){
    // agar teks yang dimasukkan nanti tidak berubah, kami menyalin nya terlebih dahulu
    string hasil = s;
    // kemdudian mulai dari sini pengecekan dimulai
    for (size_t i = 0; i < hasil.size(); i++){
        // selama perulangan berjalan baris berikut ini nanti merubah setiap huruf nya menjadi kecil
        hasil[i] = static_cast<char>(tolower(static_cast<unsigned char>(hasil[i])));
    }
    // setelah itu fungsi ini akan mengembalikan teks huruf yang sudah di ubah menjadi kecil
    return hasil;
}

// kemudian pada pencarian kami, jika nanti ada kata yang di muat pada suatu judul, harusnya ada judul buku yang muncul dari buku yang memiliki kata kata terkait
bool Mengandung(const string& judul, const string& kata){
    // dan ini akan mengecek potongan teks nya
    return HurufKecil(judul).find(HurufKecil(kata)) != string::npos;
}

// kemudian karena nanti nya kami rencanan nya menggunakan kode seperti "Buku-001" atau mungkin "BK-001". harus ada validasi nya agar setiap buku nanti benar ada dan unik
bool FormatValid(const string& teks, const string& awalan){
    // size nya atau panjang nya ini harus termasuk awalan ditambah dengan tiga angka di belakang
    if (teks.size() != awalan.size() + 3) return false;
    // bagian awal nya, harus sama dengan awalan yang sudah kami tetapkan
    if (teks.compare(0, awalan.size(), awalan) != 0) return false;
    // kemudian periksa 3 karakter terakhir
    for (size_t i = awalan.size(); i < teks.size(); i++){
        // pengecekan ini mengharuskan 3 angka itu berupa angka
        if (!isdigit(static_cast<unsigned char>(teks[i]))) return false;
    }
    // saat semua pengujain lolos, maka fungi bool ini akan mengembalikan nilai true
    return true;
}

// karena menggunakan array, kami harus mengatur memori yang harus kita gunakan nantinya
void inisialisasi(DaftarBuku& d, int KapasitasAwal){
    // kapasitas awalnya setidak nya harus 1
    if (KapasitasAwal < 1) KapasitasAwal = 1;
    // lalu, me-request mempry heap untuk array nya
    d.data = new Buku[KapasitasAwal];
    // set 0 karena buku belum ada dan nanti bisa ditambahkan
    d.n = 0;
    // simpan kapasitas yang baru
    d.kapasitas = KapasitasAwal;
}

// jika ingin menghaspu buku, kami harus membebaskan memori yang di pakai sebelumnya
void bebaskan(DaftarBuku& d){
    // hapus array terlebih dahulu dari heap
    delete[] d.data;
    // karena memori sudah di bebaskan kami arahkan pointer nya ke nullptr
    d.data = nullptr;
    // jumlah isinya set jadi 0
    d.n = 0;
    // kapastitas nya di set 0 juga
    d.kapasitas = 0;
}

// kemudian nanti ketika menambahkan buku, program kami akan membutuhkan lebih banyak array jika array nya penuh, jadi
static void Perbesar(DaftarBuku& d){
    // buat kapasita baru yang ukuran nya nya 2 kali lipat dari yang lama
    int KapasitasBaru = d.kapasitas * 2;
    // buat dengan
    Buku* baru = new Buku[KapasitasBaru];
    // kemudian salin dulu isi array yang lama
    for (int i = 0; i < d.n; i++){
        // kemudian salin buku yang ada
        baru[i] = d.data[i];
    }
    // hapus array yang lama
    delete[] d.data;
    // kemudian arahkan ke array baru nya
    d.data = baru;
    // dan catat kapasitas yang baru
    d.kapasitas = KapasitasBaru;
}

// Kemudian untuk menampilakn setiap header bukunya
void TampilakanHeaderBuku() {
    // untuk kolom kode buku, judul nuku, dan penulis nya mungkin akan seperti ini
    cout << left << setw(9) << "Kode" << setw(26) << "Judul" << setw(16) << "Penulsi" << setw(11) << "Kategori" << setw(7) << "Tahun" << setw(6) << "Stock" << "Dipinjam\n";
    //biar rapi(semoga rapi), kami tambahkan
    cout << string(78, '-') << "\n";
}

// ini menampilkan satu baris atau satu kode saja
void TampilkanBaris(const Buku& b){
    // cetak buku yang dimaskd
    cout << left << setw(9) << b.kode << setw(26) << b.judul << setw(16) << b.penulis << setw(11) << b.kategori << setw(7) << b.tahun << setw(6) << b.stok << b.TotalDiPinjam << "\n";
}

// jika ingin mencetak kesemua buku maka
void TampuilkanBuku(const DaftarBuku& d){
    // cetak dulu judul komlomnya
    TampilkanHeaderBuku();
    // kemudian telursuri seleruh buku
    for(int i = 0; i < d.n; i++){
        // cetak satu perbaris
        TampilkanBaris(d.data[i]);
    }
    // jika isinya kosong maka kembalikan nilai false
    if (d.n == 0) cout << "Belum ada Buku yang terdaftar";
}

// kemudian karena kami ingin datanya rapi, maka dari itu kita tambahkan sorting dengan selection sort
static bool HarusSebelum(const Buku& a, const Buku& b, int mode){
    // urutan nya ke A-Z
    if (mode == 2) return HurufKecil(a.judul) < HurufKecil(b.judul);
    // kemudian di urutkan dari yang paling banyak di pinjam
    if (mode == 3) return a.TotalDiPinjam > b.TotalDiPinjam;
    // kemudian berdasarkan kodenya
    return a.kode < b.kode;
}

// kemudian untuk selection sort nya
void UrutkanBuku(DaftarBuku& d, int mode){
    //untuk semua posisi yang sudah terisi
    for ( int i = 0; i < d.n - 1; i++){
        // kami anggap posisi i sebagai posisis terbaik
        int pilihan = 1;
        // lalu cari posisi yang lebih tepat pada sisa array
        for (int j =0; j < d.n; j++){
            // kemudian simpan posisi tersebut
            if (HarusSebelum(d.data[j], d.data[pilihan], mode)) pilihan = j;
        }
        // jika posisi yang disimpan berbeda maka
        if (pilihan != i){
            // simpan dulu record utuh sementara
            Buku temp = d.data[i];
            // kemudian tukar record tersebut
            d.data[i] = d.data[pilihan];
            // dan selesaikan penukaran yang sudah dilakukan
            d.data[pilihan] = temp;
        }
    }
}

// kemudian untuk pengurutan kode nya
void UrutkanKode(DaftarBuku& d){
    // mode 1 set jadi kode
    UrutkanBuku(d, 1);
}

// Lalu, untuk bagian pencarian dengan data yang sudah tersorting nantinya, kami gunakan binary search
int BinarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode){
    // base case nya untuk si binary search
    if (kiri > kanan) return -1;
    // karena kami pake binary search, kita ambil posisi di tengah
    int tengah = (kiri + kanan) / 2;
    // jika langsung ketemu di nilai tengah maka langsung kembalikan
    if (arr[tengah].kode == kode) return tengah;
    // jika tidak, di saat di nilai yang di cari lebih kecil dari nilai tengah, cari ke sisi kiri
    if (kode < arr[tengah].kode) return BinarySearchKode(arr, kiri, tengah - 1, kode);
    // jika nilai yang dicari lebih besar dari nilai tengah, maka harus di cari ke sisi kanan nya
    return BinarySearchKode(arr, tengah + 1, kanan, kode);
}

// kemudain untuk mencari buku dari kode yang sudah di buat, kami pakai pointer
Buku* MencariKode(DaftarBuku& d, const string& kode){
    // urutkan dulu
    UrutkanKode(d);
    // kemudian cari posisinya
    int PosisiBuku = BinarySearchKode(d.data, 0, d.n - 1, kode);
    // jika tidak ditemukan, kita kasih tanda tidak ditemukan
    if (PosisiBuku == -1) return nullptr;
    // jik ketemu, kembalikan alamt record bukunya
    return &d.data[PosisiBuku];
}

// kemudian untuk mencari buku berdasarkan potonga kata dari judul bukunya
void MencariJudul(const DaftarBuku& d, const string& kata){
    // siapkan dulu variabel untuk mengitung buku yang cocok
    int ketemu = 0;
    // dan nanti saat pencarian harus muncul judul judul yang di cari maka
    TampilakanHeaderBuku();
    // sekarang fungsi akan menulusuri semua bukuny
    for (int i =0; i < d.n; i++){
        // cek judul yang memuat kata
        if (Mengandung(d.data[i].judul, kata)){
            // cetak buku yang cocok nantik
            TampilkanBaris(d.data[i]);
            // increament untuk hitungan buku yang cocok
            ketemu++;
        }
    }
    // jika tidak ada kata yang cocok maka tampilkan tidak ada
    if (ketemu == 0) cout << "(Tidak ada buku yang ditemukan)\n";
}


// lalu kami bikn  fungsi untuk menambahkan buku
bool TambahkanBuku(DaftarBuku& d, const Buku& b){
    // untuk format penamaan bukunya nanti kami pakai format "BK-xxx"
    if (!FormatValid(b.kode, "BK-")) return false;
    // judul nya juga tidak boleh kosong
    if (b.judul.empty()) return false;
    // karena sebelum nya kami gunakan 4 kategori jadi kategori tidak boleh lebih dari 4
    if (b.kategori < 0 || b.kategori >= Jumlah_Kategori) return false;
    // stok nya tidak boleh negatif sehingga
    if (b.stok < 0) return false;
    // lalu untuk setipa kode nya, kami mau unik agar nantinya bisa di identifikasi secara lebih spesifik
    if (MencariKode(d, b.kode) != nullptr) return false;
    // jika kapasitas awal array nya penuh, nanti bisa di perbesar dengan fungsi perbesar array yg sudah kami buat sebelumnya
    if (d.n == d.kapasitas) Perbesar(d);
    // kemudian simpan buku di posisi kosong pertama dulu
    d.data[d.n] = b;
    // hitung jumlah buku
    d.n++;
    // menandai program berhasil
    return true;
}

// kemudian untuk mengubah buku yang sudah ada
bool UbahBuku(DaftarBuku& d,const string& kode, const string& JudulBaru, const string& PenulisBaru, int StokBaru){
    // cari kode bukunya terlebih dahulu
    Buku* p = MencariKode(d,kode);
    // tolak jia data nya tidak ada, maka gagal
    if (p == nullptr || JudulBaru.empty() || StokBaru < 0) return false;
    // jika true, maka judul, penulis, dan stok bisa di ubah
    p->judul = JudulBaru;
    p->penulis = PenulisBaru;
    p->stok = StokBaru;
    // nilai benar dari boolean
    return true;
}

// untuk menghaspus buku yang sudah di buat nanti nya kami gunakan ini dahulu
bool HapusBuku(DaftarBuku& d, const string& kode){
    // cari dulu bukunya
    Buku* p = MencariKode(d, kode);
    // jika buku tidak ditemukan maka, proses dihentikan
    if (p == nullptr) return false;
    // jika ditemukan, jumlah indeks harus di ketahui terlebih dahulu
    int idx = static_cast<int>(p - d.data);
    // kemudian untuk semua data yang ada nanti, geserkan ke arah kiri
    for (int i = idx; i < d.n - 1; i++){
        // sehingga data yang dihapus tertimpa
        d.data[i] = d.data[i + 1];
    }
    // kurangin jumlah buku
    d.n--;
    return true;
}

// untuk buku yang sedang di pinjam, kami buat agar tidak boleh di hapus dulu
bool HapusBukuAman(DaftarBuku& d, const DaftarTransaksi& t, const string& kode){
    // jika di pinjam nanti, buku tidak boleh di hapus
    if (SedangPinjam(t, kode)) return false;
    // jika tidak di pinjam, proses bisa di lanjutkan
    return HapusBuku(d, kode);
}