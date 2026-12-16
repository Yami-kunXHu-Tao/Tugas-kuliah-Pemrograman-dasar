# SRS & MVP: Sistem Pengolahan Nilai Akademik Siswa SMA (C++)

> **Versi 2.** Disesuaikan dengan ketentuan Projek Akhir Pemrograman Dasar 2026: materi wajib vs bonus, dan **daftar library yang diizinkan**. Nilai yang ditandai **(ASUMSI)**, misalnya KKM dan batas grade, boleh disesuaikan.

---

## 1. Pendahuluan

### 1.1 Tujuan
Membuat program berbasis terminal (konsol) dalam C++ untuk mengelola data dan nilai akademik siswa SMA: input data, perhitungan nilai, statistik kelas, serta penyimpanan dan penampilan data.

### 1.2 Ruang Lingkup
Program berjalan di terminal tanpa GUI. Data disimpan di file teks. Pengguna program adalah guru atau admin sekolah.

### 1.3 Ketentuan Projek (dari asisten praktikum)
- Maksimal 6 orang per kelompok (kelompok ini 5 orang).
- Dikumpulkan **secara individu**, bukan perwakilan.
- **Tidak boleh sama dengan kelompok lain.**
- Tidak boleh memakai Standard Library C++ selain yang diizinkan (lihat bagian 2).

### 1.4 Materi Wajib dan Bonus
| Kategori | Materi | Diterapkan di |
|---|---|---|
| **WAJIB** | Kondisional | Validasi input, penentuan grade & status, menu |
| **WAJIB** | Perulangan | Menu utama, tabel, pencarian, pembacaan file |
| **WAJIB** | Array | Array data siswa, array nilai per mapel |
| **WAJIB** | Fungsi | Seluruh modul dipecah menjadi fungsi |
| **WAJIB** | File | Simpan dan baca `data_siswa.txt` |
| BONUS | Rekursif | Statistik: tertinggi, terendah, rata-rata kelas |
| BONUS | Pointer | Perhitungan rata-rata, grade, dan status |
| BONUS | Struct | Wadah data siswa (`struct Siswa`) |

> **Catatan:** semua materi WAJIB harus lengkap dan benar lebih dulu. Struct, pointer, dan rekursif adalah nilai tambah, jadi dikerjakan tanpa mengorbankan fitur inti.

### 1.5 Pembagian Tugas
| No | Peran | Modul | Fitur Tambahan |
|---|---|---|---|
| 1 | Anggota 1 | Menu utama, validasi input, penggabungan kode, pemegang repo GitHub | Login admin/guru |
| 2 | Anggota 2 | Input data siswa + `struct` (bonus) | Edit & hapus data |
| 3 | Anggota 3 | Perhitungan: rata-rata, grade, KKM, status lulus (pointer, bonus) | KKM per mapel & remedial |
| 4 | Anggota 4 | Statistik: tertinggi, terendah, rata-rata kelas (rekursif, bonus) | Ranking & nilai tertinggi per mapel |
| 5 | Anggota 5 | File (baca/simpan) & tabel output | Cari siswa berdasarkan nama |

---

## 2. Library yang Diizinkan (PENTING)

### 2.1 Daftar Resmi
| Header | Dipakai untuk |
|---|---|
| `<iostream>` | `cout`, `cin`, `cin.ignore`, `cin.clear`, `cin.fail` |
| `<string>` | `string`, `getline`, `to_string`, `length()`, `substr()`, `find()` |
| `<cmath>` | `round`, `floor`, `pow` (pembulatan nilai) |
| `<ctime>` | (opsional) tanggal cetak laporan |
| `<cstring>` | fungsi C-string bila diperlukan |
| `<cstdint>` | tipe bilangan bulat berukuran tetap bila diperlukan |
| `<ifstream>` | membaca file |

> **Perlu dikonfirmasi ke asisten:** menyimpan data memerlukan `ofstream`, padahal daftar hanya menyebut `ifstream`. Kemungkinan maksudnya header `<fstream>` (berisi `ifstream` dan `ofstream`). Tanyakan dulu sebelum menulis fitur simpan file. Tanpa `ofstream`, data tidak bisa ditulis ke file.

