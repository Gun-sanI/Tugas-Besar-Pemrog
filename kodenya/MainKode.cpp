// main dari program nya 
#include <iostream>
// sstream kami pakai agar tanggal bisa terbaca sebagai int, karena kami menggunakan format d/m/y
#include <sstream>
#include "gambaran.hpp"

// pertama-tama kami bikin nama kategori dari bukunya dulu
const string Nama_Kategori[Jumlah_Kategori] = {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

// agar nanti sebuah masukan bisa valid kami gunkan fungsi ini
static int CekInt(const string& pesan){
    while(true){
        // tampilkan dulu pertanyaan
        cout << pesan;
        // kemudian kami berikan penampung baris masukan
        string baris;
        // jika masukan nanti habis, hentikan fungsi ini
        if (!getline(cin, baris)) return 0;
        // kemudian saat masukan ada, pastikan dulu itu tidak kosong dan tidak terlalu panjang
        bool valid = !baris.empty() && baris.size() <= 9;
        // di saat nanti terbilang hampir valid, periksa dulu karakternya
        for (size_t i = 0; i < baris.size(); i++){
            // pastikan isinya angka
            if (baris[i] < '0' || baris[i] > '9') valid = false;
        }
        // saat valid, walaupun masukan berupa string, kami ubah dulu menjadi int
        if(valid) return stoi(baris);
        // selain itu, jika salah maka
        cout << ">> Masukan harus berupa angka bulat agar layanan bisa di akses.\n";
    }
}

// kemudian untuk memvalidasi teks yang tidak boleh kosong, kami gunakan ini
static string CekTeks(const string& pesan){
    // sama seprti sebelumnya, bikin dulu penampung masukan nya
    string byonce;
    // kemudian ulangi pemeriksaan sampai masukan nya valid
    while (true){
        // tampilkan pertanyaan nya
        cout << pesan;
        // jika masukan habis, hentikan fungsi ini
        if (!getline(cin, byonce)) return "";
        // jika masukan tidak kosong, maka kembalikan nilai masukan nya
        if (!byonce.empty()) return byonce;
        // selain itu, tampilkan peringatan
        cout << ">> Masukan tidak boleh kosong agar data yang disimpan lengkap.\n";
    }
}

// kemudian untuk validasi tanggal nya
static bool CekTanggal(Tanggal& t){
    //selama masukan salah ulangi terus dengan
    while(true){
        // tampilkan dulu pertanyaan nya juga
        cout << "Tannggal (hari bulan tahun) : ";
        // untuk variabel penampung nya kami gunakan ini
        string boboboi, solar;
        // jika masukan habis, hentikan fungsi ini
        if (!getline(cin, boboboi)) return false;
        // kemudian kami gunakan stringstream agar bisa di ubah menjadi int
        istringstream iss(boboboi);
        // kemudian baca kesmua masukan yang sudah valid ini dengan
        bool pewpew = static_cast<bool>(iss >> t.hari >> t.bulan >> t.tahun);
        // di saat masukan sudah tervalidasi maka
        if (pewpew && !(iss >> solar) && TanggalValid(t)) return true;
        // selain itu, tampilkan peringatan
        cout << ">> Sesuikan tanggal dengan contoh.\n";
    }
}

// setelah itu, kami buat menu-menu untuk setiap penggunaan nya, pertama untuk buku
static void MenuBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi){
    // tampilkan dulu pilihan sub menu nya
    cout << "\n=== Pengelolaan Buku ===\n1. Tambahkan Buku\n2. Ubah Buku\n3. Hapus Buku\n0. Kembali\n";
    // kemudian baca pilihan masukan
    int pilihan = CekInt("Pilihan : ");
    // jika pilihan nya 1
    if (pilihan == 1){
        // tambahkan buku baru
        Buku b;
        // kemudian baca semua data masukan yang dibutuhkan
        b.kode = CekTeks("Kode Buku (BK-) : ");
        b.judul = CekTeks("Judul Buku : ");
        b.penulis = CekTeks("Penulis Buku : ");
        b.kategori = CekInt("Kategori Buku (0 = Pemrograman, 1 = Basis Data, 2 = Jaringan, 3 = Matematika, 4 = Umum) : ");
        b.tahun = CekInt("Tahun Terbit : ");
        b.stok = CekInt("Stok Buku : ");
        // kemudian untuk memhitung berapa kali buku ini di pinjam, kami set dulu ke 0
        b.TotalDiPinjam = 0;
        // jika berhasil di tambahkan, tampilkan pesan berhasil
        if (TambahkanBuku(buku, b)) cout << ">> Buku berhasil ditambahkan.\n";
        // selain itu, tampilkan pesan gagal
        else cout << ">> Buku gagal ditambahkan.\n";
    } // jika pilihan nya 2, maka
    else if(pilihan == 2){
        // cari dulu kode buku yang ingin di ubah
        string kode = CekTeks("Kode Buku yang ingin diubah : ");
        // untuk ubah judul nya, penulisnya, dan stok nya
        string judul = CekTeks("Judul Baru : ");
        string penulis = CekTeks("Penulis Baru : ");
        int stok = CekInt("Stok Baru : ");
        // jika berhasil
        if (UbahBuku(buku, kode, judul, penulis, stok)) cout << ">> Buku berhasil diubah.\n";
        // jika gagal
        else cout << ">> Buku gagal diubah karena kode tidak ditemukan.\n";
    } // untuk pilihan 3 
    else if (pilihan == 3){
        // cari dulu kode nya juga
        string kode = CekTeks("Kode Buku yang ingin dihapus : ");
        // jika ditemukan maka, penghapusan berhasil
        if (HapusBukuAman(buku, transaksi, kode)) cout << ">> Buku berhasil dihapus.\n";
        // jika tak ditemukan
        else cout << ">> Buku gagal dihapus karena kode tidak ditemukan atau sedang dipinjam.\n";
    }// dan untuk pilihan lainnya
    else if(pilihan != 0){
        // maka tampilkan ini
        cout << ">> Pilihan tidak tersedia.\n";
    }
}

