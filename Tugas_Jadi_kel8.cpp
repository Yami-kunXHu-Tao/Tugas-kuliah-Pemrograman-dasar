// TUGAS PROJEK AKHIR PEMROGRAMAN DASAR - KELOMPOK 8
// SISTEM PENGOLAHAN NILAI AKADEMIK SISWA SMA

#include <iostream>
#include <string>
#include <fstream>
#include <ctime>

using namespace std;

// ============================================================================
// KONSTANTA GLOBAL & STRUCT SISWA (BAGIAN 2 - DHANI / SRS 3.2-3.4)
// ============================================================================

const int    JUMLAH_MAPEL   = 5;
const int    MAX_SISWA      = 100;
const double KKM_DEFAULT    = 75.0;
const string NAMA_FILE      = "data_siswa.txt";

const string NAMA_MAPEL[JUMLAH_MAPEL] = {
    "Matematika", "Bahasa Indonesia", "Bahasa Inggris", "IPA", "IPS"
};
const string SINGKAT_MAPEL[JUMLAH_MAPEL] = {
    "MTK", "BIN", "BIG", "IPA", "IPS"
};

struct Siswa {
    string nis;
    string nama;
    string kelas;
    double nilai[JUMLAH_MAPEL];
    double rata;
    char   grade;
    string status;
};

// ============================================================================
// PROTOTIPE FUNGSI
// ============================================================================

// Bagian 1: Mauluddin (Anggota 1) - Validasi Input & Utilitas
int    bacaInt(int minVal, int maxVal);
double bacaDouble(double minVal, double maxVal);
string bacaString(string prompt);
void   cetakKolom(string teks, int lebar);
string formatDesimal(double x);
string keKecil(string s);
string keString(int x);
int    keInt(string s);
double keDouble(string s);
string pangkas(string s);
bool   adaAngka(string t);
string buatKolomKiri(string teks, int lebar);
string buatKolomKanan(string teks, int lebar);
void   cetakKolomKanan(string teks, int lebar);
string potongTeks(string teks, int lebar);
string formatNilai(double x);
char   hurufKecil(char c);
void   jedaMenu();

// Bagian 2: Dhani (Anggota 2) - Input Data Siswa
bool tambahSiswa(Siswa data[], int &jumlah);
bool nisSudahAda(Siswa data[], int jumlah, string nis);

// Bagian 3: Cheya (Anggota 3) - Perhitungan Nilai
void   hitungRata(Siswa *s);
char   tentukanGrade(double rata);
string tentukanStatus(double rata, double kkm);
void   hitungSemua(Siswa data[], int jumlah, double kkm);

// Bagian 4: Sabah (Anggota 4) - Statistik Kelas
double jumlahRata(Siswa data[], int n);
int    indeksTertinggi(Siswa data[], int n);
int    indeksTerendah(Siswa data[], int n);
void   tampilStatistik(Siswa data[], int jumlah);
double jumlahRataLoop(Siswa data[], int n);
int    indeksTertinggiLoop(Siswa data[], int n);
int    indeksTerendahLoop(Siswa data[], int n);

// Bagian 5: Anggota 5 - File I/O & Tabel Output
bool   simpanFile(Siswa data[], int jumlah, string namaFile);
bool   bacaFile(Siswa data[], int &jumlah, string namaFile);
void   tampilTabel(Siswa data[], int jumlah);
int    pecahBaris(string baris, string bagian[], int maks);
string buatGarisTabel();
string buatHeaderTabel();
string buatBarisTabel(const Siswa &s, int no);
void   cetakGaris();
void   cetakHeader();
void   cetakBaris(const Siswa &s, int no);

// Bagian 6: Mauluddin (Anggota 1) - Menu Utama
void   tampilMenu(string userAktif);

// Fitur tambahan dari Reza (Di Luar MVP)
bool   login(string &userAktif);
bool   editSiswa(Siswa data[], int jumlah);
bool   hapusSiswa(Siswa data[], int &jumlah);
void   tampilRemedial(Siswa data[], int jumlah, double kkmMapel[]);
int    indeksTertinggiMapel(Siswa data[], int n, int mapel);
void   tampilTertinggiPerMapel(Siswa data[], int jumlah);
void   tampilRanking(Siswa data[], int jumlah);
void   cariSiswa(Siswa data[], int jumlah);
string dapatkanTanggalWaktu();
bool   eksporLaporan(Siswa data[], int jumlah, double kkm,
                     double kkmMapel[], string namaFile);
void   tampilMenuTambahan();
void   menuTambahan(Siswa data[], int &jumlah, double &kkm,
                    double kkmMapel[], bool &adaPerubahan);


// ============================================================================
// BAGIAN 1: MAULUDDIN (ANGGOTA 1) - Validasi Input & Utilitas Tampilan
// ============================================================================

// Membaca bilangan bulat dalam rentang [minVal, maxVal] dengan validasi aman.
int bacaInt(int minVal, int maxVal) {
    string s;
    while (true) {
        if (!getline(cin, s)) return minVal;
        s = pangkas(s);
        if (adaAngka(s) && s.find('.') == string::npos && s.length() <= 9) {
            int x = keInt(s);
            if (x >= minVal && x <= maxVal) return x;
        }
        cout << "[!] Input tidak valid (masukkan angka "
             << minVal << "-" << maxVal << "). Coba lagi: ";
    }
}