### 2.2 DILARANG Dipakai
| Header terlarang | Penggantinya |
|---|---|
| `<iomanip>` (`setw`, `setprecision`) | Pembuatan kolom tabel secara manual (bagian 2.3) |
| `<algorithm>` (`sort`, `swap`, `min`, `max`) | Bubble sort manual, `if` untuk min/max |
| `<vector>`, `<map>`, `<list>` | Array biasa berukuran tetap |
| `<cctype>` (`tolower`, `isdigit`) | Perbandingan karakter manual (bagian 2.4) |
| `<cstdlib>` (`exit`, `system`, `atoi`) | `return` dari fungsi, bendera (flag) pada perulangan menu |
| `<limits>` (`numeric_limits`) | `cin.ignore(1000, '\n')` |
| `<sstream>` | `to_string`, `substr`, `find` dari `<string>` |

### 2.3 Pengganti `iomanip`: Tabel Manual
Kolom dirapikan dengan menambah spasi lewat perulangan:

```cpp
// Cetak teks dengan lebar tetap (rata kiri)
void cetakKolom(string teks, int lebar) {
    cout << teks;
    for (int i = teks.length(); i < lebar; i++) {
        cout << " ";
    }
}

// Ubah angka menjadi teks dengan 2 desimal, tanpa setprecision
string formatDesimal(double x) {
    int total = (int)(x * 100 + 0.5);      // pembulatan 2 desimal
    int bulat = total / 100;
    int pecah = total % 100;
    string hasil = to_string(bulat) + ".";
    if (pecah < 10) hasil += "0";
    hasil += to_string(pecah);
    return hasil;
}

// Contoh pemakaian
cetakKolom(nama, 15);
cetakKolom(formatDesimal(rata), 8);
```

### 2.4 Pengganti `cctype` (untuk pencarian nama)
```cpp
char hurufKecil(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

string keKecil(string s) {
    for (int i = 0; i < s.length(); i++) s[i] = hurufKecil(s[i]);
    return s;
}
```

### 2.5 Validasi Input Tanpa `limits`
```cpp
double bacaDouble(double minVal, double maxVal) {
    double x;
    while (true) {
        cin >> x;
        if (cin.fail() || x < minVal || x > maxVal) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[!] Input tidak valid. Coba lagi: ";
        } else {
            cin.ignore(1000, '\n');
            return x;
        }
    }
}
```

---

## 3. Deskripsi Umum

### 3.1 Gambaran Produk
Satu program konsol dengan menu utama. Setiap menu memanggil fungsi dari modul tiap anggota. Data siswa disimpan di memori dalam **array** dan disimpan ke file `data_siswa.txt`.

### 3.2 Mata Pelajaran (ASUMSI)
Lima mapel: Matematika, Bahasa Indonesia, Bahasa Inggris, IPA, IPS. Jumlahnya dibuat sebagai konstanta `JUMLAH_MAPEL`.

### 3.3 Aturan Bisnis
- Nilai valid: bilangan 0 sampai 100.
- **KKM** default **75** **(ASUMSI)**.
- **Grade** berdasarkan rata-rata **(ASUMSI)**:

| Rata-rata | Grade |
|---|---|
| >= 85 | A |
| >= 75 | B |
| >= 65 | C |
| >= 55 | D |
| < 55 | E |

- **Status**: `LULUS` jika rata-rata >= KKM, selain itu `TIDAK LULUS`.
- NIS unik.
- Kapasitas maksimal 100 siswa (`MAX_SISWA`) **(ASUMSI)**, karena tanpa `vector` ukuran array harus ditetapkan di awal.

### 3.4 Struktur Data Utama
```cpp
const int JUMLAH_MAPEL = 5;
const int MAX_SISWA    = 100;

struct Siswa {                       // struct = BONUS
    string nis;
    string nama;
    string kelas;
    double nilai[JUMLAH_MAPEL];      // array = WAJIB
    double rata;
    char   grade;
    string status;
};

// Di main():  Siswa data[MAX_SISWA];  int jumlah = 0;   // array of struct
```