// untuk menu kenanggotaan nya kami gunakan fungsi ini
static void MenuAnggota(DaftarAnggota& anggota){
    // tampilkan pilihan sub menu nya dulu
    cout << "\n=== Pengelolaan Anggota ===\n1. Tambahkan Anggota\n2. Ubah Anggota\n3. Tampilkan Anggota\n0. Kembali\n";
    // baca pilihan masukan nya
    int pilihan = CekInt("Pilihan : ");
    // jika pilihan nya 1
    if (pilihan == 1){
        // tambahkan anggota barunya
        Anggota a;
        // kemudian baca semua data masukan yang dibutuhkan juga
        a.id = CekTeks("ID Anggota (AG-) : ");
        a.nama = CekTeks("Nama Anggota : ");
        a.prodi = CekTeks("Program Studi : ");
        // karena anggota baru, maka ia belum meminjam buku
        a.SedangMeminjam = 0;
        // di saat berhasil maka
        if (TambahkanAnggota(anggota, a)) cout << ">> Anggota berhasil ditambahkan.\n";
        // jika tidak
        else cout << ">> Anggota gagal ditambahkan dikarenakan ID sudah ada atau format ID nya salah.\n";
    }// kalau pilihan nya 2
    else if(pilihan == 2){
        // cari dulu ID anggota yang ingin di ubah
        string id = CekTeks("ID Anggota yang ingin diubah : ");
        // kemudian baca masukan baru untuk nama dan prodi nya
        string nama = CekTeks("Nama Baru : ");
        string prodi = CekTeks("Program Studi Baru : ");
        // jika berhasil
        if (UbahAnggota(anggota, id, nama, prodi)) cout << ">> Anggota berhasil diubah.\n";
        // jika gagal
        else cout << ">> Anggota gagal diubah karena ID tidak ditemukan.\n";
    }// untuk pilihan 3
    else if(pilihan == 3){
        // tampilkan tabel nya
        TampilkanHeaderAnggota(anggota);
    }// kalo pilihan nya diluar itu
    else if(pilihan != 0){
        // tampilkan peringatan
        cout << ">> Pilihan tidak tersedia.\n";
    }
}

