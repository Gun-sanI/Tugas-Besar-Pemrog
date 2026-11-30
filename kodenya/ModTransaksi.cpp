// menggunakan library cin, cout dan untuk setw. lalu penggunaan prototipe yg sudah di buat
#include <iostream>
#include <iomanip>
#include "gambaran.hpp"

// kami buat dulu fungsi untuk mengatur array nya
void inisialisasi(DaftarTransaksi& d, int KapasitasAwal){
    // minimal kapasitas awalnya
    if (KapasitasAwal < 1) KapasitasAwal = 1;
    // kemudian minta memori heap
    d.data = new Transaksi[KapasitasAwal];
    // untuk awalan, jika belum ada data transaksi
    d.n = 0;
    // simpan kapasitas awalan nya
    d.kapasitas = KapasitasAwal;
}

// lalu untuk membebaskan memori, kami gunakan ini
void bebaskan(DaftarTransaksi& d){
    // hapus array dari heap yang sudah ada
    delete[] d.data;
    // untuk menghidari kemungkinan pointer menggatung nanti nya, maka
    d.data = nullptr;
    // kemudian set yang di targetkan nanti jadi 0
    d.n = 0;
    // kapasitas nya juga
    d.kapasitas = 0;
}

// dan untuk menggadakan array nya jika kapasitas awal tidak cukup
static void Perbesar(DaftarTransaksi& d){
    // buat array dengan kapasitas baru dua kali lipat
    int KapasitasBaru = d.kapasitas * 2;
    // buat arra barunya dengan
    Transaksi* baru = new Transaksi[KapasitasBaru];
    // salin isi array lama dengan ini
    for (int i = 0; i < d.n; i++){
        // salin transaksi nya
        baru[i] = d.data[i];
    }
    // hapus array yang lama
    delete[] d.data;
    // arahkan data nya ke array yg baru
    d.data  = baru;
    // simpan kapasitas baru
    d.kapasitas = KapasitasBaru;
}