---

## 4. Kebutuhan Fungsional (MVP)

### 4.1 Menu Utama & Validasi (Anggota 1)
| ID | Kebutuhan | Materi |
|---|---|---|
| FR-01 | Menu utama tampil berulang sampai pengguna memilih Keluar (tanpa `exit()`). | Perulangan |
| FR-02 | Pilihan menu divalidasi: harus angka dalam rentang, input non-angka tidak membuat program berhenti. | Kondisional |
| FR-03 | Fungsi validasi umum: `bacaInt`, `bacaDouble`, `bacaString`. | Fungsi |
| FR-04 | Semua modul digabung dan dipanggil dari `main.cpp`. | Fungsi |

### 4.2 Input Data (Anggota 2)
| ID | Kebutuhan | Materi |
|---|---|---|
| FR-05 | Data siswa disimpan dalam `struct Siswa`. | Struct (bonus) |
| FR-06 | Tambah siswa: NIS, nama, kelas, nilai tiap mapel. | Perulangan, array |
| FR-07 | NIS yang sudah terdaftar ditolak. | Kondisional |
| FR-08 | Nilai di luar 0 sampai 100 ditolak dan diminta ulang. | Kondisional |
| FR-09 | Menolak penambahan bila jumlah siswa sudah mencapai `MAX_SISWA`. | Kondisional |

### 4.3 Perhitungan (Anggota 3)
| ID | Kebutuhan | Materi |
|---|---|---|
| FR-10 | Hitung rata-rata nilai satu siswa memakai **pointer** (`Siswa *s` atau `double *nilai`). | Pointer (bonus) |
| FR-11 | Tentukan grade sesuai tabel 3.3. | Kondisional |
| FR-12 | Tentukan status lulus berdasarkan KKM. | Kondisional |
| FR-13 | `hitungSemua()` memproses seluruh siswa. | Perulangan |

### 4.4 Statistik (Anggota 4)
| ID | Kebutuhan | Materi |
|---|---|---|
| FR-14 | Cari rata-rata tertinggi dan terendah beserta nama siswa, **secara rekursif**. | Rekursif (bonus) |
| FR-15 | Hitung rata-rata kelas, jumlah dihitung **rekursif**. | Rekursif (bonus) |
| FR-16 | Jika belum ada data, tampilkan "Belum ada data". | Kondisional |
| FR-17 | *Cadangan:* sediakan versi perulangan biasa dari FR-14 dan FR-15 agar fitur inti tetap jalan bila versi rekursif bermasalah. | Perulangan |

### 4.5 File & Tampilan (Anggota 5)
| ID | Kebutuhan | Materi |
|---|---|---|
| FR-18 | Simpan seluruh data ke `data_siswa.txt`. | File |
| FR-19 | Baca data dari file saat program dimulai. Jika file belum ada, mulai dengan data kosong tanpa error. | File, kondisional |
| FR-20 | Tampilkan data dalam tabel rapi memakai fungsi `cetakKolom` dan `formatDesimal` (**tanpa `iomanip`**). | Fungsi, perulangan |

### 4.6 Format File `data_siswa.txt`
Satu siswa per baris, dipisah tanda `|`:
```
NIS|Nama|Kelas|n1|n2|n3|n4|n5
1001|Andi Pratama|X-1|80|75|90|85|70
1002|Siti Aisyah|X-1|90|88|92|85|95
```
Rata-rata, grade, dan status **tidak disimpan**, tetapi dihitung ulang setelah file dibaca. Memecah baris memakai `find()` dan `substr()` dari `<string>`, dan mengubah teks menjadi angka memakai `stod()` dari `<string>`.

---

## 5. Rancangan Antarmuka Terminal

### 5.1 Menu Utama
```
==============================================
   SISTEM PENGOLAHAN NILAI AKADEMIK SISWA SMA
==============================================
  1. Tambah Data Siswa
  2. Tampilkan Semua Data
  3. Hitung Nilai (Rata-rata, Grade, Status)
  4. Statistik Kelas
  5. Simpan ke File
  0. Keluar
----------------------------------------------
Pilih menu [0-5]: _
```