// Membaca bilangan desimal dalam rentang [minVal, maxVal] dengan validasi aman.
double bacaDouble(double minVal, double maxVal) {
    string s;
    while (true) {
        if (!getline(cin, s)) return minVal;
        s = pangkas(s);
        if (adaAngka(s) && s.length() <= 15) {
            double x = keDouble(s);
            if (x >= minVal && x <= maxVal) return x;
        }
        cout << "[!] Input tidak valid (masukkan nilai "
             << formatNilai(minVal) << "-" << formatNilai(maxVal) << "). Coba lagi: ";
    }
}

// Membaca teks non-kosong dari pengguna tanpa karakter pemisah '|'.
string bacaString(string prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) return "";
        s = pangkas(s);
        if (s.length() == 0) {
            cout << "[!] Input tidak boleh kosong.\n";
        } else if (s.find('|') != string::npos) {
            cout << "[!] Karakter '|' tidak boleh dipakai.\n";
        } else {
            return s;
        }
    }
}

// Mencetak teks rata kiri dengan lebar kolom tetap ke layar.
void cetakKolom(string teks, int lebar) {
    cout << buatKolomKiri(teks, lebar);
}

// Mengubah angka desimal menjadi string berformat tepat 2 angka di belakang koma.
string formatDesimal(double x) {
    bool negatif = (x < 0);
    if (negatif) x = -x;
    long long total = (long long)(x * 100.0 + 0.5 + 1e-9);
    long long bulat = total / 100;
    int pecah = (int)(total % 100);
    string hasil = (negatif && total > 0 ? "-" : "") + keString((int)bulat) + ".";
    if (pecah < 10) hasil += "0";
    hasil += keString(pecah);
    return hasil;
}

// Mengubah seluruh karakter huruf kapital dalam string menjadi huruf kecil.
string keKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) s[i] = hurufKecil(s[i]);
    return s;
}

// Mengubah bilangan bulat menjadi string.
string keString(int x) {
    if (x == 0) return "0";
    long long val = x;
    bool negatif = (val < 0);
    if (negatif) val = -val;
    string s = "";
    while (val > 0) {
        s = char('0' + (val % 10)) + s;
        val /= 10;
    }
    if (negatif) s = "-" + s;
    return s;
}

// Mengubah string berisi digit bulat tak-negatif menjadi int.
int keInt(string s) {
    int hasil = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}

// Mengubah string angka desimal tak-negatif menjadi double.
double keDouble(string s) {
    double hasil = 0.0, pecahan = 0.1;
    bool setelahTitik = false;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '.') {
            setelahTitik = true;
        } else if (!setelahTitik) {
            hasil = hasil * 10.0 + (s[i] - '0');
        } else {
            hasil += (s[i] - '0') * pecahan;
            pecahan /= 10.0;
        }
    }
    return hasil;
}

// Menghapus spasi, tab, dan '\r' di awal serta akhir string.
string pangkas(string s) {
    int awal = 0;
    int akhir = (int)s.length() - 1;
    while (awal <= akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) awal++;
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) akhir--;
    if (awal > akhir) return "";
    return s.substr(awal, akhir - awal + 1);
}

// Memeriksa apakah string hanya berisi angka valid tak-negatif dengan maksimal 1 titik desimal.
bool adaAngka(string t) {
    int titik = 0, digit = 0;
    for (int i = 0; i < (int)t.length(); i++) {
        if (t[i] >= '0' && t[i] <= '9') digit++;
        else if (t[i] == '.') titik++;
        else return false;
    }
    return digit > 0 && titik <= 1;
}

// Menghasilkan string rata kiri dengan lebar kolom tetap.
string buatKolomKiri(string teks, int lebar) {
    string hasil = teks;
    for (int i = (int)teks.length(); i < lebar; i++) hasil += " ";
    return hasil;
}

// Menghasilkan string rata kanan dengan lebar kolom tetap.
string buatKolomKanan(string teks, int lebar) {
    string hasil = "";
    for (int i = (int)teks.length(); i < lebar; i++) hasil += " ";
    hasil += teks;
    return hasil;
}

// Mencetak teks rata kanan dengan lebar kolom tetap ke layar.
void cetakKolomKanan(string teks, int lebar) {
    cout << buatKolomKanan(teks, lebar);
}

// Memotong teks yang melebihi lebar kolom dengan akhiran titik.
string potongTeks(string teks, int lebar) {
    if (lebar <= 0) return "";
    if ((int)teks.length() <= lebar) return teks;
    if (lebar == 1) return teks.substr(0, 1);
    return teks.substr(0, lebar - 1) + ".";
}

// Memformat angka: tampil tanpa desimal jika bulat, atau 2 desimal jika pecahan.
string formatNilai(double x) {
    if (x >= 0 && x <= 1000000 && x == (double)(int)x) return keString((int)x);
    return formatDesimal(x);
}