// untuk penerapan tanggal pada peminjaman nya nanti, pasti akan ada saat jatuh di tahun kabisat jadi harus di cek dulu
static bool Kabisat(int tahun){
    // kami kunci tahun kabisat nya dengan
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

// sehingga nanti pada satu bulan nya memiliki n banyak hari
static int HariDalamBulan(int bulan, int tahun){
    // hari untuk ke setiap bulan 
    const int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    // untuk tahun kabisat nya
    if (bulan == 2 && Kabisat(tahun)) return 29;
    // dan untuk sisa perhitung bulan lainnya kami menggunakan
    return hari[bulan - 1];
}

// dan nanti untuk memverifikasi tanggal nya kami gunakan
bool TanggalValid(const Tanggal& t){
    // pertama - tama cek dulu rentang tahu nya
    if (t.tahun < 1900 || t.tahun > 2100) return false;
    // dan bulan setidak nya berada di rentan 1 smpd 12
    if (t.bulan < 1 || t.bulan > 12) return false;
    // dan hari nya, setidaknya tidak melebihi hari yang sudah ditentukan pada setiap bulan
    return t.hari >= 1 && t.hari <= HariDalamBulan(t.bulan, t.tahun);
}

// kamudian untuk per hari nya kami hitung dengan fungsi ini
static int NomorHari(const Tanggal& t){
    // variabel untuk menampung jumlah harinya
    int total = 0;
    // untuk yang pertama, kami hitung dulu hari pada tahun sebelum tahun masukannya
    for (int th = 1900; th < t.tahun; th++){
        // untuk tahun kabisat nya
        total += Kabisat(th) ? 366 : 365;
    }
    // lalu, hitung hari pada setiap bulan dari awal bulan hingga bulan masukan
    for (int bl = 1; bl < t.bulan; bl++){
        // hitung hari untuk tiap bulan nya
        total += HariDalamBulan(bl, t.tahun);
    }
    // kemudian tambahkan hari pda bulan yang sedang berjalan
    return total + t.hari;
}

// lalu untuk menghitung rentan hari pengembalian nanti nya, kami gunakan kerangka ini
int SelisihHari(const Tanggal& awal, const Tanggal& akhir){
    // yaitu dengan mengurangi nomor hari nya
    return NomorHari(akhir) - NomorHari(awal);
}

// karena ini peminjaman, mungkin peminjam dari buku yg bersangkutan ingin memperpanjang nya, jadi kami buat ini
Tanggal TambahHari(const Tanggal& tgl, int jumlah){
    // ketahui tanggal awal dulu
    Tanggal hasil = tgl;
    // kemudian hitung hari satu per satu
    for (int i =0; i < jumlah; i++){
        // tambah satu hari
        hasil.hari++;
        // jika hari melawati tanggal akhir bulan, maka perhitungan harus di ulangi
        if (hasil.hari > HariDalamBulan(hasil.bulan, hasil.tahun)){
            // jadikan hari menjadi 1
            hasil.hari = 1;
            // lalu pindah ke bulan berikutnya
            hasil.bulan++;
            // Kemudian jika melewati bulan desembar, otomatis ada pergatian tahun, sehingga
            if (hasil.bulan > 12){
                // rest bulan nya
                hasil.bulan = 1;
                // tambahkan tahunya
                hasil.tahun++;
            }
        }
    }
    return hasil;
}

// setelah itu, untuk mencetak tanggal dengan formal, kami gunakan ini
void CetakTanggal(const Tanggal& t){
    // cetak tiga bagian tanggal seperti format d/m/y
    cout << t.hari << "/" << t.bulan << "/" << t.tahun;
}

// lalu untuk melakukan proses peminjaman nya, kami buat fungsi ini
bool PinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a, const string& idAg, const string& kodeBK, const Tanggal& tgl){
    // cek dulu validasi yang diperlukan, seperti tanggal
    if (!TanggalValid(tgl)) return false;
    // untuk validasi ke anggotaan, cari dulu, jika tidak ada berarti tidak valid
    Anggota* ag = MencariId(a, idAg);
    if (ag == nullptr) return false;
    // lalu untuk validasi bukunya, hampir sama seperti validasi anggota
    Buku* bk = MencariKode(b, kodeBK);
    if (bk == nullptr) return false;
    // kemudian, kami membatasi peminjaman yang bisa dilakukan oleh satu anggota dengan
    if (ag->SedangMeminjam >= Maks_Pinjaman) return false;
    // dan jika stok buku nya habis, maka tidak bisa melakukan pinjaman
    if (bk->stok <= 0) return false;
    // jika array penuh, perbesar lagi dengan fungsi sebelumnya
    if (t.n == t.kapasitas) Perbesar(t);
    // kemudian jika sudah tervalidasi, siapkan transaksi baru nya terlebih dahulu
    Transaksi baru;
    // catat nomor transakasi nya 
    baru.nomor = t.n + 1;
    // dan catat data data yang diperlukan
    baru.id_anggota = idAg;
    baru.KodeBuku = kodeBK;
    baru.TglPinjam = tgl;
    // belum di isi karena baru di pinjam
    baru.TglKembali = {0, 0, 0};
    // karena baru meminjam juga
    baru.selesai = false;
    // denda juga belum ada
    baru.denda = 0;
    // kemudian simpan ke array yang sudah ada
    t.data[t.n] = baru;
    // tambahkan jumlah transaksi nya
    t.n++;
    // kurangi stok bukunya, karena buku dipinjma
    bk->stok--;
    // data peminjaman juga bertambah
    bk->TotalDiPinjam++;
    // total peminjaman oleh amggota juga pastinya bertambah
    ag->SedangMeminjam++;
    return true;
}

// dan setelah proses peminjaman selesai, harus ada detai keluaran nya
void HitungDenda(const Transaksi& tr, const Tanggal& tgl, int& HariTelat, int& Denda){
    // keluaran jumlah berapa hari bukunya di pinjam
    int lama = SelisihHari(tr.TglPinjam, tgl);
    // hitung telat mulai dari hari ke tujuhh
    HariTelat = lama > Lama_Peminjaman ? lama - Lama_Peminjaman : 0;
    // terapkan denda sebesar 1k per hari telat nya pengembalian
    Denda = HariTelat * Denda_Harian;
}

