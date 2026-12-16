# Dokumentasi Lengkap Kode: `Tugas_Jadi_kel8.cpp`

Dokumentasi teknis lengkap untuk program **Sistem Pengolahan Nilai Akademik Siswa SMA (C++)** milik **Kelompok 8**. Dokumen ini disusun menyerupai `README.md`, namun berisi salinan lengkap setiap fungsi dalam `Tugas_Jadi_kel8.cpp`, penjelasan detail cara kerja masing-masing fungsi, serta **seluruh catatan teknis dan komentar yang sebelumnya berada di dalam file `.cpp`** (setelah file `.cpp` diringkas agar hanya menyisakan penanda pemilik bagian dan deskripsi singkat per fungsi).

---

## Daftar Isi

1. [Gambaran Umum & Susunan Kode](#1-gambaran-umum--susunan-kode)
2. [Library yang Digunakan & Batasan Proyek](#2-library-yang-digunakan--batasan-proyek)
3. [Konstanta Global & `struct Siswa`](#3-konstanta-global--struct-siswa)
4. [Bagian 1: Mauluddin (Anggota 1) — Validasi Input & Utilitas Tampilan](#4-bagian-1-mauluddin-anggota-1--validasi-input--utilitas-tampilan)
5. [Bagian 2: Dhani (Anggota 2) — Input Data Siswa](#5-bagian-2-dhani-anggota-2--input-data-siswa)
6. [Bagian 3: Cheya (Anggota 3) — Perhitungan Nilai](#6-bagian-3-cheya-anggota-3--perhitungan-nilai)
7. [Bagian 4: Sabah (Anggota 4) — Statistik Kelas](#7-bagian-4-sabah-anggota-4--statistik-kelas)
8. [Bagian 5: Anggota 5 — File I/O & Tabel Output](#8-bagian-5-anggota-5--file-io--tabel-output)
9. [Bagian 6: Mauluddin (Anggota 1) — Menu Utama & Program Utama (`main`)](#9-bagian-6-mauluddin-anggota-1--menu-utama--program-utama-main)
10. [Bagian Akhir: Fitur Tambahan dari Reza (Di Luar MVP)](#10-bagian-akhir-fitur-tambahan-dari-reza-di-luar-mvp)

---

## 1. Gambaran Umum & Susunan Kode

> **Arsip Komentar Header `Tugas_Jadi_kel8.cpp` yang Dipindahkan:**
> - **Deskripsi:** Program konsol terpadu untuk mengelola data & nilai siswa SMA, menghitung rata-rata (pointer), grade, status lulus (KKM), menampilkan statistik kelas (rekursif) & ranking, serta menyimpan/membaca data ke/dari file.
> - **Susunan Kode Teratur Mengikuti SRS (Bagian 2 – Bagian 9):**
>   - **Library, Konstanta, Struct & Prototipe:** SRS Bagian 2, 3, & 7.
>   - **Modul MVP (SRS Bagian 4, 5, 7, & 8.1):**
>     1. **Bagian 1 (Mauluddin):** Validasi input & utilitas tabel (`validasi.h`).
>     2. **Bagian 2 (Dhani):** Input data siswa & cek NIS unik (`input.h`).
>     3. **Bagian 3 (Cheya):** Perhitungan nilai pointer, grade, status (`hitung.h`).
>     4. **Bagian 4 (Sabah):** Statistik rekursif + cadangan loop FR-17 (`statistik.h`).
>     5. **Bagian 5 (Anggota 5):** File I/O `data_siswa.txt` & tabel manual (`fileio.h`).
>     6. **Bagian 6 (Mauluddin):** Menu utama & fungsi `main()` (SRS 4.1 & 5.1).
>   - **Bagian Akhir (Di Luar MVP — SRS Bagian 8.2 & 9):**
>     - **Fitur tambahan dari Reza:** Login, Edit/Hapus, Remedial, Tertinggi per Mapel, Ranking, Cari Siswa, Ekspor Laporan `<ctime>`, & Submenu.

---

## 2. Library yang Digunakan & Batasan Proyek

```cpp
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>

using namespace std;
```

> **Arsip Komentar Library `Tugas_Jadi_kel8.cpp` yang Dipindahkan (SRS Bagian 2.1 & 2.2):**
> - `<iostream>`: `cin`, `cout`, `getline`, `cin.get`.
> - `<string>`: `string`, `substr`, `find`, `length`.
> - `<fstream>`: `ifstream`, `ofstream` (baca/tulis `data_siswa.txt` & laporan).
> - `<ctime>`: `time`, `localtime` (tanggal cetak laporan pada fitur tambahan).
> - **Library Terlarang (tidak dipakai sesuai aturan proyek):** `<iomanip>`, `<algorithm>`, `<vector>`, `<cctype>`, `<cstdlib>`, `<limits>`, maupun `<sstream>`.

---

## 3. Konstanta Global & `struct Siswa`

```cpp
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
```

### Penjelasan Detail & Komentar yang Dipindahkan
- **Konstanta Utama (SRS Bagian 3.2 – 3.4 & `Cheya Bagian 3.cpp`):**
  - `JUMLAH_MAPEL = 5`: Menentukan jumlah mata pelajaran tetap (`Matematika`, `Bahasa Indonesia`, `Bahasa Inggris`, `IPA`, `IPS`) beserta singkatannya untuk header tabel (`MTK`, `BIN`, `BIG`, `IPA`, `IPS`).
  - `MAX_SISWA = 100`: Kapasitas maksimal array `Siswa` karena `<vector>` tidak diizinkan.
  - `KKM_DEFAULT = 75.0`: Batas ketuntasan minimal awal.
  - `NAMA_FILE = "data_siswa.txt"`: Nama file penyimpanan permanen data siswa.
- **Catatan Perbaikan `struct Siswa` (`[PERBAIKAN DARI BAGIAN 2 - DHANI]`):**
  - Di `Dhani bagian 2.cpp` awal, `struct Siswa` hanya memiliki 3 mapel bertipe `float` (`nilaiMtk`, `nilaiIndo`, `nilaiInggris`) dan belum memiliki `rata`, `grade`, `status`.
  - Diselaraskan dengan SRS 3.4 & `Cheya Bagian 3.cpp` menjadi array `nilai[5]` bertipe `double` agar kompatibel dengan modul perhitungan, statistik, dan file.
- **Komentar Field `struct Siswa` yang Dipindahkan:**
  - `nis`: Nomor Induk Siswa (unik).
  - `nama`: Nama lengkap siswa.
  - `kelas`: Kelas siswa (mis. `X-1`).
  - `nilai[JUMLAH_MAPEL]`: Array nilai 5 mapel (materi **WAJIB**).
  - `rata`: Rata-rata nilai (diisi Bagian 3).
  - `grade`: `A` / `B` / `C` / `D` / `E` (diisi Bagian 3).
  - `status`: `"LULUS"` atau `"TIDAK LULUS"` (diisi Bagian 3).

---

## 4. Bagian 1: Mauluddin (Anggota 1) — Validasi Input & Utilitas Tampilan

> **Arsip Catatan Sintesis & Penyesuaian Bagian 1 (`Tugas_Jadi_kel8.cpp`):**
> 1. `Mauluddin bagian 1.cpp` sebelumnya berisi `inputTeks()`, `inputAngka()`, `login()`, dan `main()` awal.
> 2. Sesuai kontrak SRS Bagian 7 untuk Anggota 1 (`validasi.h`), disediakan `bacaInt()`, `bacaDouble()`, `bacaString()`, `cetakKolom()`, `formatDesimal()`, dan `keKecil()` dengan implementasi aman tanpa `<cstdlib>`/`<cctype>`/`<limits>`/`<iomanip>` (juga mengacu pada sintesis Cheya).
> 3. Larangan karakter pemisah pada `bacaString()` diubah dari `';'` menjadi `'|'` agar sesuai format `data_siswa.txt` pada SRS 4.6, serta dilengkapi `pangkas()` untuk membersihkan spasi berlebih di awal/akhir input.

---

### 4.1 `bacaInt`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `[PENYEMPURNAAN DARI inputAngka() MILIK MAULUDDIN]`
  - Komentar baris pada `if (!getline(cin, s))`: `// EOF guard agar tidak loop tak berujung`
- **Penjelasan Detail:**
  - Membaca input satu baris penuh memakai `getline(cin, s)` sehingga program tidak pernah mengalami buffer nyangkut atau crash jika pengguna mengetik huruf.
  - Jika stream input berakhir (`EOF`), langsung mengembalikan `minVal` agar tidak terjebak infinite loop.
  - Memangkas spasi di awal/akhir (`pangkas`), memastikan isi hanya digit (`adaAngka` tanpa titik `'.'`), panjang maksimal 9 digit (mencegah integer overflow pada `int`), lalu mengonversi dengan `keInt(s)` dan memverifikasi rentang `[minVal, maxVal]`.

---

### 4.2 `bacaDouble`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `[TAMBAHAN SESUAI SRS 7]` — Membaca bilangan desimal dalam rentang `[minVal, maxVal]` (untuk nilai & KKM).
- **Penjelasan Detail:**
  - Sama aman dengan `bacaInt`, namun mengizinkan satu titik desimal (`adaAngka` memeriksa maksimal 1 titik `.`).
  - Membatasi panjang teks maksimal 15 karakter, mengonversi memakai `keDouble(s)` tanpa `stod`/`atof`, lalu memeriksa apakah `minVal <= x <= maxVal`.

---

### 4.3 `bacaString`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `[PENYEMPURNAAN DARI inputTeks() MILIK MAULUDDIN]` — Membaca teks non-kosong dan bebas karakter `'|'` (pemisah record di file).
- **Penjelasan Detail:**
  - Menampilkan `prompt`, membaca baris dengan `getline`, lalu membersihkan spasi tepi dengan `pangkas`.
  - Menolak input kosong (atau hanya spasi) dan menolak karakter `'|'` karena `'|'` dipakai sebagai delimiter kolom di `data_siswa.txt` (SRS 4.6).

---

### 4.4 `cetakKolom`
```cpp
// Mencetak teks rata kiri dengan lebar kolom tetap ke layar.
void cetakKolom(string teks, int lebar) {
    cout << buatKolomKiri(teks, lebar);
}
```
- **Komentar yang Dipindahkan:**
  - Pengganti `setw` dari `<iomanip>` sesuai SRS 2.3 & SRS 7.
- **Penjelasan Detail:**
  - Memanggil `buatKolomKiri(teks, lebar)` untuk mendapatkan string dengan tambahan spasi di sebelah kanan hingga mencapai panjang `lebar`, lalu mencetaknya ke `cout`.

---

### 4.5 `formatDesimal`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - Pengganti `setprecision(2)` dari `<iomanip>` sesuai SRS 2.3 & SRS 7.
- **Penjelasan Detail:**
  - Menangani angka negatif dengan flag `negatif`, lalu mengalikan nilai absolut dengan `100.0`, menambah `0.5 + 1e-9` untuk pembulatan ke 2 desimal (sekaligus mengompensasi galat presisi floating-point biner seperti `79.999999999`).
  - Memisahkan bagian bulat (`total / 100`) dan 2 digit desimal (`total % 100`), serta menambahkan `'0'` di depan jika bagian desimal `< 10` (misal `80.05`).

---

### 4.6 `keKecil`
```cpp
// Mengubah seluruh karakter huruf kapital dalam string menjadi huruf kecil.
string keKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) s[i] = hurufKecil(s[i]);
    return s;
}
```
- **Komentar yang Dipindahkan:**
  - Pengganti `tolower` string tanpa `<cctype>` (SRS 2.4 & SRS 7) untuk pencarian *case-insensitive*.
- **Penjelasan Detail:**
  - Melakukan iterasi tiap indeks karakter dari `0` sampai `s.length() - 1` dan mengonversi tiap huruf via `hurufKecil()`.

---

### 4.7 `keString`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `(pengganti to_string agar portabel)`
  - Komentar baris pada `long long val = x;`: `// pakai long long agar aman dari overflow nilai ekstrem` (misalnya `INT_MIN` jika dinegasikan).
- **Penjelasan Detail:**
  - Mengubah bilangan bulat `x` menjadi `string` digit per digit menggunakan modulo `10` dan pembagian `10`, lalu menyusun digit dari belakang ke depan.

---

### 4.8 `keInt`
```cpp
// Mengubah string berisi digit bulat tak-negatif menjadi int.
int keInt(string s) {
    int hasil = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}
```
- **Penjelasan Detail:**
  - Mengakumulasikan nilai numerik dari karakter `'0'`–`'9'` dengan skema Horner (`hasil = hasil * 10 + (s[i] - '0')`). Dipanggil setelah `adaAngka(s)` memastikan seluruh isi `s` adalah digit valid tanpa titik.

---

### 4.9 `keDouble`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `(pengganti stod)`
- **Penjelasan Detail:**
  - Membaca string karakter demi karakter: sebelum menemukan `'.'`, angka dikalikan `10.0`; setelah menemukan `'.'`, tiap digit dikalikan bobot `pecahan` (`0.1`, `0.01`, `0.001`, ...).

---

### 4.10 `pangkas`
```cpp
// Menghapus spasi, tab, dan '\r' di awal serta akhir string.
string pangkas(string s) {
    int awal = 0;
    int akhir = (int)s.length() - 1;
    while (awal <= akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) awal++;
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) akhir--;
    if (awal > akhir) return "";
    return s.substr(awal, akhir - awal + 1);
}
```
- **Penjelasan Detail:**
  - Menggunakan dua penunjuk indeks (`awal` dan `akhir`) untuk melewati whitespace (`' '`, `'\t'`, dan `'\r'` dari format CRLF Windows pada file teks). Jika seluruh string berupa whitespace (`awal > akhir`), mengembalikan `""`; jika tidak, mengambil substring bersih.

---

### 4.11 `adaAngka`
```cpp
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
```
- **Penjelasan Detail:**
  - Menghitung jumlah karakter digit dan titik `'.'`. Langsung mengembalikan `false` jika ditemukan huruf, tanda minus, spasi di tengah, atau simbol lainnya. Memastikan minimal ada 1 digit (`digit > 0`, menolak string `"."` saja) dan maksimal 1 titik desimal (`titik <= 1`).

---

### 4.12 `buatKolomKiri`
```cpp
// Menghasilkan string rata kiri dengan lebar kolom tetap.
string buatKolomKiri(string teks, int lebar) {
    string hasil = teks;
    for (int i = (int)teks.length(); i < lebar; i++) hasil += " ";
    return hasil;
}
```
- **Komentar yang Dipindahkan:**
  - `[TAMBAHAN UTILITAS PENGATURAN KOLOM TABEL (PENGGANTI <iomanip>)]` — Menghasilkan string rata kiri dengan lebar tetap (dipakai layar & ekspor file).
- **Penjelasan Detail:**
  - Menambahkan karakter spasi di belakang `teks` hingga panjang total mencapai `lebar`. Jika `teks.length() >= lebar`, teks dikembalikan apa adanya.

---

### 4.13 `buatKolomKanan`
```cpp
// Menghasilkan string rata kanan dengan lebar kolom tetap.
string buatKolomKanan(string teks, int lebar) {
    string hasil = "";
    for (int i = (int)teks.length(); i < lebar; i++) hasil += " ";
    hasil += teks;
    return hasil;
}
```
- **Penjelasan Detail:**
  - Menambahkan spasi pengisi di depan `teks` sehingga angka (seperti nomor urut, nilai mapel, dan rata-rata) tampil sejajar rata kanan.

---

### 4.14 `cetakKolomKanan`
```cpp
// Mencetak teks rata kanan dengan lebar kolom tetap ke layar.
void cetakKolomKanan(string teks, int lebar) {
    cout << buatKolomKanan(teks, lebar);
}
```
- **Penjelasan Detail:**
  - Fungsi pembungkus (*wrapper*) yang langsung mencetak hasil `buatKolomKanan(teks, lebar)` ke `cout`.

---

### 4.15 `potongTeks`
```cpp
// Memotong teks yang melebihi lebar kolom dengan akhiran titik.
string potongTeks(string teks, int lebar) {
    if (lebar <= 0) return "";
    if ((int)teks.length() <= lebar) return teks;
    if (lebar == 1) return teks.substr(0, 1);
    return teks.substr(0, lebar - 1) + ".";
}
```
- **Penjelasan Detail:**
  - Mencegah kolom tabel bergeser ketika nama, NIS, atau kelas terlalu panjang. Jika panjang `teks` melebihi `lebar`, teks dipotong menjadi `lebar - 1` karakter lalu diberi akhiran `'.'`.

---

### 4.16 `formatNilai`
```cpp
// Memformat angka: tampil tanpa desimal jika bulat, atau 2 desimal jika pecahan.
string formatNilai(double x) {
    if (x >= 0 && x <= 1000000 && x == (double)(int)x) return keString((int)x);
    return formatDesimal(x);
}
```
- **Penjelasan Detail:**
  - Jika `x` adalah bilangan bulat dalam rentang aman (`0..1000000`), ditampilkan ringkas tanpa `.00` (misal `80`, dipakai di kolom nilai tabel dan penyimpanan `data_siswa.txt`). Jika berupa pecahan (misal `85.5`), diformat menjadi 2 desimal (`85.50`).

---

### 4.17 `hurufKecil`
```cpp
// Mengubah satu karakter huruf kapital menjadi huruf kecil.
char hurufKecil(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}
```
- **Komentar yang Dipindahkan:**
  - `(pengganti tolower tanpa <cctype>)` — Mengacu pada SRS Bagian 2.4.
- **Penjelasan Detail:**
  - Memanfaatkan selisih kode ASCII antara huruf besar `'A'..'Z'` (65–90) dan huruf kecil `'a'..'z'` (97–122) yaitu `+ 32`. Karakter selain huruf kapital dikembalikan tanpa perubahan.

---

### 4.18 `jedaMenu`
```cpp
// Menjeda layar hingga pengguna menekan Enter sebelum kembali ke menu.
void jedaMenu() {
    if (!cin) return;
    cout << "\nTekan [Spasi] + [Enter] (atau [Enter]) untuk melanjutkan...";
    char ch;
    while (cin.get(ch)) {
        if (ch == '\n') break;
    }
}
```
- **Komentar yang Dipindahkan:**
  - `[TAMBAHAN BAGIAN 1 - MAULUDDIN]` — Menahan tampilan setelah aksi selesai atau terjadi error agar pesan terbaca sebelum kembali ke menu. Menggunakan `cin.get()` (tanpa `system("pause")` dari `<cstdlib>` maupun `<conio.h>`) dan membersihkan hingga `'\n'` agar aman jika user menekan `[Spasi] + [Enter]` maupun langsung `[Enter]`.
- **Penjelasan Detail:**
  - Memeriksa kondisi stream `if (!cin) return;` agar tidak hang saat input EOF, lalu membaca karakter demi karakter sampai menemukan newline `'\n'`.

---

## 5. Bagian 2: Dhani (Anggota 2) — Input Data Siswa

> **Arsip Catatan Sintesis & Perbaikan dari `"Dhani bagian 2.cpp"` (`Tugas_Jadi_kel8.cpp`):**
> 1. Menghapus `#include <limits>` dan `cin.ignore(numeric_limits...)` karena `<limits>` dilarang oleh aturan SRS Bagian 2.2. Input kini memakai `bacaString()` dan `bacaDouble()` dari Bagian 1 agar aman dari crash.
> 2. Mengubah `inputSiswa()` menjadi `tambahSiswa(Siswa data[], int &jumlah)` sesuai kontrak SRS Bagian 7, dengan tambahan:
>    - pengecekan duplikasi NIS lewat `nisSudahAda()` (FR-07),
>    - validasi rentang nilai `0..100` untuk seluruh 5 mapel (FR-08),
>    - penolakan jika array mencapai `MAX_SISWA` (FR-09).
> 3. Pada `editSiswa()` dan `hapusSiswa()`, ditambahkan pengecekan jika data masih kosong (`jumlah == 0`) agar tidak langsung meminta input NIS, serta konfirmasi penghapusan pada `hapusSiswa()`.
> 4. Fungsi `tampilSiswa()` sederhana & `main()` contoh dari Dhani dihapus karena tampilan tabel ditangani Bagian 5 dan `main()` oleh Bagian 1/6.
> 5. Fitur P2 di luar MVP (`editSiswa` & `hapusSiswa`) dipindahkan ke bagian akhir file (*Fitur tambahan dari Reza*).

---

### 5.1 `tambahSiswa`
```cpp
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
```
- **Penjelasan Detail:**
  - Mengecek kapasitas `jumlah >= MAX_SISWA` (FR-09).
  - Meminta NIS lewat `bacaString` dan menolak jika sudah ada di `data[]` lewat `nisSudahAda` (FR-07).
  - Meminta `nama`, `kelas`, dan ke-5 nilai mapel dalam rentang `0..100` lewat `bacaDouble(0, 100)` (FR-06 & FR-08).
  - Menginisialisasi `rata = 0.0`, `grade = ' '`, `status = ""`, menyimpannya di `data[jumlah]`, lalu menaikkan `jumlah` dan mengembalikan `true`.

---

### 5.2 `nisSudahAda`
```cpp
// Mengecek apakah NIS sudah terdaftar di dalam array data[].
bool nisSudahAda(Siswa data[], int jumlah, string nis) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].nis == nis) return true;
    }
    return false;
}
```
- **Penjelasan Detail:**
  - Melakukan pencarian linear dari indeks `0` hingga `jumlah - 1` untuk memastikan keunikan NIS (dipakai oleh `tambahSiswa()` dan `bacaFile()`).

---

## 6. Bagian 3: Cheya (Anggota 3) — Perhitungan Nilai

> **Arsip Catatan Sintesis dari `"Cheya Bagian 3.cpp"` (`Tugas_Jadi_kel8.cpp`):**
> 1. File `Cheya Bagian 3.cpp` sebelumnya memuat kerangka program penuh (bagian 1–8). Dalam penggabungan kelompok, bagian inti milik Cheya adalah modul perhitungan (Bagian 5 pada file Cheya / Bagian 3 pada SRS).
> 2. Seluruh fungsi inti MVP milik Cheya dipertahankan utuh sesuai SRS 7: `hitungRata(Siswa *s)` memakai **pointer** (materi BONUS), `tentukanGrade()`, `tentukanStatus()`, dan `hitungSemua()`.
> 3. Fitur P3 di luar MVP (`tampilRemedial`) dipindahkan ke bagian akhir file (*Fitur tambahan dari Reza*).

---

### 6.1 `hitungRata`
```cpp
// Menghitung rata-rata nilai satu siswa menggunakan pointer Siswa *s.
void hitungRata(Siswa *s) {
    double total = 0.0;
    for (int i = 0; i < JUMLAH_MAPEL; i++) {
        total += s->nilai[i];
    }
    s->rata = total / JUMLAH_MAPEL;
}
```
- **Penjelasan Detail:**
  - Menerapkan materi **BONUS Pointer** (`Siswa *s`). Mengakses elemen array `nilai[i]` dan menyimpan hasil ke field `rata` secara langsung di memori melalui operator panah `s->`.

---

### 6.2 `tentukanGrade`
```cpp
// Menentukan grade huruf (A-E) berdasarkan nilai rata-rata siswa.
char tentukanGrade(double rata) {
    if (rata >= 85.0) return 'A';
    if (rata >= 75.0) return 'B';
    if (rata >= 65.0) return 'C';
    if (rata >= 55.0) return 'D';
    return 'E';
}
```
- **Penjelasan Detail:**
  - Menerapkan aturan bisnis tabel grade SRS Bagian 3.3 dengan struktur kondisional berurutan dari nilai tertinggi (`>= 85` -> `'A'`) hingga terendah (`< 55` -> `'E'`).

---

### 6.3 `tentukanStatus`
```cpp
// Menentukan status kelulusan ("LULUS" atau "TIDAK LULUS") berdasarkan KKM.
string tentukanStatus(double rata, double kkm) {
    if (rata >= kkm) return "LULUS";
    return "TIDAK LULUS";
}
```
- **Penjelasan Detail:**
  - Membandingkan nilai `rata` terhadap ambang `kkm` aktif (default `75.0` atau yang diubah pengguna lewat menu tambahan).

---

### 6.4 `hitungSemua`
```cpp
// Menghitung rata-rata, grade, dan status kelulusan untuk seluruh siswa di array data[].
void hitungSemua(Siswa data[], int jumlah, double kkm) {
    for (int i = 0; i < jumlah; i++) {
        hitungRata(&data[i]);
        data[i].grade  = tentukanGrade(data[i].rata);
        data[i].status = tentukanStatus(data[i].rata, kkm);
    }
}
```
- **Penjelasan Detail:**
  - Mengiterasi seluruh `jumlah` siswa, mengirim alamat memori tiap elemen (`&data[i]`) ke `hitungRata()`, lalu mengisi `grade` dan `status`. Dipanggil saat startup (setelah `bacaFile`) dan setiap kali data berubah atau sebelum tampil/ekspor.

---

## 7. Bagian 4: Sabah (Anggota 4) — Statistik Kelas

> **Arsip Catatan Sintesis & Penyesuaian dari `"Sabah bagian 4.cpp"` (`Tugas_Jadi_kel8.cpp`):**
> 1. Sesuai catatan di awal `Sabah bagian 4.cpp`, bagian `STRUCT & KONSTANTA`, fungsi bantu duplikat (`cetakKolom`, `formatDesimal`), dan `MAIN CONTOH` disatukan ke bagian global & Bagian 1.
> 2. Mengganti pemanggilan `to_string()` menjadi `keString()` dari Bagian 1 agar konsisten dan aman di semua compiler.
> 3. Mempertahankan pengecekan aman (`n <= 0 -> -1`) pada fungsi rekursif & loop milik Sabah, serta menambahkan informasi jumlah Lulus/Tidak Lulus dan pemanggilan `tampilTertinggiPerMapel()` di dalam `tampilStatistik()`.
> 4. Fitur P2 di luar MVP (`indeksTertinggiMapel`, `tampilTertinggiPerMapel`, dan `tampilRanking`) dipindahkan ke bagian akhir (*Fitur tambahan dari Reza*).

---

### 7.1 `jumlahRata`
```cpp
// Menjumlahkan total rata-rata dari n siswa pertama secara rekursif.
double jumlahRata(Siswa data[], int n) {
    if (n <= 0) return 0.0;
    return data[n - 1].rata + jumlahRata(data, n - 1);
}
```
- **Penjelasan Detail:**
  - Menerapkan materi **BONUS Rekursif** (FR-15).
  - *Base case*: jika `n <= 0`, mengembalikan `0.0`.
  - *Recursive step*: menjumlahkan `data[n - 1].rata` dengan hasil rekursi untuk `n - 1` siswa sebelumnya.

---

### 7.2 `indeksTertinggi`
```cpp
// Mencari indeks siswa dengan rata-rata tertinggi dari n siswa pertama secara rekursif.
int indeksTertinggi(Siswa data[], int n) {
    if (n <= 0) return -1;
    if (n == 1) return 0;
    int idx = indeksTertinggi(data, n - 1);
    if (data[n - 1].rata > data[idx].rata) return n - 1;
    return idx;
}
```
- **Penjelasan Detail:**
  - Menerapkan **rekursi** (FR-14).
  - *Base case*: `n <= 0` mengembalikan `-1` (penjagaan array kosong), `n == 1` mengembalikan `0`.
  - *Recursive step*: mengambil indeks terbaik dari `n - 1` elemen awal, lalu membandingkan nilainya dengan elemen ke-`n - 1`.

---

### 7.3 `indeksTerendah`
```cpp
// Mencari indeks siswa dengan rata-rata terendah dari n siswa pertama secara rekursif.
int indeksTerendah(Siswa data[], int n) {
    if (n <= 0) return -1;
    if (n == 1) return 0;
    int idx = indeksTerendah(data, n - 1);
    if (data[n - 1].rata < data[idx].rata) return n - 1;
    return idx;
}
```
- **Penjelasan Detail:**
  - Simetris dengan `indeksTertinggi()`, namun menggunakan pembanding `<` untuk mencari indeks siswa dengan rata-rata terkecil secara rekursif.

---

### 7.4 `tampilStatistik`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `(dipanggil dari fitur tambahan)` merujuk pada pemanggilan `tampilTertinggiPerMapel(data, jumlah)` yang definisinya berada di bagian fitur tambahan.
- **Penjelasan Detail:**
  - Menangani kasus data kosong (FR-16).
  - Menghitung rata-rata kelas memakai `jumlahRata(...) / jumlah`, mencari peraih nilai tertinggi & terendah secara rekursif, menghitung rekap jumlah siswa lulus vs tidak lulus, dan menampilkan peraih tertinggi per mapel.

---

### 7.5 `jumlahRataLoop` (Cadangan FR-17)
```cpp
// Menjumlahkan total rata-rata dari n siswa pertama menggunakan perulangan biasa.
double jumlahRataLoop(Siswa data[], int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += data[i].rata;
    }
    return total;
}
```
- **Komentar yang Dipindahkan:**
  - `--- Versi Cadangan Perulangan Biasa (FR-17 dari Sabah bagian 4.cpp) ---`
- **Penjelasan Detail:**
  - Versi iteratif (`for`) sebagai cadangan dari `jumlahRata()` sesuai kebutuhan SRS FR-17.

---

### 7.6 `indeksTertinggiLoop` (Cadangan FR-17)
```cpp
// Mencari indeks siswa dengan rata-rata tertinggi menggunakan perulangan biasa.
int indeksTertinggiLoop(Siswa data[], int n) {
    if (n <= 0) return -1;
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (data[i].rata > data[idx].rata) idx = i;
    }
    return idx;
}
```
- **Penjelasan Detail:**
  - Versi iteratif (`for`) sebagai cadangan dari `indeksTertinggi()` sesuai SRS FR-17.

---

### 7.7 `indeksTerendahLoop` (Cadangan FR-17)
```cpp
// Mencari indeks siswa dengan rata-rata terendah menggunakan perulangan biasa.
int indeksTerendahLoop(Siswa data[], int n) {
    if (n <= 0) return -1;
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (data[i].rata < data[idx].rata) idx = i;
    }
    return idx;
}
```
- **Penjelasan Detail:**
  - Versi iteratif (`for`) sebagai cadangan dari `indeksTerendah()` sesuai SRS FR-17.

---

## 8. Bagian 5: Anggota 5 — File I/O & Tabel Output

> **Arsip Catatan Cakupan MVP Bagian 5 (`Tugas_Jadi_kel8.cpp`):**
> - **FR-18 (`simpanFile`)**: simpan seluruh data ke `data_siswa.txt` dengan pemisah `'|'`.
> - **FR-19 (`bacaFile`)**: baca data saat startup; aman jika file belum ada tanpa error.
> - **FR-20 (`tampilTabel`)**: tampilkan tabel rapi tanpa `<iomanip>`.
> - Fitur P2 (`cariSiswa`) dan Pembeda SRS 9 (`dapatkanTanggalWaktu`, `eksporLaporan`) dipindahkan ke bagian akhir file (*Fitur tambahan dari Reza*).
> - **Komentar Konstanta Tabel yang Dipindahkan:** `Lebar kolom tabel (dipakai bersama oleh cetakGaris, cetakHeader, cetakBaris)` untuk konstanta `W_NO = 3`, `W_NIS = 8`, `W_NAMA = 20`, `W_KELAS = 6`, `W_NILAI = 5`, `W_RATA = 6`, `W_GRD = 3`, `W_STATUS = 11`.

---

### 8.1 `simpanFile`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `NIS|Nama|Kelas|n1|n2|n3|n4|n5 (rata-rata, grade, status tidak disimpan).` (sesuai SRS 4.6).
- **Penjelasan Detail:**
  - Membuka file tujuan dengan `ofstream` (`namaFile.c_str()` agar kompatibel dengan C++98 maupun C++11+).
  - Menulis satu siswa per baris memakai format `NIS|Nama|Kelas|n1|n2|n3|n4|n5`. Nilai rata-rata, grade, dan status tidak disimpan agar file tetap ringkas dan selalu dihitung ulang saat dibaca.
  - Mengembalikan `!out.fail()` setelah menutup file untuk memastikan penulisan berhasil tanpa galat I/O.

---

### 8.2 `pecahBaris`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - Memecah 1 baris teks dengan pemisah `'|'` ke array `bagian[]` memakai `find()` & `substr()`. Tetap menghitung jumlah total kolom sebenarnya walau melebihi batas `'maks'`.
- **Penjelasan Detail:**
  - Pengganti `<sstream>` (`istringstream`/`getline` delimiter) sesuai SRS Bagian 2.2 & 4.6.
  - Mengembalikan jumlah kolom sebenarnya `n`; dengan begitu `bacaFile()` dapat mendeteksi secara akurat jika sebuah baris punya kolom lebih sedikit **atau** lebih banyak dari `KOLOM` (`8`).

---

### 8.3 `bacaFile`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - Deskripsi fungsi: Jika file belum ada, mengembalikan `false` tanpa error. Baris kosong, baris rusak, nilai invalid, atau NIS kembar dilewati.
  - `const int KOLOM = 3 + JUMLAH_MAPEL;` -> `// NIS, Nama, Kelas + 5 nilai`
  - `if (pangkas(baris).empty()) continue;` -> `// abaikan baris kosong`
  - Sebelum cek field teks -> `// Validasi NIS, Nama, dan Kelas tidak boleh kosong & NIS harus unik`
  - Sebelum cek nilai -> `// Validasi semua nilai mapel harus angka valid dalam rentang 0..100`
- **Penjelasan Detail:**
  - Membuka `namaFile` dengan `ifstream`. Jika gagal dibuka (file belum ada), langsung mengembalikan `false` (FR-19).
  - Membaca tiap baris hingga `MAX_SISWA`, mengabaikan baris kosong, memverifikasi jumlah kolom tepat `8`, memangkas spasi setiap kolom, mengecek keunikan NIS, serta memvalidasi kelima nilai dalam rentang `0..100` sebelum dimasukkan ke `data[]`. Jika ada baris rusak/duplikat, memberi catatan jumlah baris yang dilewati.

---

### 8.4 `buatGarisTabel`
```cpp
// Menghasilkan string garis horizontal pembatas tabel.
string buatGarisTabel() {
    int jumlahPemisah = 6 + JUMLAH_MAPEL;
    int total = W_NO + W_NIS + W_NAMA + W_KELAS + (W_NILAI * JUMLAH_MAPEL)
              + W_RATA + W_GRD + W_STATUS + (3 * jumlahPemisah) + 4;
    string garis = "";
    for (int i = 0; i < total; i++) garis += "-";
    return garis + "\n";
}
```
- **Komentar yang Dipindahkan:**
  - `int jumlahPemisah = 6 + JUMLAH_MAPEL;` -> `// 7 kolom non-mapel + JUMLAH_MAPEL - 1`
- **Penjelasan Detail:**
  - Menghitung total lebar karakter tabel secara dinamis dari lebar seluruh kolom (`W_*`), jumlah pemisah `" | "` (masing-masing 3 karakter), serta tepi kiri `"| "` dan kanan `" |"` (4 karakter), lalu menyusun string tanda `'-'`. Dipakai baik untuk cetak terminal maupun ekspor file laporan.

---

### 8.5 `buatHeaderTabel`
```cpp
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
```
- **Penjelasan Detail:**
  - Menyusun satu baris judul kolom (`No`, `NIS`, `Nama`, `Kelas`, `MTK`..`IPS`, `Rata`, `Grd`, `Status`) memakai `buatKolomKiri()` sehingga sejajar persis dengan baris data.

---

### 8.6 `buatBarisTabel`
```cpp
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
```
- **Penjelasan Detail:**
  - Memformat satu objek `Siswa` menjadi string satu baris tabel: kolom teks (`NIS`, `Nama`, `Kelas`) diratakan kiri dan dipotong dengan `potongTeks()` bila melebihi lebar kolom; kolom angka (`No`, nilai mapel, `Rata`) diratakan kanan; `grade` diletakkan di tengah kolom selebar 3 karakter (`" A "`).

---

### 8.7 `cetakGaris`
```cpp
// Mencetak garis horizontal tabel ke layar.
void cetakGaris() {
    cout << buatGarisTabel();
}
```
- **Penjelasan Detail:**
  - Mencetak string hasil `buatGarisTabel()` ke `cout`.

---

### 8.8 `cetakHeader`
```cpp
// Mencetak judul kolom tabel ke layar.
void cetakHeader() {
    cout << buatHeaderTabel();
}
```
- **Penjelasan Detail:**
  - Mencetak string hasil `buatHeaderTabel()` ke `cout`.

---

### 8.9 `cetakBaris`
```cpp
// Mencetak satu baris data siswa ke layar.
void cetakBaris(const Siswa &s, int no) {
    cout << buatBarisTabel(s, no);
}
```
- **Penjelasan Detail:**
  - Mencetak satu baris data siswa ke `cout` menggunakan `buatBarisTabel(s, no)`.

---

### 8.10 `tampilTabel`
```cpp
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
```
- **Penjelasan Detail:**
  - Implementasi FR-20. Jika belum ada siswa (`jumlah <= 0`), mencetak pesan peringatan dan kembali; jika ada, mencetak garis atas, header, garis pemisah, seluruh baris siswa, garis penutup, dan total jumlah siswa tanpa `<iomanip>`.

---

## 9. Bagian 6: Mauluddin (Anggota 1) — Menu Utama & Program Utama (`main`)

### 9.1 `tampilMenu`
```cpp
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
```
- **Penjelasan Detail:**
  - Menampilkan antarmuka menu utama sesuai rancangan SRS Bagian 5.1, ditambah informasi pengguna aktif (`admin` / `guru`) dan opsi `6. Fitur Tambahan`.

---

### 9.2 `main`
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - Sebelum `login`: `// 1. Login admin/guru (fitur tambahan P3)`
  - Sebelum `bacaFile`: `// 2. Muat data lama dari file jika ada (FR-19 - Anggota 5)`
  - Sebelum `do`: `// 3. Perulangan menu utama sampai pengguna memilih 0 (tanpa exit())`
  - Pada `jedaMenu()` di akhir loop: `// tahan layar sebelum kembali ke menu utama`
- **Penjelasan Detail:**
  - Menyiapkan array `data[MAX_SISWA]`, `kkm`, `kkmMapel[]`, dan flag `adaPerubahan` untuk melacak apakah ada data yang belum disimpan ke file.
  - Menjalankan `login()` maksimal 3 kali; jika gagal, program berhenti aman melalui `return 0` (tanpa `exit()`).
  - Memuat data awal dari `data_siswa.txt` bila sudah ada, lalu menjalankan `hitungSemua()` agar rata-rata, grade, dan status langsung terisi.
  - Mengulang menu utama hingga pengguna memilih `0`. Saat keluar dan `adaPerubahan == true`, pengguna ditawari untuk menyimpan perubahan ke file terlebih dahulu.

---

## 10. Bagian Akhir: Fitur Tambahan dari Reza (Di Luar MVP)

> **Arsip Catatan Header Bagian Tambahan (`Tugas_Jadi_kel8.cpp`):**
> Seluruh fitur pengembangan setelah MVP (P2, P3, & Pembeda SRS Bagian 9) ditempatkan di bagian paling akhir kode:
> 1. Login admin/guru (P3 — Anggota 1)
> 2. Edit & hapus data siswa (P2 — Anggota 2)
> 3. KKM per mapel & daftar remedial (P3 — Anggota 3)
> 4. Nilai tertinggi per mapel & ranking siswa (P2 — Anggota 4)
> 5. Pencarian siswa berdasarkan nama/NIS (P2 — Anggota 5)
> 6. Ekspor laporan bertanggal dengan `<ctime>` (Pembeda SRS Bagian 9)
> 7. Submenu Fitur Tambahan (integrasi menu pilihan 6)

---

### 10.1 `login` (P3 — Anggota 1 / Mauluddin)
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `login()` mempertahankan kedua akun milik `Mauluddin bagian 1.cpp`: `admin`/`admin123` dan `guru`/`guru123` (maksimal 3 percobaan) serta mencatat user yang aktif login ke parameter referensi `userAktif`.
- **Penjelasan Detail:**
  - Meminta username dan password menggunakan `bacaString()` sehingga tidak menerima input kosong atau `'|'`. Mengembalikan `true` segera jika cocok dengan salah satu akun tetap, atau `false` setelah 3 kali percobaan gagal (atau EOF).

---

### 10.2 `editSiswa` (P2 — Anggota 2 / Dhani)
```cpp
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
```
- **Penjelasan Detail:**
  - Mengecek apakah data masih kosong sebelum meminta NIS. Jika NIS ditemukan, menampilkan nama & kelas lama, meminta input baru (nama, kelas, serta 5 nilai dalam rentang `0..100`), lalu memperbarui elemen array di indeks `i`. NIS tetap dipertahankan agar identitas unik tidak berubah.

---

### 10.3 `hapusSiswa` (P2 — Anggota 2 / Dhani)
```cpp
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
```
- **Penjelasan Detail:**
  - Meminta konfirmasi (`1=Ya`, `0=Batal`) saat siswa dengan NIS yang dicari ditemukan. Jika disetujui, seluruh elemen setelah indeks `i` digeser satu posisi ke kiri (`data[j] = data[j + 1]`) dan `jumlah` dikurangi 1.

---

### 10.4 `tampilRemedial` (P3 — Anggota 3 / Cheya)
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - Penambahan kecil pada `tampilRemedial()`: menampilkan nilai siswa beserta batas KKM mapel terkait (mis. `"Matematika (65 < KKM 75)"`) agar lebih jelas.
- **Penjelasan Detail:**
  - Memeriksa tiap nilai mata pelajaran siswa terhadap array `kkmMapel[j]` (bukan KKM umum, sehingga mendukung KKM spesifik per mapel). Jika ada satu atau lebih mapel di bawah KKM, siswa dicetak beserta daftar rincian mapel yang perlu remedial.

---

### 10.5 `indeksTertinggiMapel` (P2 — Anggota 4 / Sabah)
```cpp
// Mencari indeks siswa dengan nilai tertinggi pada satu mata pelajaran secara rekursif.
int indeksTertinggiMapel(Siswa data[], int n, int mapel) {
    if (n <= 0) return -1;
    if (n == 1) return 0;
    int idx = indeksTertinggiMapel(data, n - 1, mapel);
    if (data[n - 1].nilai[mapel] > data[idx].nilai[mapel]) return n - 1;
    return idx;
}
```
- **Penjelasan Detail:**
  - Fungsi rekursif yang bekerja per kolom mata pelajaran (`mapel` bernilai `0..4`), mengembalikan indeks siswa peraih nilai tertinggi pada mata pelajaran tersebut.

---

### 10.6 `tampilTertinggiPerMapel` (P2 — Anggota 4 / Sabah)
```cpp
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
```
- **Penjelasan Detail:**
  - Mengiterasi kelima mata pelajaran, memanggil `indeksTertinggiMapel()` untuk masing-masing mapel, lalu mencetak nama mapel, nilai tertinggi, dan nama siswanya secara rapi dengan `cetakKolom()`.

---

### 10.7 `tampilRanking` (P2 — Anggota 4 / Sabah)
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - Deskripsi fungsi: menggunakan **Bubble Sort** manual (tanpa `<algorithm>`) pada salinan array.
  - Sebelum loop bubble sort: `// Bubble sort menurun (stable sort karena memakai '<')`
  - Catatan sintesis Sabah: ditambahkan `potongTeks()` pada kolom NIS dan Nama serta garis pemisah agar tabel tetap sejajar meski nama panjang.
- **Penjelasan Detail:**
  - Menyalin `data[]` ke array sementara `salinan[]` agar urutan asli array utama (berdasarkan urutan input) tidak berubah.
  - Mengurutkan `salinan[]` menurun berdasarkan `rata`, lalu mencetak peringkat `1..jumlah`.

---

### 10.8 `cariSiswa` (P2 — Anggota 5)
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `cariSiswa()` -> cari siswa berdasarkan nama (case-insensitive) + diperluas agar mendukung pencarian NIS juga (pakai `keKecil()` dan `find()`).
- **Penjelasan Detail:**
  - Mengubah kata kunci pencarian dan field `nama`/`nis` menjadi huruf kecil melalui `keKecil()`, lalu mencari kecocokan substring memakai `string::find()`. Hanya mencetak header tabel jika minimal satu siswa cocok ditemukan.

---

### 10.9 `dapatkanTanggalWaktu` (Pembeda SRS Bagian 9 — `<ctime>`)
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `[FITUR PEMBEDA SESUAI SRS BAGIAN 9 MENGGUNAKAN <ctime>]`
- **Penjelasan Detail:**
  - Membaca epoch waktu sistem via `time(0)` dan mengonversinya ke waktu lokal lewat `localtime()`.
  - Memastikan format 2 digit dengan leading zero untuk tanggal, bulan (`tm_mon + 1`), jam, menit, dan detik, serta menambah `1900` pada `tm_year`.

---

### 10.10 `eksporLaporan` (Pembeda SRS Bagian 9)
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - Bagian 1 laporan: `// 1. Tabel Nilai`
  - Bagian 2 laporan: `// 2. Ringkasan Statistik Kelas`
  - Bagian 3 laporan: `// 3. Daftar Remedial per Mapel`
- **Penjelasan Detail:**
  - Menghasilkan file laporan lengkap `laporan_nilai.txt` yang berisi tanggal cetak (`dapatkanTanggalWaktu()`), KKM umum, jumlah siswa, tabel nilai rapi (`buatGarisTabel`, `buatHeaderTabel`, `buatBarisTabel`), ringkasan statistik rekursif, dan daftar siswa remedial per mapel.

---

### 10.11 `tampilMenuTambahan` (Integrasi Submenu — Bagian 1 / Mauluddin)
```cpp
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
```
- **Penjelasan Detail:**
  - Menampilkan daftar opsi `0–9` untuk seluruh fitur tambahan P2, P3, dan fitur pembeda SRS Bagian 9.

---

### 10.12 `menuTambahan` (Integrasi Submenu — Bagian 1 / Mauluddin)
```cpp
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
```
- **Komentar yang Dipindahkan:**
  - `// Menu Fitur Tambahan mengintegrasikan seluruh fitur P2/P3 dari 5 anggota (Edit, Hapus, Cari, Tertinggi per Mapel, Ranking, KKM Umum, KKM Mapel, Daftar Remedial, dan Ekspor Laporan Nilai).`
  - Pada `if (pilih != 0) jedaMenu();`: `// tahan layar agar hasil/pesan error terbaca sebelum submenu tampil lagi`
- **Penjelasan Detail:**
  - Mengatur logika submenu fitur tambahan: memperbarui flag `adaPerubahan` saat terjadi edit/hapus, menghitung ulang nilai saat KKM umum diubah (`case 6`), memungkinkan pengaturan KKM spesifik tiap mata pelajaran (`case 7`), dan mengembalikan kendali ke menu utama saat pengguna memilih `0`.

---

## Ringkasan Kompilasi

```bash
g++ -Wall -Wextra -std=c++11 Tugas_Jadi_kel8.cpp -o Tugas_Jadi_kel8.exe
```