// Mengubah satu karakter huruf kapital menjadi huruf kecil.
char hurufKecil(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

// Menjeda layar hingga pengguna menekan Enter sebelum kembali ke menu.
void jedaMenu() {
    if (!cin) return;
    cout << "\nTekan [Spasi] + [Enter] (atau [Enter]) untuk melanjutkan...";
    char ch;
    while (cin.get(ch)) {
        if (ch == '\n') break;
    }
}


// ============================================================================
// BAGIAN 2: DHANI (ANGGOTA 2) - Input Data Siswa
// ============================================================================

// Menambahkan satu data siswa baru ke array data[] jika kapasitas masih tersedia dan NIS unik.
bool tambahSiswa(Siswa data[], int &jumlah) {
    cout << "\n--- TAMBAH DATA SISWA ---\n";
    if (jumlah >= MAX_SISWA) {
        cout << "[!] Data siswa sudah penuh (maks " << MAX_SISWA << ").\n";
        return false;
    }

    Siswa s;
    s.nis = bacaString("NIS              : ");
    if (s.nis == "") return false;
    if (nisSudahAda(data, jumlah, s.nis)) {
        cout << "[!] NIS sudah terdaftar.\n";
        return false;
    }

    s.nama  = bacaString("Nama             : ");
    if (s.nama == "") return false;
    s.kelas = bacaString("Kelas            : ");
    if (s.kelas == "") return false;

    for (int i = 0; i < JUMLAH_MAPEL; i++) {
        cout << "Nilai " << NAMA_MAPEL[i] << " (0-100): ";
        s.nilai[i] = bacaDouble(0, 100);
    }

    s.rata = 0.0;
    s.grade = ' ';
    s.status = "";

    data[jumlah] = s;
    jumlah++;
    cout << "[OK] Data siswa berhasil ditambahkan.\n";
    return true;
}

// Mengecek apakah NIS sudah terdaftar di dalam array data[].
bool nisSudahAda(Siswa data[], int jumlah, string nis) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].nis == nis) return true;
    }
    return false;
}


// ============================================================================
// BAGIAN 3: CHEYA (ANGGOTA 3) - Perhitungan Nilai
// ============================================================================

// Menghitung rata-rata nilai satu siswa menggunakan pointer Siswa *s.
void hitungRata(Siswa *s) {
    double total = 0.0;
    for (int i = 0; i < JUMLAH_MAPEL; i++) {
        total += s->nilai[i];
    }
    s->rata = total / JUMLAH_MAPEL;
}

// Menentukan grade huruf (A-E) berdasarkan nilai rata-rata siswa.
char tentukanGrade(double rata) {
    if (rata >= 85.0) return 'A';
    if (rata >= 75.0) return 'B';
    if (rata >= 65.0) return 'C';
    if (rata >= 55.0) return 'D';
    return 'E';
}

// Menentukan status kelulusan ("LULUS" atau "TIDAK LULUS") berdasarkan KKM.
string tentukanStatus(double rata, double kkm) {
    if (rata >= kkm) return "LULUS";
    return "TIDAK LULUS";
}

// Menghitung rata-rata, grade, dan status kelulusan untuk seluruh siswa di array data[].
void hitungSemua(Siswa data[], int jumlah, double kkm) {
    for (int i = 0; i < jumlah; i++) {
        hitungRata(&data[i]);
        data[i].grade  = tentukanGrade(data[i].rata);
        data[i].status = tentukanStatus(data[i].rata, kkm);
    }
}


// ============================================================================
// BAGIAN 4: SABAH (ANGGOTA 4) - Statistik Kelas
// ============================================================================

// Menjumlahkan total rata-rata dari n siswa pertama secara rekursif.
double jumlahRata(Siswa data[], int n) {
    if (n <= 0) return 0.0;
    return data[n - 1].rata + jumlahRata(data, n - 1);
}

// Mencari indeks siswa dengan rata-rata tertinggi dari n siswa pertama secara rekursif.
int indeksTertinggi(Siswa data[], int n) {
    if (n <= 0) return -1;
    if (n == 1) return 0;
    int idx = indeksTertinggi(data, n - 1);
    if (data[n - 1].rata > data[idx].rata) return n - 1;
    return idx;
}

// Mencari indeks siswa dengan rata-rata terendah dari n siswa pertama secara rekursif.
int indeksTerendah(Siswa data[], int n) {
    if (n <= 0) return -1;
    if (n == 1) return 0;
    int idx = indeksTerendah(data, n - 1);
    if (data[n - 1].rata < data[idx].rata) return n - 1;
    return idx;
}

// Menampilkan statistik kelas: jumlah siswa, rata-rata, tertinggi, terendah, kelulusan, dan juara per mapel.
void tampilStatistik(Siswa data[], int jumlah) {
    cout << "\n--- STATISTIK KELAS ---\n";
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return;
    }

    double rataKelas = jumlahRata(data, jumlah) / jumlah;
    int tinggi = indeksTertinggi(data, jumlah);
    int rendah = indeksTerendah(data, jumlah);

    int jumlahLulus = 0;
    for (int i = 0; i < jumlah; i++) {
        if (data[i].status == "LULUS") jumlahLulus++;
    }

    cout << "Jumlah siswa         : " << jumlah << "\n";
    cout << "Rata-rata kelas      : " << formatDesimal(rataKelas) << "\n";
    cout << "Nilai tertinggi      : " << formatDesimal(data[tinggi].rata)
         << "  (" << data[tinggi].nama << ")\n";
    cout << "Nilai terendah       : " << formatDesimal(data[rendah].rata)
         << "  (" << data[rendah].nama << ")\n";
    cout << "Rekap kelulusan      : " << jumlahLulus << " Lulus, "
         << (jumlah - jumlahLulus) << " Tidak Lulus\n";

    tampilTertinggiPerMapel(data, jumlah);
}

// Menjumlahkan total rata-rata dari n siswa pertama menggunakan perulangan biasa.
double jumlahRataLoop(Siswa data[], int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += data[i].rata;
    }
    return total;
}