### 5.2 Input Data Siswa
```
--- TAMBAH DATA SISWA ---
NIS              : 1001
Nama             : Andi Pratama
Kelas            : X-1
Nilai Matematika (0-100)       : 80
Nilai Bahasa Indonesia (0-100) : 105
[!] Input tidak valid. Coba lagi: 75
...
[OK] Data siswa berhasil ditambahkan.
```

### 5.3 Tabel Data
```
| No | NIS  | Nama          | Kelas | MTK | BIN | BIG | IPA | IPS | Rata  | Grd | Status      |
|  1 | 1001 | Andi Pratama  | X-1   |  80 |  75 |  90 |  85 |  70 | 80.00 |  B  | LULUS       |
|  2 | 1002 | Siti Aisyah   | X-1   |  90 |  88 |  92 |  85 |  95 | 90.00 |  A  | LULUS       |
|  3 | 1003 | Budi Santoso  | X-1   |  60 |  65 |  70 |  55 |  60 | 62.00 |  D  | TIDAK LULUS |
Total siswa: 3
```

### 5.4 Statistik Kelas
```
--- STATISTIK KELAS ---
Rata-rata kelas      : 77.33
Nilai tertinggi      : 90.00  (Siti Aisyah)
Nilai terendah       : 62.00  (Budi Santoso)
```

### 5.5 Pesan Sistem
```
[OK]  Data berhasil disimpan ke data_siswa.txt
[!]   Input tidak valid. Coba lagi.
[!]   NIS sudah terdaftar.
[!]   Belum ada data siswa.
```

---

## 6. Kebutuhan Non-Fungsional
| ID | Kebutuhan |
|---|---|
| NFR-01 | Ditulis dalam C++ standar dan dapat dikompilasi dengan `g++`. |
| NFR-02 | **Hanya memakai library pada daftar bagian 2.1.** Sebelum dikumpulkan, periksa semua `#include` di setiap file. |
| NFR-03 | Program tidak crash saat pengguna salah mengetik (huruf pada input angka, input kosong). |
| NFR-04 | Kode dibagi per modul (`.h` dan `.cpp`). |
| NFR-05 | Tiap fungsi diberi komentar singkat tentang fungsinya. |
| NFR-06 | Penamaan konsisten (`camelCase` untuk fungsi). |

---

## 7. Kontrak Antar Modul (Prototipe Fungsi)
```cpp
// ===== validasi.h (Anggota 1) =====
int    bacaInt(int minVal, int maxVal);
double bacaDouble(double minVal, double maxVal);
string bacaString(string prompt);
void   cetakKolom(string teks, int lebar);       // pengganti setw
string formatDesimal(double x);                  // pengganti setprecision
string keKecil(string s);                        // pengganti tolower

// ===== input.h (Anggota 2) =====
bool tambahSiswa(Siswa data[], int &jumlah);
bool nisSudahAda(Siswa data[], int jumlah, string nis);

// ===== hitung.h (Anggota 3) =====
void   hitungRata(Siswa *s);                     // pointer
char   tentukanGrade(double rata);
string tentukanStatus(double rata, double kkm);
void   hitungSemua(Siswa data[], int jumlah, double kkm);

// ===== statistik.h (Anggota 4) =====
double jumlahRata(Siswa data[], int n);          // rekursif
int    indeksTertinggi(Siswa data[], int n);     // rekursif
int    indeksTerendah(Siswa data[], int n);      // rekursif
void   tampilStatistik(Siswa data[], int jumlah);

// ===== fileio.h (Anggota 5) =====
bool simpanFile(Siswa data[], int jumlah, string namaFile);   // butuh ofstream
bool bacaFile(Siswa data[], int &jumlah, string namaFile);    // ifstream
void tampilTabel(Siswa data[], int jumlah);
```

---

## 8. Penentuan MVP (Minimum Viable Product)

**Definisi MVP:** versi program paling kecil yang sudah bisa dipakai dari awal sampai akhir: memasukkan siswa, menghitung nilainya, melihat statistik, serta menyimpan dan membaca data.

