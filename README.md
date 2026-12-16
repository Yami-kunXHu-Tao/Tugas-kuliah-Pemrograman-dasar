# Sistem Pengolahan Nilai Akademik Siswa SMA (C++)

Program konsol berbasis C++ untuk mengelola data dan nilai akademik siswa SMA, dikembangkan oleh **Kelompok 8** sebagai Tugas Projek Akhir Pemrograman Dasar.

Seluruh modul dari 5 anggota kelompok telah disintesis dan digabungkan ke dalam satu file sumber siap kompilasi: **`Tugas_Jadi_kel8.cpp`**.

---

## Pembagian Tugas Kelompok 8

| Bagian | Anggota | Modul & Tanggung Jawab | File Sumber Awal |
|---|---|---|---|
| **Bagian 1** | Mauluddin | Login admin/guru, validasi input aman, konversi teks-angka, utilitas tabel, menu utama, submenu, jeda layar (`jedaMenu()`), & integrasi `main()` | `Mauluddin bagian 1.cpp` |
| **Bagian 2** | Dhani | `struct Siswa` dan manajemen data siswa (tambah, validasi NIS unik, edit, hapus dengan konfirmasi) | `Dhani bagian 2.cpp` |
| **Bagian 3** | Cheya | Perhitungan rata-rata memakai **pointer** (`Siswa *s`), penentuan grade, status kelulusan berdasarkan KKM, & daftar remedial per mapel | `Cheya Bagian 3.cpp` |
| **Bagian 4** | Sabah | Statistik kelas memakai **rekursi** (rata-rata kelas, tertinggi, terendah, tertinggi per mapel), versi cadangan perulangan (`*Loop`), & ranking siswa (**bubble sort** manual) | `Sabah bagian 4.cpp` |
| **Bagian 5** | Anggota 5 | File I/O (`data_siswa.txt`), pencetakan tabel manual tanpa `<iomanip>`, pencarian siswa (nama/NIS), & ekspor laporan bertanggal (`<ctime>`) ke `laporan_nilai.txt` | Dikerjakan & digabung di `Tugas_Jadi_kel8.cpp` |

---

## Fitur Program

### Menu Utama (`0–6`)
1. **Tambah Data Siswa** — Input NIS (unik), nama, kelas, dan nilai 5 mata pelajaran (`0–100`) dengan kapasitas maksimal `100` siswa.
2. **Tampilkan Semua Data** — Menampilkan seluruh data siswa dalam tabel rapi tanpa `<iomanip>`.
3. **Hitung Nilai (Rata-rata, Grade, Status)** — Menghitung rata-rata (pointer), grade (`A–E`), dan status (`LULUS` / `TIDAK LULUS`), lalu menampilkan tabel.
4. **Statistik Kelas** — Menampilkan jumlah siswa, rata-rata kelas, nilai tertinggi & terendah (rekursif), rekap kelulusan, serta peraih nilai tertinggi per mapel.
5. **Simpan ke File (`data_siswa.txt`)** — Menyimpan data siswa ke file teks.
6. **Fitur Tambahan** — Membuka submenu lanjutan.
0. **Keluar** — Menawarkan penyimpanan terlebih dahulu jika ada perubahan yang belum disimpan.

### Submenu Fitur Tambahan (`0–9`)
1. **Edit Data Siswa** (berdasarkan NIS)
2. **Hapus Data Siswa** (berdasarkan NIS dengan konfirmasi)
3. **Cari Siswa (Nama / NIS)** (*case-insensitive*)
4. **Nilai Tertinggi per Mapel** (rekursif per mata pelajaran)
5. **Ranking Siswa** (diurutkan menurun dengan bubble sort manual)
6. **Atur KKM Umum (Status Lulus)** (default: `75`)
7. **Atur KKM per Mapel** (default: `75` untuk tiap mapel)
8. **Daftar Remedial** (daftar mapel di bawah KKM masing-masing)
9. **Ekspor Laporan Lengkap (`laporan_nilai.txt`)** (mencetak tanggal laporan dengan `<ctime>`, tabel nilai, ringkasan statistik, dan daftar remedial)

---

## Materi Wajib & Bonus yang Diterapkan

- **Materi Wajib:** Kondisional (`if`/`switch`), Perulangan (`for`/`while`/`do-while`), Array (`data[MAX_SISWA]`, `nilai[JUMLAH_MAPEL]`), Fungsi modular, dan Operasi File (`ifstream`/`ofstream`).
- **Materi Bonus:**
  - `struct` (`struct Siswa`)
  - `pointer` (`void hitungRata(Siswa *s)`)
  - `rekursif` (`jumlahRata`, `indeksTertinggi`, `indeksTerendah`, `indeksTertinggiMapel`)