// Mencari indeks siswa dengan rata-rata tertinggi menggunakan perulangan biasa.
int indeksTertinggiLoop(Siswa data[], int n) {
    if (n <= 0) return -1;
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (data[i].rata > data[idx].rata) idx = i;
    }
    return idx;
}

// Mencari indeks siswa dengan rata-rata terendah menggunakan perulangan biasa.
int indeksTerendahLoop(Siswa data[], int n) {
    if (n <= 0) return -1;
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (data[i].rata < data[idx].rata) idx = i;
    }
    return idx;
}


// ============================================================================
// BAGIAN 5: ANGGOTA 5 - File I/O & Tabel Output
// ============================================================================

const int W_NO     = 3;
const int W_NIS    = 8;
const int W_NAMA   = 20;
const int W_KELAS  = 6;
const int W_NILAI  = 5;
const int W_RATA   = 6;
const int W_GRD    = 3;
const int W_STATUS = 11;

// Menyimpan seluruh data siswa ke file teks dengan pemisah '|'.
bool simpanFile(Siswa data[], int jumlah, string namaFile) {
    ofstream out(namaFile.c_str());
    if (!out.is_open()) return false;

    for (int i = 0; i < jumlah; i++) {
        out << data[i].nis << "|" << data[i].nama << "|" << data[i].kelas;
        for (int j = 0; j < JUMLAH_MAPEL; j++) {
            out << "|" << formatNilai(data[i].nilai[j]);
        }
        out << "\n";
    }

    bool sukses = !out.fail();
    out.close();
    return sukses;
}

// Memecah satu baris teks berdasarkan pemisah '|' ke dalam array bagian[].
int pecahBaris(string baris, string bagian[], int maks) {
    int n = 0;
    size_t awal = 0;
    while (true) {
        size_t pos = baris.find('|', awal);
        if (pos == string::npos) {
            if (n < maks) bagian[n] = baris.substr(awal);
            n++;
            break;
        }
        if (n < maks) bagian[n] = baris.substr(awal, pos - awal);
        n++;
        awal = pos + 1;
    }
    return n;
}

// Membaca dan memvalidasi data siswa dari file teks ke array data[].
bool bacaFile(Siswa data[], int &jumlah, string namaFile) {
    ifstream in(namaFile.c_str());
    if (!in.is_open()) return false;

    const int KOLOM = 3 + JUMLAH_MAPEL;
    string baris;
    string bagian[KOLOM];
    jumlah = 0;
    int barisDilewati = 0;

    while (getline(in, baris) && jumlah < MAX_SISWA) {
        if (pangkas(baris).empty()) continue;

        if (pecahBaris(baris, bagian, KOLOM) != KOLOM) {
            barisDilewati++;
            continue;
        }

        for (int k = 0; k < KOLOM; k++) {
            bagian[k] = pangkas(bagian[k]);
        }

        if (bagian[0].empty() || bagian[1].empty() || bagian[2].empty() ||
            nisSudahAda(data, jumlah, bagian[0])) {
            barisDilewati++;
            continue;
        }

        bool valid = true;
        for (int j = 3; j < KOLOM; j++) {
            if (!adaAngka(bagian[j]) || bagian[j].length() > 15) {
                valid = false;
                break;
            }
            double v = keDouble(bagian[j]);
            if (v < 0.0 || v > 100.0) {
                valid = false;
                break;
            }
        }
        if (!valid) {
            barisDilewati++;
            continue;
        }

        Siswa s;
        s.nis   = bagian[0];
        s.nama  = bagian[1];
        s.kelas = bagian[2];
        for (int j = 0; j < JUMLAH_MAPEL; j++) {
            s.nilai[j] = keDouble(bagian[3 + j]);
        }
        s.rata   = 0.0;
        s.grade  = ' ';
        s.status = "";

        data[jumlah] = s;
        jumlah++;
    }

    in.close();
    if (barisDilewati > 0) {
        cout << "[i] Catatan: " << barisDilewati
             << " baris tidak valid/duplikat pada file dilewati.\n";
    }
    return true;
}

// Menghasilkan string garis horizontal pembatas tabel.
string buatGarisTabel() {
    int jumlahPemisah = 6 + JUMLAH_MAPEL;
    int total = W_NO + W_NIS + W_NAMA + W_KELAS + (W_NILAI * JUMLAH_MAPEL)
              + W_RATA + W_GRD + W_STATUS + (3 * jumlahPemisah) + 4;
    string garis = "";
    for (int i = 0; i < total; i++) garis += "-";
    return garis + "\n";
}

// Menghasilkan string baris judul kolom tabel nilai siswa.
string buatHeaderTabel() {
    string h = "| " + buatKolomKiri("No", W_NO)
             + " | " + buatKolomKiri("NIS", W_NIS)
             + " | " + buatKolomKiri("Nama", W_NAMA)
             + " | " + buatKolomKiri("Kelas", W_KELAS);
    for (int j = 0; j < JUMLAH_MAPEL; j++) {
        h += " | " + buatKolomKiri(SINGKAT_MAPEL[j], W_NILAI);
    }
    h += " | " + buatKolomKiri("Rata", W_RATA)
       + " | " + buatKolomKiri("Grd", W_GRD)
       + " | " + buatKolomKiri("Status", W_STATUS) + " |\n";
    return h;
}