// kemudian untuk menu daftar buku yang ada
static void MenuDaftarBuku(DaftarBuku& buku){
    // tampilkan pilihan sub menu nya dulu
    cout << "\nUrutkan Buku Berdasarkan : 1. kode 2. judul 3. paling banyak di pinjam \n";
    // kemudian baca pilihan nya juga
    int hush = CekInt("Pilihan : ");
    // ini pillihan harus dari 1 spd 3, jadi
    if(hush < 1 || hush > 3){
        // tidak boleh
        cout << ">> Pilihan tidak tersedia.\n";
        // kemudaian kembali dari menu utama
        return;
    }
    // kemudian urutkan semua nya
    UrutkanBuku(buku, hush);
    // kemudian tabel 
    TampilkanBuku(buku);
}


// Kemudian untuk menu pinjaman nya kita gunakan fungsi ini
static void MenuPinjaman(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota){
    // baca dulu masukan data yg diperlukan
    string idAg = CekTeks("ID Anggota : ");
    string KodeBK = CekTeks("Kode Buku : ");
    // kemudian baca tanggal nya
    Tanggal tgl;
    // jika masukan nya habis, batalkan dulu
    if (!CekTanggal(tgl)) return;
    // di saat berhasil meminjam nya, maka
    if (PinjamBuku(transaksi, buku, anggota, idAg, KodeBK, tgl)){
        // tampilkan pesan transaksi peminjaman berhasil
        cout << ">> Peminjaman berhasil. Dengan nomor transaksi : " << transaksi.data[transaksi.n - 1].nomor << "\n";
        // kemudian tanggal batas kembali nya
        cout << ">> Batas pengembalian buku : ";
        // dengan label tanggal pinjam + 7 hari 
        CetakTanggal(TambahHari(tgl, Lama_Peminjaman));
        // kemudian tampilkan ket lama pinjaman 
        cout << " (Lama peminjaman : " << Lama_Peminjaman << " hari)\n";
    } // jika gaga;
    else {
        cout << ">> Peminjaman gagal. Pastikan ID anggota dan kode buku benar, buku tersedia, dan anggota belum meminjam lebih dari " << Maks_Pinjaman << " buku.\n";
    }
}

// untuk menu pengembalian nya kami gunakan fungsi ini
static void MenuPengembalian(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota){
    // baca dulu nomor transaksi nya
    int nomor = CekInt("Nomor Transaksi : ");
    // kemudian baca tanggal pengembalian nya
    Tanggal tgl;
    // jika masukan habis, batalkan dulu
    if (!CekTanggal(tgl)) return;
    // jika kembalian berhasil, maka
    if (KembalikanBuku(transaksi, buku, anggota, nomor, tgl)){
        // hitung denda nyaaa
        int skrtskrt = transaksi.data[nomor - 1].denda;
        // kemudian tampilkan dendanya
        cout << ">> Pengembalian berhasil. Dengan dikenakan denda : Rp " << skrtskrt << "\n";
    }// jika gagal
    else {
        cout << ">> Pengembalian gagal. Pastikan nomor transaksi benar dan buku belum dikembalikan sebelumnya atau tanggal nya sudah benar.\n";
    }
}