// untuk proses mengembalikan bukunya, kami buatkan seperti in
bool KembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a, int nomor, const Tanggal& tgl){
    // seperti seblumnya, kami validasi dulu dta-datanya
    if (!TanggalValid(tgl)) return false;
    // kemudian jika ada, cari transaksi peminjaman nya untuk validasi lebih lanjut
    for (int i = 0; i < t.n; i++){
        // jika nomor transaksi lain maka lewati
        if (t.data[i].nomor != nomor) continue;
        // jika nanti ditemukan, simpan hasil
        Transaksi& tr = t.data[i];
        // lalu, jika pengembalian sudah selesai sebelumnya maka tidak usah melakukan pengembalian ulang
        if (tr.selesai) return false;
        // jika tidak, lanjut dengan memvalidasi tanggal nya di;i
        if (SelisihHari(tr.TglPinjam, tgl) < 0) return false;
        // kemudian cari bukunya
        Buku* bk = MencariKode(b, tr.id_anggota);
        // dan cari anggota yang meminjamnya
        Anggota* ag = MencariId(a, tr.id_anggota);
        // jikalau buku atau anggota tidak ditemukan, pasti ada yang salah, maka dari itu
        if (bk == nullptr || ag == nullptr) return false;
        // dan selanjutnya, untuk menghitung hari nya, kami bikin variabel penampung nya dulu
        int HariTelat = 0;
        int Denda = 0;
        // kemudian hitung dendan nya dengan parameter keluaran sebelum nya
        HitungDenda(tr, tgl, HariTelat, Denda);
        // dan catat data data yang penting
        tr.TglKembali = tgl;
        // karena mengembalikan
        tr.selesai = true;
        tr.denda = Denda;
        // karena sudah dikembalikan, buku bertambah
        bk->stok++;
        // dan peminjaman yg dilakukan anggota berkurang
        ag->SedangMeminjam--;
        return true;
    }
    // namun jika nomor transaksi sedari awal tidak ada
    return false;
}

// lalu, untuk mengecek jika buku yg bersangkutan masih di punjam atau tidak, kami gunakan ini 
bool SedangPinjam(const DaftarTransaksi& t, const string& kode){
    // telusuri dulu semua transaksi yang ada
    for (int i = 0; i < t.n; i++){
        // kemudain cek jika ada yang belum di kembalikan
        if (t.data[i].KodeBuku == kode && !t.data[i].selesai) return true;
    }
    // jika belum ada yg meminjam nya
    return false;
}

// jumlahkan semua denda dulu
int TotalDenda(const Transaksi arr[], int n){
    // dengan base case nya
    if (n == 0) return 0;
    // kemudian hitung dengan menambahkan dengan denda terakhir dan total semuanya
    return arr[n - 1].denda + TotalDenda(arr, n - 1);
}

// jika nanti pada pengembalian dikenakan denda, maka jumlah denda juga harus di hiting, jadi kami gunakan fungsi rekursif
int Riwayat(const Transaksi arr[], int n, const string& idAg){
    // untuk base case nya, dimana semua array pasti di periksa
    if (n == 0) return 0;
    // agar urutan nya nanti terlihat lebih rapi, dilakukan pengecekan ulang
    int jumlah = Riwayat(arr, n - 1, idAg);
    // kemudian cek dengan mengikuti id anggotan nya
    if (arr[n - 1].id_anggota != idAg) return jumlah;
    // jika id nya cocok maka tuliskan nomoe transaksi nya
    const Transaksi& tr = arr[n - 1];
    // tampilkan data nya
    cout << "#" << tr.nomor << "  " << tr.KodeBuku << " pinjam";
    CetakTanggal(tr.TglPinjam);
    // jika buku nya sudah di kembalikan maka
    if (tr.selesai){
        // cetak pengembalian, tanggal kembali, dan denda nya
        cout << " kembali ";
        CetakTanggal(tr.TglKembali);
        cout << " dikenai denda Rp" << tr.denda;
    } else {
        // jika buku belum di kembalikan
        cout << " (buku masih di pinjam)";
    }
    cout << endl;
    // agar pengecekan nya bisa menyeluruh
    return jumlah +1;
}

// dan untuk rekapan nya, kita hitung dulu semau data nya
void IsiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][Jumlah_Bulan]){
    // maka dari itu telusuri dulu semua data pada kategori nya, dimana loop pertma ini kategori bukunya
    for (int k = 0; k < Jumlah_Kategori; k++){
        // dan ini untuk menulusuri setaip bulan nya
        for (int m = 0; m < Jumlah_Bulan; m++){
            // di awali dengan 0 untuk menghindari nilai acak  yg mungkin muncul
            rekap[k][m] = 0;
        }
    }
    // kemudian telusuri kesemua transaksi nya
    for (int i = 0; i < t.n; i++){
        // cari buku yang di pinjam nya
        for (int j = 0; j < b.n; j++){
            // temukan buku yg dipinjam dengan mencocokan nya
            if (b.data[j].kode == t.data[i].KodeBuku){
                // kemudian jadikan ke 12 bulan jadi indeks 0 - 11
                int bulan = t.data[i].TglPinjam.bulan - 1;
                // dan hitung banyak nya rekapan yg ada
                rekap[b.data[j].kategori][bulan]++;
                // karena sudah ketemu, maka pencarian di hentikan
                break;
            }
        }
    }
}