// Menghasilkan string satu baris data siswa terformat untuk tabel.
string buatBarisTabel(const Siswa &s, int no) {
    string gradeTengah = string(" ") + s.grade + " ";
    string b = "| " + buatKolomKanan(keString(no), W_NO)
             + " | " + buatKolomKiri(potongTeks(s.nis, W_NIS), W_NIS)
             + " | " + buatKolomKiri(potongTeks(s.nama, W_NAMA), W_NAMA)
             + " | " + buatKolomKiri(potongTeks(s.kelas, W_KELAS), W_KELAS);
    for (int j = 0; j < JUMLAH_MAPEL; j++) {
        b += " | " + buatKolomKanan(formatNilai(s.nilai[j]), W_NILAI);
    }
    b += " | " + buatKolomKanan(formatDesimal(s.rata), W_RATA)
       + " | " + buatKolomKiri(gradeTengah, W_GRD)
       + " | " + buatKolomKiri(s.status, W_STATUS) + " |\n";
    return b;
}

// Mencetak garis horizontal tabel ke layar.
void cetakGaris() {
    cout << buatGarisTabel();
}

// Mencetak judul kolom tabel ke layar.
void cetakHeader() {
    cout << buatHeaderTabel();
}

// Mencetak satu baris data siswa ke layar.
void cetakBaris(const Siswa &s, int no) {
    cout << buatBarisTabel(s, no);
}

// Menampilkan seluruh data siswa dalam bentuk tabel ke layar.
void tampilTabel(Siswa data[], int jumlah) {
    cout << "\n--- DATA NILAI AKADEMIK SISWA ---\n";
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return;
    }

    cetakGaris();
    cetakHeader();
    cetakGaris();
    for (int i = 0; i < jumlah; i++) {
        cetakBaris(data[i], i + 1);
    }
    cetakGaris();
    cout << "Total siswa: " << jumlah << "\n";
}


// ============================================================================
// BAGIAN 6: MAULUDDIN (ANGGOTA 1) - Menu Utama & Program Utama
// ============================================================================

// Menampilkan daftar pilihan menu utama dan pengguna aktif ke layar.
void tampilMenu(string userAktif) {
    cout << "\n==============================================\n";
    cout << "   SISTEM PENGOLAHAN NILAI AKADEMIK SISWA SMA\n";
    cout << "   Pengguna aktif: " << userAktif << "\n";
    cout << "==============================================\n";
    cout << "  1. Tambah Data Siswa\n";
    cout << "  2. Tampilkan Semua Data\n";
    cout << "  3. Hitung Nilai (Rata-rata, Grade, Status)\n";
    cout << "  4. Statistik Kelas\n";
    cout << "  5. Simpan ke File (" << NAMA_FILE << ")\n";
    cout << "  6. Fitur Tambahan\n";
    cout << "  0. Keluar\n";
    cout << "----------------------------------------------\n";
    cout << "Pilih menu [0-6]: ";
}

// Menginisialisasi data, menjalankan login, memuat file, dan mengatur alur menu utama program.
int main() {
    Siswa  data[MAX_SISWA];
    int    jumlah = 0;
    double kkm = KKM_DEFAULT;
    double kkmMapel[JUMLAH_MAPEL];
    for (int i = 0; i < JUMLAH_MAPEL; i++) {
        kkmMapel[i] = KKM_DEFAULT;
    }

    bool   adaPerubahan = false;
    string userAktif = "";
    int    pilihan;

    if (!login(userAktif)) {
        cout << "[!] Login gagal. Program berhenti.\n";
        jedaMenu();
        return 0;
    }

    if (bacaFile(data, jumlah, NAMA_FILE)) {
        cout << "[OK] " << jumlah << " data siswa dimuat dari " << NAMA_FILE << ".\n";
    } else {
        cout << "[i] File " << NAMA_FILE << " belum ada, mulai dengan data kosong.\n";
    }
    hitungSemua(data, jumlah, kkm);
    jedaMenu();

    do {
        tampilMenu(userAktif);
        pilihan = bacaInt(0, 6);

        switch (pilihan) {
            case 1:
                if (tambahSiswa(data, jumlah)) {
                    hitungSemua(data, jumlah, kkm);
                    adaPerubahan = true;
                }
                break;
            case 2:
                hitungSemua(data, jumlah, kkm);
                tampilTabel(data, jumlah);
                break;
            case 3:
                hitungSemua(data, jumlah, kkm);
                cout << "[OK] Rata-rata, grade, dan status dihitung (KKM "
                     << formatNilai(kkm) << ").\n";
                tampilTabel(data, jumlah);
                break;
            case 4:
                hitungSemua(data, jumlah, kkm);
                tampilStatistik(data, jumlah);
                break;
            case 5:
                if (simpanFile(data, jumlah, NAMA_FILE)) {
                    cout << "[OK] Data berhasil disimpan ke " << NAMA_FILE << ".\n";
                    adaPerubahan = false;
                } else {
                    cout << "[!] Gagal menyimpan data ke file.\n";
                }
                break;
            case 6:
                menuTambahan(data, jumlah, kkm, kkmMapel, adaPerubahan);
                break;
            case 0:
                if (adaPerubahan) {
                    cout << "Ada perubahan belum disimpan. Simpan sekarang? (1=Ya, 0=Tidak): ";
                    if (bacaInt(0, 1) == 1) {
                        if (simpanFile(data, jumlah, NAMA_FILE)) {
                            cout << "[OK] Data berhasil disimpan ke " << NAMA_FILE << ".\n";
                        } else {
                            cout << "[!] Gagal menyimpan data ke file.\n";
                        }
                    }
                }
                cout << "Program selesai. Terima kasih!\n";
                break;
        }
        if (pilihan >= 1 && pilihan <= 5) jedaMenu();
    } while (pilihan != 0);

    return 0;
}