---

## Library yang Digunakan

Program mematuhi batasan library proyek dan hanya menggunakan:
- `<iostream>` — input/output terminal (`cin`, `cout`, `getline`, `cin.get`)
- `<string>` — pengolahan teks (`string`, `substr`, `find`, `length`)
- `<fstream>` — baca dan tulis file (`ifstream`, `ofstream`)
- `<ctime>` — tanggal dan waktu cetak laporan (`time`, `localtime`)

> Tidak menggunakan `<iomanip>`, `<algorithm>`, `<vector>`, `<cctype>`, `<cstdlib>`, `<limits>`, maupun `<sstream>`.

---

## Cara Kompilasi & Menjalankan

Pastikan compiler `g++` sudah terpasang, lalu jalankan perintah berikut di direktori proyek:

```bash
g++ -Wall -Wextra -std=c++11 Tugas_Jadi_kel8.cpp -o Tugas_Jadi_kel8.exe
```

Jalankan program (Windows PowerShell / CMD):

```powershell
.\Tugas_Jadi_kel8.exe
```

Atau di Linux/macOS:

```bash
g++ -Wall -Wextra -std=c++11 Tugas_Jadi_kel8.cpp -o Tugas_Jadi_kel8
./Tugas_Jadi_kel8
```

---

## Akun Login Default

Program membatasi maksimal **3 percobaan** login dengan pilihan akun berikut:

| Peran | Username | Password |
|---|---|---|
| Admin | `admin` | `admin123` |
| Guru | `guru` | `guru123` |

---

## Aturan Bisnis & Format File

### Mata Pelajaran & Grade
- **5 Mata Pelajaran (`JUMLAH_MAPEL = 5`):** Matematika (`MTK`), Bahasa Indonesia (`BIN`), Bahasa Inggris (`BIG`), IPA (`IPA`), IPS (`IPS`).
- **KKM Default:** `75` (dapat diubah lewat Fitur Tambahan).
- **Konversi Grade:**
  - `>= 85` : `A`
  - `>= 75` : `B`
  - `>= 65` : `C`
  - `>= 55` : `D`
  - `< 55`  : `E`
- **Status Kelulusan:** `LULUS` jika rata-rata `>= KKM`, selain itu `TIDAK LULUS`.

### Format `data_siswa.txt`
Setiap baris menyimpan satu siswa dengan pemisah tanda `|` (nilai rata-rata, grade, dan status dihitung ulang otomatis saat file dibaca):

```text
NIS|Nama|Kelas|MTK|BIN|BIG|IPA|IPS
1001|Andi Pratama|X-1|80|75|90|85|70
1002|Siti Aisyah|X-1|90|88|92|85|95
```

> Catatan: Nama, NIS, dan kelas tidak diperbolehkan mengandung karakter `|` saat input.

---

## Flowchart Alur Program Utama

```mermaid
flowchart TD
    Start(["Mulai main()"]) --> Init["Inisialisasi data[100], jumlah = 0, kkm = 75, kkmMapel = 75"]
    Init --> CallLogin["login(userAktif)"]
    CallLogin --> CekLogin{"Login berhasil?"}
    CekLogin -->|Tidak| LoginFail["Cetak pesan login gagal lalu jedaMenu()"] --> EndProg(["Selesai"])
    CekLogin -->|Ya| ReadFile["bacaFile(data, jumlah, data_siswa.txt)"]
    ReadFile --> CalcInit["hitungSemua(data, jumlah, kkm) lalu jedaMenu()"]
    CalcInit --> ShowMain["tampilMenu(userAktif) dan bacaInt(0, 6)"]
    ShowMain --> SwitchMain{"Pilihan menu?"}
    SwitchMain -->|1| Act1["tambahSiswa() lalu hitungSemua() lalu jedaMenu()"] --> ShowMain
    SwitchMain -->|2| Act2["hitungSemua() lalu tampilTabel() lalu jedaMenu()"] --> ShowMain
    SwitchMain -->|3| Act3["hitungSemua() lalu tampilTabel() lalu jedaMenu()"] --> ShowMain
    SwitchMain -->|4| Act4["hitungSemua() lalu tampilStatistik() lalu jedaMenu()"] --> ShowMain
    SwitchMain -->|5| Act5["simpanFile() lalu jedaMenu()"] --> ShowMain
    SwitchMain -->|6| SubMenu["menuTambahan()"] --> ShowMain
    SwitchMain -->|0| Dirty{"adaPerubahan?"}
    Dirty -->|Ya| AskSave["Tanya simpan ke data_siswa.txt"] --> EndProg
    Dirty -->|Tidak| EndProg
```