// untuk mencari buku nya, kami gunakan fungsi ini
static void MenuCariBuku(DaftarBuku& buku){
    // sub menu nya dulu
    cout << "\n=== Pencarian Buku ===\n1. Berdasarkan potongan judul\n2. Berdasarkan kode\n0. kembali\n";
    // kemudian baca pilihan 
    int pilihan = CekInt("Pilihan : ");
    // jika pilihan nya 1
    if (pilihan == 1){
        // cari buku berdasarkan potongan judul nya
         // baca kata kunci nya
        string kata = CekTeks("Kata kunci judul : ");
        // kemudian tampilkan hasil yang cocok
        MencariJudul(buku, kata);
        }// untuk nomor 2
         else if(pilihan == 2){
         // baca kode masukkan nya
         string kode = CekTeks("Kode Buku : ");
         // cari kode bukunya dengan binary search
         Buku* p = MencariKode(buku, kode);
         // jika tidak ditemukan
         if(p == nullptr){
         cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
        }// jika ditemukan
         else{ // cetak judul nya
             TampilkanHeaderBuku();
             // cetak dengan pointer
            TampilkanBaris(*p);
        }
    } // jika pilihan nya 0
    else if(pilihan != 0){
        // tampilkan peringatan
        cout << ">> Pilihan tidak tersedia.\n";
    }
}

// untuk menu laporan nya kami gunakan fungsi ini
static void MenuLaporan(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota){
    // untuk sub menu nya dulu 
    cout << "\n=== Laporan ===\n1. Rekap per kategori per bulan nya\n2. Total Denda nya\n3. Riwayat Transaksi\n0. Kembali\n";
    // kemudian baca pilihan nya
    int pilihan = CekInt("Pilihan : ");
    // kemufian untuk pilihan 1
    if (pilihan == 1){
        // buat tabel rekapan nya
        int rekap[Jumlah_Kategori][Jumlah_Bulan];
        // kemudian isi tabel nya dengan data transaksi
        IsiRekapan(transaksi, buku, rekap);
        // kemudian cetak tabel nya yg lengkap
        TampilkanRekap(rekap, Nama_Kategori);
    } // untuk total denda nomor 2
    else if(pilihan == 2){
        // hitung total denda nya
        cout << ">> Total denda keseluruhan : Rp" << TotalDenda(transaksi.data, transaksi.n) << "\n";
    } // untuk di nomor 3 ini
    else if(pilihan == 3){
        // baca dulu ID anggota nya
        string id = CekTeks("ID Anggota : ");
        // jika tidak ada
        if(MencariId(anggota, id) == nullptr){
            cout << ">> Anggota dengan ID " << id << " tidak ditemukan.\n";
        }// jika ada
        else {
            // cek riwayat nya
            int brtbrt = Riwayat(transaksi.data, transaksi.n, id);
            // jika belum ada riwayat nya
            if(brtbrt == 0) cout << "(Belum pernah melakukan transaksi)\n";
        }
    }// jika pilihan nya di luar dari ketentuan maka
    else if(pilihan != 0){
        cout << ">> Pilihan tidak tersedia.\n";
    }
}

// kemudian main program nya
int main(){
    // inisialisasi kapasitas nya dulu
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);
    // kemudian pilihan menu utaman nya
    int pilihan;
    do{
        // ini untuk menu nya
        cout << "\n==== Perpustakaan Mini ====\n" << "1. Kelola Buku\n" << "2. Kelola Anggota\n" << "3. Daftar Buku\n" << "4. Pinjam Buku\n" << "5. Kembalikan Buku\n" << "6. Cari Buku\n" << "7. Laporan Bulanan\n" << "0. Keluar\n";
       // baca pilihan nya
        pilihan = CekInt("Pilihan : ");
        // untuk pilihan-pilihan nya
        switch(pilihan){
            case 1 : MenuBuku(buku, transaksi); break;
            case 2 : MenuAnggota(anggota); break;
            case 3 : MenuDaftarBuku(buku); break;
            case 4 : MenuPinjaman(transaksi, buku, anggota); break;
            case 5 : MenuPengembalian(transaksi, buku, anggota); break;
            case 6 : MenuCariBuku(buku); break;
            case 7 : MenuLaporan(transaksi, buku, anggota); break;
            case 0 : cout << "Thank you for your contribution.\n"; break;
            default : cout << ">> Pilihan tidak tersedia.\n"; 
        }
    }// ulang selama pengguna belum memilih 0
    while(pilihan != 0);
    // bebaskan memori yang digunakan
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    // dan selesai
    return 0;
}