// ============================================================================
// Fitur tambahan dari Reza (Bagian Tambahan di Luar MVP)
// ============================================================================

// --- Fitur tambahan dari Reza: Login Admin / Guru (Bagian 1 - Mauluddin) ---

const string USERNAME_ADMIN = "admin";
const string PASSWORD_ADMIN = "admin123";
const string USERNAME_GURU  = "guru";
const string PASSWORD_GURU  = "guru123";
const int    MAKS_PERCOBAAN = 3;

// Memverifikasi username dan password admin/guru dengan batas maksimal 3 percobaan.
bool login(string &userAktif) {
    cout << "==============================================\n";
    cout << "             LOGIN ADMIN / GURU               \n";
    cout << "==============================================\n";
    for (int sisa = MAKS_PERCOBAAN; sisa > 0; sisa--) {
        string user = bacaString("Username : ");
        if (user == "") return false;
        string pass = bacaString("Password : ");
        if (pass == "") return false;

        if ((user == USERNAME_ADMIN && pass == PASSWORD_ADMIN) ||
            (user == USERNAME_GURU  && pass == PASSWORD_GURU)) {
            userAktif = user;
            cout << "[OK] Login berhasil! Selamat datang, " << userAktif << ".\n";
            return true;
        }
        cout << "[!] Username atau password salah. Sisa percobaan: "
             << (sisa - 1) << "\n";
    }
    return false;
}

// --- Fitur tambahan dari Reza: Edit & Hapus Data Siswa (Bagian 2 - Dhani) ---

// Mengubah nama, kelas, dan nilai siswa yang dicari berdasarkan NIS.
bool editSiswa(Siswa data[], int jumlah) {
    cout << "\n--- EDIT DATA SISWA ---\n";
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return false;
    }

    string cariNIS = bacaString("NIS yang diedit  : ");
    if (cariNIS == "") return false;

    for (int i = 0; i < jumlah; i++) {
        if (data[i].nis == cariNIS) {
            cout << "Data ditemukan: " << data[i].nama
                 << " (Kelas " << data[i].kelas << ").\n";
            cout << "Masukkan data baru:\n";

            string namaBaru  = bacaString("Nama             : ");
            if (namaBaru == "") return false;
            string kelasBaru = bacaString("Kelas            : ");
            if (kelasBaru == "") return false;

            data[i].nama  = namaBaru;
            data[i].kelas = kelasBaru;
            for (int j = 0; j < JUMLAH_MAPEL; j++) {
                cout << "Nilai " << NAMA_MAPEL[j] << " (0-100): ";
                data[i].nilai[j] = bacaDouble(0, 100);
            }
            cout << "[OK] Data siswa berhasil diperbarui.\n";
            return true;
        }
    }

    cout << "[!] NIS tidak ditemukan.\n";
    return false;
}

// Menghapus data siswa berdasarkan NIS setelah konfirmasi dan menggeser elemen array.
bool hapusSiswa(Siswa data[], int &jumlah) {
    cout << "\n--- HAPUS DATA SISWA ---\n";
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return false;
    }

    string cariNIS = bacaString("NIS yang dihapus : ");
    if (cariNIS == "") return false;

    for (int i = 0; i < jumlah; i++) {
        if (data[i].nis == cariNIS) {
            cout << "Data ditemukan: " << data[i].nama
                 << " (Kelas " << data[i].kelas << ").\n";
            cout << "Yakin ingin menghapus data ini? (1=Ya, 0=Batal): ";
            if (bacaInt(0, 1) == 0) {
                cout << "[i] Penghapusan dibatalkan.\n";
                return false;
            }

            for (int j = i; j < jumlah - 1; j++) {
                data[j] = data[j + 1];
            }
            jumlah--;
            cout << "[OK] Data siswa berhasil dihapus.\n";
            return true;
        }
    }

    cout << "[!] NIS tidak ditemukan.\n";
    return false;
}

// --- Fitur tambahan dari Reza: Daftar Remedial per Mapel (Bagian 3 - Cheya) ---

// Menampilkan daftar siswa beserta mata pelajaran yang nilainya di bawah KKM mapel.
void tampilRemedial(Siswa data[], int jumlah, double kkmMapel[]) {
    cout << "\n--- DAFTAR REMEDIAL (PER MAPEL) ---\n";
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return;
    }

    int total = 0;
    for (int i = 0; i < jumlah; i++) {
        string daftar = "";
        int banyak = 0;
        for (int j = 0; j < JUMLAH_MAPEL; j++) {
            if (data[i].nilai[j] < kkmMapel[j]) {
                if (banyak > 0) daftar += ", ";
                daftar += NAMA_MAPEL[j] + " (" + formatNilai(data[i].nilai[j])
                        + " < KKM " + formatNilai(kkmMapel[j]) + ")";
                banyak++;
            }
        }
        if (banyak > 0) {
            cout << "- " << data[i].nama << " [" << data[i].nis << "]: "
                 << daftar << "\n";
            total++;
        }
    }

    if (total == 0) {
        cout << "[OK] Tidak ada siswa yang perlu remedial.\n";
    } else {
        cout << "Total siswa perlu remedial: " << total << " siswa\n";
    }
}

// --- Fitur tambahan dari Reza: Tertinggi per Mapel & Ranking (Bagian 4 - Sabah) ---