// kemudain untuk menemukan kategori buku yang paling banyak di minati, kami hitung dengan ini
int KategoriTerpopuler(const int rekap[][Jumlah_Bulan]){
    // pertama - tama, belum ada kategori yg terbaik
    int terbaik = 0;
    //  dan untuk mengetauhui yang terbaik nya nanti, kami buat tekor total peminjaman sementara dengan -1, agar berpa pun nilai nya pasti ada yang lebih banyak peminjaman nya
    int TotalTerbaik = -1;
    // dari sini, periksa dulu kategori nya
    for (int k = 0; k < Jumlah_Kategori; k++){
        // dengan perhitungan totalnya
        int total = 0;
        // dengan menghitung banyak buku yang di pinjam dalam 12 bulan terakhir
        for (int m = 0; m < Jumlah_Bulan; m++){
            // tambhkan nilai tiap bulan nya
            total += rekap[k][m];
        }
        // kemudian hitung total yang sekarang ini dengan
        if (total > TotalTerbaik){
            // simpan total yang terbesar
            TotalTerbaik = terbaik;
            // simpan kategorinya
            terbaik = k;
        }
    }
    // kemudian kembalikan kategori yang terpopuler
    return terbaik;
}

// dan terakhir, tampilkan tabel rekapan nya
void TampilkanRekap(const int rekap[][Jumlah_Bulan], const string NamaKategori[]){
    // kami, buat judul setiap kolom nya menjadi nama bulan dulu
    const string NamaBulan[Jumlah_Bulan] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun", "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    // untuk total perhitungan kolom nya
    int TotalBulan[Jumlah_Bulan] = {0};
    // untuk total perhitunga seluruh peminjaman nya
    int TotalSemua = 0;
    // Judul kolom pertama nya
    cout << left << setw(14) << "Rekapan";
    // dan untuk judul ke 12 bulan nya
    for (int m = 0; m < Jumlah_Bulan; m++) cout << setw(5) << NamaBulan[m];
    // kemudian untuk kolom total nya
    cout << "Total\n";
    // kemudian hitung nanti bukunya untuk setiap kategorinya
    for (int k = 0; k < Jumlah_Kategori; k++){
        // variabel penampung untuk menghitung jumlah peminjaman pada satu kategori ny
        int TotalBaris = 0;
        // kemudian cetak nama kategorinya
        cout << left << setw(14) << NamaKategori[k];
        // dan hitung tiap data peminjaman nya dari 12 bulan terakhir
        for (int m = 0; m < Jumlah_Bulan; m++){
            // dan tampilkan nilai sel nya
            cout << left << setw(14) << rekap[k][m];
            // tambahkan data data nye ke baris yg ada
            TotalBaris += rekap[k][m];
            // dan ke kolom juga, agar perhitungan total nya tercover untuk semua
            TotalBulan[m] += rekap[k][m];
        }
        // kemudain tampilkan total baris nya dulu
        cout << TotalBaris << "\n";
        // dan hitung semua peminjaman dari semua kategori maupun bulan
        TotalSemua += TotalBaris;
    }
    // buat baris total dulu
    cout << left << setw(14) << "Total";
    // untuk total tiap bulan  nya
    for (int m = 0; m < Jumlah_Bulan; m++) cout << setw(5) << TotalBulan[m];
    // tampilakn total keseluruhan nya
    cout << TotalSemua << "\n";
    // dan jika belum ada buku yang di pinjam maka tampilakan ini
    if (TotalSemua == 0){
        cout << ">> Kategori terpopuler saat ini: -\n";
    } else {
        // jika sudah pernah ada peminjaman
        cout << ">> Kategori terpopuler saat ini : " << NamaKategori[KategoriTerpopuler(rekap)] << "\n";
    }
}