### 8.1 Termasuk MVP
| Prioritas | Fitur | Penanggung Jawab |
|---|---|---|
| P1 | Menu utama + validasi input | Anggota 1 |
| P1 | Tambah data siswa (`struct`, array) | Anggota 2 |
| P1 | Rata-rata (pointer), grade, KKM, status lulus | Anggota 3 |
| P1 | Tertinggi, terendah, rata-rata kelas (rekursif) | Anggota 4 |
| P1 | Simpan/baca file + tabel manual (tanpa `iomanip`) | Anggota 5 |
| P1 | Penggabungan kode dan pemeriksaan `#include` | Anggota 1 |

### 8.2 Fitur Tambahan (setelah MVP berjalan)
| Prioritas | Fitur | Penanggung Jawab | Catatan |
|---|---|---|---|
| P2 | Edit & hapus data | Anggota 2 | Cari berdasarkan NIS, geser elemen array |
| P2 | Cari siswa berdasarkan nama | Anggota 5 | Pakai `keKecil()` dan `find()` |
| P2 | Ranking siswa | Anggota 4 | **Bubble sort manual**, tanpa `<algorithm>` |
| P2 | Nilai tertinggi per mapel | Anggota 4 | Rekursif per kolom mapel |
| P3 | KKM per mapel & remedial | Anggota 3 | Daftar mapel yang di bawah KKM |
| P3 | Login admin/guru | Anggota 1 | Username dan password tetap |

### 8.3 Kriteria MVP Selesai
- [ ] Program berjalan tanpa error, menu tampil.
- [ ] Bisa menambah minimal 3 siswa; semua input divalidasi.
- [ ] Rata-rata, grade, dan status benar di tabel.
- [ ] Tabel rapi tanpa `iomanip`.
- [ ] Statistik kelas benar dan memakai fungsi rekursif.
- [ ] Data tersimpan ke file dan tetap ada setelah program dibuka kembali.
- [ ] **Semua `#include` hanya dari daftar yang diizinkan.**
- [ ] Kode sudah digabung di repo GitHub dan dapat dikompilasi oleh seluruh anggota.

---

## 9. Pembeda dari Kelompok Lain
Aturan "tidak boleh sama dengan kelompok lain" membuat tema umum seperti nilai siswa berisiko sama. Cara membedakan:
- Tanyakan ke asisten apakah tema ini sudah dipakai kelompok lain **sebelum** coding.
- Tonjolkan fitur khas: KKM per mapel, daftar remedial otomatis, ranking, dan nilai tertinggi per mapel.
- Tambahkan satu fitur unik buatan sendiri, misalnya predaikat per mapel, rekap kelulusan per kelas, atau tanggal cetak laporan dengan `<ctime>`.

---

## 10. Rencana Kerja
| Tahap | Kegiatan |
|---|---|
| 1 | Konfirmasi ke asisten: `ofstream`/`fstream` dan keunikan tema. |
| 2 | Sepakati `struct Siswa` dan prototipe fungsi (bagian 3.4 dan 7). |
| 3 | Tiap anggota mengerjakan modul MVP di branch masing-masing. |
| 4 | Anggota 1 menggabungkan modul dan menguji alur menu. |
| 5 | MVP selesai: buat tag `v1.0-mvp` di GitHub. |
| 6 | Kerjakan fitur tambahan P2 lalu P3. |
| 7 | Periksa `#include`, rapikan kode, siapkan penjelasan, karena **pengumpulan individu** dan tiap anggota harus paham seluruh kode. |

### Struktur Repo
```
nilai-siswa/
├── main.cpp
├── siswa.h
├── validasi.h/.cpp
├── input.h/.cpp
├── hitung.h/.cpp
├── statistik.h/.cpp
├── fileio.h/.cpp
├── data_siswa.txt
└── README.md
```

Perintah kompilasi:
```
g++ main.cpp validasi.cpp input.cpp hitung.cpp statistik.cpp fileio.cpp -o nilai_siswa
```