// Mencari indeks siswa dengan nilai tertinggi pada satu mata pelajaran secara rekursif.
int indeksTertinggiMapel(Siswa data[], int n, int mapel) {
    if (n <= 0) return -1;
    if (n == 1) return 0;
    int idx = indeksTertinggiMapel(data, n - 1, mapel);
    if (data[n - 1].nilai[mapel] > data[idx].nilai[mapel]) return n - 1;
    return idx;
}

// Menampilkan peraih nilai tertinggi untuk setiap mata pelajaran.
void tampilTertinggiPerMapel(Siswa data[], int jumlah) {
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return;
    }

    cout << "\n--- NILAI TERTINGGI PER MAPEL ---\n";
    for (int m = 0; m < JUMLAH_MAPEL; m++) {
        int idx = indeksTertinggiMapel(data, jumlah, m);
        cout << "  ";
        cetakKolom(NAMA_MAPEL[m], 18);
        cout << ": " << formatNilai(data[idx].nilai[m])
             << "  (" << data[idx].nama << ")\n";
    }
}

// Mengurutkan dan menampilkan peringkat siswa berdasarkan rata-rata tertinggi ke terendah.
void tampilRanking(Siswa data[], int jumlah) {
    cout << "\n--- RANKING SISWA ---\n";
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return;
    }

    Siswa salinan[MAX_SISWA];
    for (int i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - 1 - i; j++) {
            if (salinan[j].rata < salinan[j + 1].rata) {
                Siswa temp = salinan[j];
                salinan[j] = salinan[j + 1];
                salinan[j + 1] = temp;
            }
        }
    }

    cout << "-----------------------------------------------------\n";
    cetakKolom("Rank", 6);
    cetakKolom("NIS", 10);
    cetakKolom("Nama", 22);
    cetakKolom("Rata", 8);
    cout << "Grade\n";
    cout << "-----------------------------------------------------\n";

    for (int i = 0; i < jumlah; i++) {
        cetakKolom(keString(i + 1), 6);
        cetakKolom(potongTeks(salinan[i].nis, 8), 10);
        cetakKolom(potongTeks(salinan[i].nama, 20), 22);
        cetakKolom(formatDesimal(salinan[i].rata), 8);
        cout << "  " << salinan[i].grade << "\n";
    }
    cout << "-----------------------------------------------------\n";
}

// --- Fitur tambahan dari Reza: Pencarian Siswa (Bagian 5 - Anggota 5) ---

// Mencari dan menampilkan siswa berdasarkan potongan nama atau NIS tanpa membedakan huruf besar/kecil.
void cariSiswa(Siswa data[], int jumlah) {
    cout << "\n--- CARI SISWA ---\n";
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa.\n";
        return;
    }

    string kata = keKecil(bacaString("Nama / NIS yang dicari : "));
    if (kata == "") return;

    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        bool cocokNama = (keKecil(data[i].nama).find(kata) != string::npos);
        bool cocokNIS  = (keKecil(data[i].nis).find(kata) != string::npos);
        if (cocokNama || cocokNIS) {
            if (ketemu == 0) {
                cetakGaris();
                cetakHeader();
                cetakGaris();
            }
            cetakBaris(data[i], i + 1);
            ketemu++;
        }
    }

    if (ketemu == 0) {
        cout << "[!] Tidak ditemukan siswa yang cocok dengan \"" << kata << "\".\n";
    } else {
        cetakGaris();
        cout << "Ditemukan: " << ketemu << " siswa\n";
    }
}

// --- Fitur tambahan dari Reza: Ekspor Laporan Bertanggal (Bagian 5 - Anggota 5) ---

const string NAMA_LAPORAN = "laporan_nilai.txt";

// Mengambil tanggal dan waktu sistem saat ini dalam format "DD-MM-YYYY HH:MM:SS".
string dapatkanTanggalWaktu() {
    time_t sekarang = time(0);
    tm *waktu = localtime(&sekarang);
    if (waktu == 0) return "-";

    string tgl = (waktu->tm_mday < 10 ? "0" : "") + keString(waktu->tm_mday) + "-"
               + (waktu->tm_mon + 1 < 10 ? "0" : "") + keString(waktu->tm_mon + 1) + "-"
               + keString(waktu->tm_year + 1900);
    string jam = (waktu->tm_hour < 10 ? "0" : "") + keString(waktu->tm_hour) + ":"
               + (waktu->tm_min < 10 ? "0" : "") + keString(waktu->tm_min) + ":"
               + (waktu->tm_sec < 10 ? "0" : "") + keString(waktu->tm_sec);
    return tgl + " " + jam;
}

// Mengekspor tabel nilai, ringkasan statistik kelas, dan daftar remedial ke file laporan teks.
bool eksporLaporan(Siswa data[], int jumlah, double kkm,
                   double kkmMapel[], string namaFile) {
    if (jumlah <= 0) {
        cout << "[!] Belum ada data siswa untuk diekspor.\n";
        return false;
    }

    ofstream out(namaFile.c_str());
    if (!out.is_open()) return false;

    out << "=================================================================\n";
    out << "          LAPORAN HASIL PENGOLAHAN NILAI AKADEMIK SISWA          \n";
    out << "=================================================================\n";
    out << "Tanggal cetak : " << dapatkanTanggalWaktu() << "\n";
    out << "KKM Umum      : " << formatNilai(kkm) << "\n";
    out << "Jumlah Siswa  : " << jumlah << "\n\n";

    out << buatGarisTabel();
    out << buatHeaderTabel();
    out << buatGarisTabel();
    for (int i = 0; i < jumlah; i++) {
        out << buatBarisTabel(data[i], i + 1);
    }
    out << buatGarisTabel();

    double rataKelas = jumlahRata(data, jumlah) / jumlah;
    int tinggi = indeksTertinggi(data, jumlah);
    int rendah = indeksTerendah(data, jumlah);
    int lulus = 0;
    for (int i = 0; i < jumlah; i++) {
        if (data[i].status == "LULUS") lulus++;
    }

    out << "\n--- RINGKASAN STATISTIK ---\n";
    out << "Rata-rata kelas : " << formatDesimal(rataKelas) << "\n";
    out << "Nilai tertinggi : " << formatDesimal(data[tinggi].rata)
        << " (" << data[tinggi].nama << ")\n";
    out << "Nilai terendah  : " << formatDesimal(data[rendah].rata)
        << " (" << data[rendah].nama << ")\n";
    out << "Kelulusan       : " << lulus << " Lulus, "
        << (jumlah - lulus) << " Tidak Lulus\n";

    out << "\n--- DAFTAR REMEDIAL ---\n";
    int totalRem = 0;
    for (int i = 0; i < jumlah; i++) {
        string daftar = "";
        int banyak = 0;
        for (int j = 0; j < JUMLAH_MAPEL; j++) {
            if (data[i].nilai[j] < kkmMapel[j]) {
                if (banyak > 0) daftar += ", ";
                daftar += NAMA_MAPEL[j] + " (" + formatNilai(data[i].nilai[j])
                        + " < KKM " + formatNilai(kkmMapel[j]) + ")";
                banyak++;
            }
        }
        if (banyak > 0) {
            out << "- " << data[i].nama << " [" << data[i].nis << "]: "
                << daftar << "\n";
            totalRem++;
        }
    }
    if (totalRem == 0) {
        out << "Tidak ada siswa yang perlu remedial.\n";
    }

    bool sukses = !out.fail();
    out.close();
    return sukses;
}

// --- Fitur tambahan dari Reza: Submenu Fitur Tambahan (Bagian 1 - Mauluddin) ---

// Menampilkan daftar opsi submenu Fitur Tambahan ke layar.
void tampilMenuTambahan() {
    cout << "\n--- FITUR TAMBAHAN ---\n";
    cout << "  1. Edit Data Siswa\n";
    cout << "  2. Hapus Data Siswa\n";
    cout << "  3. Cari Siswa (Nama / NIS)\n";
    cout << "  4. Nilai Tertinggi per Mapel\n";
    cout << "  5. Ranking Siswa\n";
    cout << "  6. Atur KKM Umum (Status Lulus)\n";
    cout << "  7. Atur KKM per Mapel\n";
    cout << "  8. Daftar Remedial\n";
    cout << "  9. Ekspor Laporan Lengkap (" << NAMA_LAPORAN << ")\n";
    cout << "  0. Kembali ke Menu Utama\n";
    cout << "Pilih [0-9]: ";
}

// Menjalankan perulangan submenu Fitur Tambahan hingga pengguna memilih 0.
void menuTambahan(Siswa data[], int &jumlah, double &kkm,
                  double kkmMapel[], bool &adaPerubahan) {
    int pilih;
    do {
        tampilMenuTambahan();
        pilih = bacaInt(0, 9);

        switch (pilih) {
            case 1:
                if (editSiswa(data, jumlah)) {
                    hitungSemua(data, jumlah, kkm);
                    adaPerubahan = true;
                }
                break;
            case 2:
                if (hapusSiswa(data, jumlah)) {
                    adaPerubahan = true;
                }
                break;
            case 3:
                hitungSemua(data, jumlah, kkm);
                cariSiswa(data, jumlah);
                break;
            case 4:
                hitungSemua(data, jumlah, kkm);
                tampilTertinggiPerMapel(data, jumlah);
                break;
            case 5:
                hitungSemua(data, jumlah, kkm);
                tampilRanking(data, jumlah);
                break;
            case 6:
                cout << "KKM umum saat ini " << formatNilai(kkm)
                     << ". Masukkan KKM baru (0-100): ";
                kkm = bacaDouble(0, 100);
                hitungSemua(data, jumlah, kkm);
                cout << "[OK] KKM umum diubah menjadi " << formatNilai(kkm) << ".\n";
                break;
            case 7:
                for (int i = 0; i < JUMLAH_MAPEL; i++) {
                    cout << "KKM " << NAMA_MAPEL[i] << " (sekarang "
                         << formatNilai(kkmMapel[i]) << ", 0-100): ";
                    kkmMapel[i] = bacaDouble(0, 100);
                }
                cout << "[OK] KKM per mapel diperbarui.\n";
                break;
            case 8:
                tampilRemedial(data, jumlah, kkmMapel);
                break;
            case 9:
                hitungSemua(data, jumlah, kkm);
                if (eksporLaporan(data, jumlah, kkm, kkmMapel, NAMA_LAPORAN)) {
                    cout << "[OK] Laporan berhasil diekspor ke " << NAMA_LAPORAN << "\n";
                } else if (jumlah > 0) {
                    cout << "[!] Gagal mengekspor laporan.\n";
                }
                break;
        }
        if (pilih != 0) jedaMenu();
    } while (pilih != 0);
}
