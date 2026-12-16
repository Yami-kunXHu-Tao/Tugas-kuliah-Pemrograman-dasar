# Flowchart Program: Sistem Pengolahan Nilai Akademik Siswa SMA (Kelompok 8)

Dokumen ini memvisualisasikan seluruh alur logika pada [Tugas_Jadi_kel8.cpp](file:///D:/Tugas%20Pemdas/Tugas_Jadi_kel8.cpp) — mulai dari alur utama (`main()`), submenu fitur tambahan, hingga alur detail masing-masing modul **Bagian 1–5**.

> [!NOTE]
> Semua simpul diagram disusun sesuai kondisi, perulangan, validasi input, dan fungsi aktual di [Tugas_Jadi_kel8.cpp](file:///D:/Tugas%20Pemdas/Tugas_Jadi_kel8.cpp), termasuk fungsi jeda layar `jedaMenu()`.

---

## 1. Flowchart Program Utama (`main()`)

```mermaid
flowchart TD
    Start(["Mulai main()"]) --> Init["Inisialisasi data[100], jumlah = 0, kkm = 75, kkmMapel = 75, adaPerubahan = false"]
    Init --> CallLogin["Panggil login(userAktif)"]
    CallLogin --> CekLogin{"Login berhasil?"}

    CekLogin -->|Tidak| LoginFail["Cetak pesan login gagal"]
    LoginFail --> PauseFail["Panggil jedaMenu()"]
    PauseFail --> EndProg(["Selesai / return 0"])

    CekLogin -->|Ya| ReadFile["Panggil bacaFile(data, jumlah, data_siswa.txt)"]
    ReadFile --> CekFile{"File ditemukan?"}
    CekFile -->|Ya| MsgLoad["Tampilkan jumlah data yang dimuat"]
    CekFile -->|Tidak| MsgEmpty["Tampilkan info mulai dengan data kosong"]
    MsgLoad --> CalcInit["Panggil hitungSemua(data, jumlah, kkm)"]
    MsgEmpty --> CalcInit
    CalcInit --> PauseInit["Panggil jedaMenu()"]

    PauseInit --> ShowMain["Panggil tampilMenu(userAktif) dan bacaInt(0, 6)"]
    ShowMain --> SwitchMain{"Nilai pilihan?"}

    SwitchMain -->|1| Act1["Panggil tambahSiswa(data, jumlah)"]
    Act1 --> CekAdd{"Berhasil tambah?"}
    CekAdd -->|Ya| Act1Ok["hitungSemua() dan adaPerubahan = true"]
    CekAdd -->|Tidak| PauseMain
    Act1Ok --> PauseMain

    SwitchMain -->|2| Act2["hitungSemua() lalu tampilTabel()"]
    Act2 --> PauseMain

    SwitchMain -->|3| Act3["hitungSemua(), cetak info KKM, lalu tampilTabel()"]
    Act3 --> PauseMain

    SwitchMain -->|4| Act4["hitungSemua() lalu tampilStatistik()"]
    Act4 --> PauseMain

    SwitchMain -->|5| Act5["Panggil simpanFile(data, jumlah, data_siswa.txt)"]
    Act5 --> CekSave{"Simpan berhasil?"}
    CekSave -->|Ya| Act5Ok["Cetak sukses dan adaPerubahan = false"]
    CekSave -->|Tidak| Act5Err["Cetak gagal menyimpan file"]
    Act5Ok --> PauseMain
    Act5Err --> PauseMain

    PauseMain["Panggil jedaMenu()"] --> ShowMain

    SwitchMain -->|6| SubMenu["Panggil menuTambahan(data, jumlah, kkm, kkmMapel, adaPerubahan)"]
    SubMenu --> ShowMain

    SwitchMain -->|0| CekDirty{"adaPerubahan == true?"}
    CekDirty -->|Ya| AskSave["Tanya simpan sekarang via bacaInt(0, 1)"]
    AskSave --> WantSave{"Pilih 1 (Ya)?"}
    WantSave -->|Ya| SaveExit["Panggil simpanFile() dan tampilkan status"]
    WantSave -->|Tidak| Bye
    SaveExit --> Bye
    CekDirty -->|Tidak| Bye["Cetak Program selesai. Terima kasih!"]
    Bye --> EndProg
```

---

## 2. Bagian 1 (Mauluddin): Login, Validasi Input & Submenu Fitur Tambahan

### 2.1 Proses `login(userAktif)` dan `jedaMenu()`

```mermaid
flowchart TD
    LStart(["Mulai login(userAktif)"]) --> LInit["Set sisa = 3"]
    LInit --> LLoop{"sisa > 0?"}
    LLoop -->|Tidak| LRetFalse(["return false"])

    LLoop -->|Ya| LUser["user = bacaString('Username : ')"]
    LUser --> LCheckEOF1{"user kosong (EOF)?"}
    LCheckEOF1 -->|Ya| LRetFalse
    LCheckEOF1 -->|Tidak| LPass["pass = bacaString('Password : ')"]
    LPass --> LCheckEOF2{"pass kosong (EOF)?"}
    LCheckEOF2 -->|Ya| LRetFalse

    LCheckEOF2 -->|Tidak| LAuth{"Cocok admin/admin123 atau guru/guru123?"}
    LAuth -->|Ya| LOk["Set userAktif = user dan cetak sambutan"]
    LOk --> LRetTrue(["return true"])

    LAuth -->|Tidak| LWrong["Cetak salah dan sisa percobaan - 1"]
    LWrong --> LDec["sisa--"]
    LDec --> LLoop
```

### 2.2 Validasi Angka (`bacaInt` / `bacaDouble`) & `jedaMenu()`

```mermaid
flowchart LR
    subgraph Validasi["Validasi bacaInt(min, max) / bacaDouble(min, max)"]
        V1(["Mulai"]) --> V2["getline(cin, s)"]
        V2 --> V3{"EOF?"}
        V3 -->|Ya| V4(["return minVal"])
        V3 -->|Tidak| V5["s = pangkas(s)"]
        V5 --> V6{"adaAngka(s) dan format valid dan dalam rentang?"}
        V6 -->|Ya| V7(["Konversi keInt/keDouble lalu return hasil"])
        V6 -->|Tidak| V8["Cetak pesan input tidak valid"]
        V8 --> V2
    end

    subgraph Jeda["Jeda Layar jedaMenu()"]
        J1(["Mulai jedaMenu()"]) --> J2{"cin valid?"}
        J2 -->|Tidak| J6(["return"])
        J2 -->|Ya| J3["Cetak prompt Spasi+Enter atau Enter"]
        J3 --> J4["Baca cin.get(ch)"]
        J4 --> J5{"ch == newline atau EOF?"}
        J5 -->|Tidak| J4
        J5 -->|Ya| J6
    end
```

### 2.3 Submenu Fitur Tambahan (`menuTambahan()`)

```mermaid
flowchart TD
    SStart(["Mulai menuTambahan()"]) --> SMenu["tampilMenuTambahan() dan pilih = bacaInt(0, 9)"]
    SMenu --> SCase{"Nilai pilih?"}

    SCase -->|1| S1["editSiswa() lalu jika true: hitungSemua() dan adaPerubahan = true"]
    SCase -->|2| S2["hapusSiswa() lalu jika true: adaPerubahan = true"]
    SCase -->|3| S3["hitungSemua() lalu cariSiswa()"]
    SCase -->|4| S4["hitungSemua() lalu tampilTertinggiPerMapel()"]
    SCase -->|5| S5["hitungSemua() lalu tampilRanking()"]
    SCase -->|6| S6["kkm = bacaDouble(0, 100) lalu hitungSemua()"]
    SCase -->|7| S7["Loop 5 mapel: kkmMapel[i] = bacaDouble(0, 100)"]
    SCase -->|8| S8["tampilRemedial(data, jumlah, kkmMapel)"]
    SCase -->|9| S9["hitungSemua() lalu eksporLaporan() ke laporan_nilai.txt"]

    S1 --> SPause["Panggil jedaMenu()"]
    S2 --> SPause
    S3 --> SPause
    S4 --> SPause
    S5 --> SPause
    S6 --> SPause
    S7 --> SPause
    S8 --> SPause
    S9 --> SPause
    SPause --> SMenu

    SCase -->|0| SBack(["Kembali ke Menu Utama"])
```

---

## 3. Bagian 2 (Dhani): Manajemen Data Siswa (`tambahSiswa`, `editSiswa`, `hapusSiswa`)

### 3.1 `tambahSiswa(data, jumlah)`

```mermaid
flowchart TD
    A1(["Mulai tambahSiswa()"]) --> A2{"jumlah >= MAX_SISWA (100)?"}
    A2 -->|Ya| A3["Cetak data siswa penuh"] --> AFail(["return false"])

    A2 -->|Tidak| A4["s.nis = bacaString('NIS')"]
    A4 --> A5{"s.nis kosong (EOF)?"}
    A5 -->|Ya| AFail

    A5 -->|Tidak| A6{"nisSudahAda(data, jumlah, s.nis)?"}
    A6 -->|Ya| A7["Cetak NIS sudah terdaftar"] --> AFail

    A6 -->|Tidak| A8["Baca s.nama dan s.kelas via bacaString()"]
    A8 --> A9{"nama atau kelas kosong?"}
    A9 -->|Ya| AFail

    A9 -->|Tidak| A10["Loop i = 0 s.d. 4: s.nilai[i] = bacaDouble(0, 100)"]
    A10 --> A11["Set rata=0, grade=' ', status='', data[jumlah]=s, jumlah++"]
    A11 --> A12["Cetak Data siswa berhasil ditambahkan"]
    A12 --> AOk(["return true"])
```

### 3.2 `editSiswa(data, jumlah)` & `hapusSiswa(data, jumlah)`

```mermaid
flowchart LR
    subgraph Edit["editSiswa(data, jumlah)"]
        E1(["Mulai"]) --> E2{"jumlah <= 0?"}
        E2 -->|Ya| E3["Cetak Belum ada data"] --> EFail(["return false"])
        E2 -->|Tidak| E4["cariNIS = bacaString()"]
        E4 --> E5["Loop i = 0 s.d. jumlah-1 cari data[i].nis == cariNIS"]
        E5 --> E6{"Ditemukan?"}
        E6 -->|Tidak| E7["Cetak NIS tidak ditemukan"] --> EFail
        E6 -->|Ya| E8["Input namaBaru, kelasBaru, & 5 nilai baru (0-100)"]
        E8 --> E9(["Simpan perubahan & return true"])
    end

    subgraph Hapus["hapusSiswa(data, jumlah)"]
        H1(["Mulai"]) --> H2{"jumlah <= 0?"}
        H2 -->|Ya| H3["Cetak Belum ada data"] --> HFail(["return false"])
        H2 -->|Tidak| H4["cariNIS = bacaString()"]
        H4 --> H5["Loop i = 0 s.d. jumlah-1 cari data[i].nis == cariNIS"]
        H5 --> H6{"Ditemukan?"}
        H6 -->|Tidak| H7["Cetak NIS tidak ditemukan"] --> HFail
        H6 -->|Ya| H8["Konfirmasi bacaInt(0, 1)"]
        H8 --> H9{"Konfirmasi == 1?"}
        H9 -->|Tidak| H10["Cetak Penghapusan dibatalkan"] --> HFail
        H9 -->|Ya| H11["Geser data[j] = data[j+1], jumlah--"]
        H11 --> H12(["Cetak berhasil dihapus & return true"])
    end
```

---

## 4. Bagian 3 (Cheya): Perhitungan Nilai, Grade, Status & Remedial

```mermaid
flowchart TD
    subgraph Hitung["hitungSemua() & hitungRata(Siswa *s)"]
        C1(["Mulai hitungSemua()"]) --> C2["Set i = 0"]
        C2 --> C3{"i < jumlah?"}
        C3 -->|Tidak| C9(["Selesai"])
        C3 -->|Ya| C4["Panggil hitungRata(&data[i]): akses s->nilai[0..4] lewat pointer"]
        C4 --> C5["s->rata = total / JUMLAH_MAPEL"]
        C5 --> C6{"tentukanGrade(rata)"}
        C6 -->|85 ke atas| G1["grade = 'A'"]
        C6 -->|75 s.d. 84.99| G2["grade = 'B'"]
        C6 -->|65 s.d. 74.99| G3["grade = 'C'"]
        C6 -->|55 s.d. 64.99| G4["grade = 'D'"]
        C6 -->|di bawah 55| G5["grade = 'E'"]
        G1 --> C7
        G2 --> C7
        G3 --> C7
        G4 --> C7
        G5 --> C7
        C7{"rata >= kkm?"}
        C7 -->|Ya| S1["status = 'LULUS'"]
        C7 -->|Tidak| S2["status = 'TIDAK LULUS'"]
        S1 --> C8["i++"]
        S2 --> C8
        C8 --> C3
    end

    subgraph Remedial["tampilRemedial(data, jumlah, kkmMapel)"]
        R1(["Mulai"]) --> R2{"jumlah <= 0?"}
        R2 -->|Ya| R3["Cetak Belum ada data siswa"] --> R9(["Selesai"])
        R2 -->|Tidak| R4["Loop setiap siswa i dan setiap mapel j = 0..4"]
        R4 --> R5{"data[i].nilai[j] < kkmMapel[j]?"}
        R5 -->|Ya| R6["Tambahkan nama mapel, nilai, dan KKM ke daftar remedial siswa"]
        R5 -->|Tidak| R7["Lanjut mapel/siswa berikutnya"]
        R6 --> R7
        R7 --> R8["Cetak daftar siswa remedial (atau info tidak ada yang remedial)"] --> R9
    end
```

---

## 5. Bagian 4 (Sabah): Statistik Rekursif & Ranking Siswa

```mermaid
flowchart TD
    subgraph Rekursi["Contoh Pola Rekursif: indeksTertinggi(data, n)"]
        K1(["Mulai indeksTertinggi(data, n)"]) --> K2{"n <= 0?"}
        K2 -->|Ya| K3(["return -1"])
        K2 -->|Tidak| K4{"n == 1?"}
        K4 -->|Ya| K5(["return 0 (basis)"])
        K4 -->|Tidak| K6["idx = indeksTertinggi(data, n - 1)"]
        K6 --> K7{"data[n-1].rata > data[idx].rata?"}
        K7 -->|Ya| K8(["return n - 1"])
        K7 -->|Tidak| K9(["return idx"])
    end

    subgraph StatDanRank["tampilStatistik() & tampilRanking()"]
        T1(["Mulai tampilStatistik()"]) --> T2{"jumlah <= 0?"}
        T2 -->|Ya| T3(["Cetak Belum ada data & return"])
        T2 -->|Tidak| T4["Hitung rataKelas = jumlahRata(data, jumlah) / jumlah"]
        T4 --> T5["Cari tinggi = indeksTertinggi(), rendah = indeksTerendah(), & hitung jumlahLulus"]
        T5 --> T6["Cetak statistik lalu panggil tampilTertinggiPerMapel() (rekursif per mapel)"]
        T6 --> T7(["Selesai"])

        B1(["Mulai tampilRanking()"]) --> B2{"jumlah <= 0?"}
        B2 -->|Ya| B3(["Cetak Belum ada data & return"])
        B2 -->|Tidak| B4["Salin data[] ke salinan[] agar urutan asli aman"]
        B4 --> B5["Bubble Sort menurun berdasarkan salinan[j].rata < salinan[j+1].rata"]
        B5 --> B6["Cetak tabel Rank, NIS, Nama, Rata, Grade pakai cetakKolom() & potongTeks()"]
        B6 --> B7(["Selesai"])
    end
```

---

## 6. Bagian 5 (Anggota 5): File I/O, Tabel Output, Pencarian & Ekspor Laporan

### 6.1 `bacaFile(data, jumlah, namaFile)` & `simpanFile(data, jumlah, namaFile)`

```mermaid
flowchart TD
    subgraph Baca["bacaFile(data, jumlah, namaFile)"]
        F1(["Mulai bacaFile()"]) --> F2["Buka ifstream in(namaFile)"]
        F2 --> F3{"File berhasil dibuka?"}
        F3 -->|Tidak| F4(["return false (mulai data kosong)"])
        F3 -->|Ya| F5["Set jumlah = 0, barisDilewati = 0"]
        F5 --> F6{"getline(in, baris) dan jumlah < MAX_SISWA?"}
        F6 -->|Tidak| F12["Tutup file; jika barisDilewati > 0 tampilkan catatan"]
        F12 --> F13(["return true"])

        F6 -->|Ya| F7{"Baris kosong setelah pangkas()?"}
        F7 -->|Ya| F6
        F7 -->|Tidak| F8{"pecahBaris(baris, bagian, 8) == 8?"}
        F8 -->|Tidak| FSkip["barisDilewati++"] --> F6
        F8 -->|Ya| F9["pangkas() tiap kolom; cek NIS/Nama/Kelas non-kosong & NIS unik"]
        F9 --> F10{"Lolos cek teks & semua 5 nilai valid (0..100)?"}
        F10 -->|Tidak| FSkip
        F10 -->|Ya| F11["Simpan ke data[jumlah], jumlah++"] --> F6
    end

    subgraph Simpan["simpanFile(data, jumlah, namaFile)"]
        W1(["Mulai simpanFile()"]) --> W2["Buka ofstream out(namaFile)"]
        W2 --> W3{"File berhasil dibuka?"}
        W3 -->|Tidak| W4(["return false"])
        W3 -->|Ya| W5["Loop i = 0..jumlah-1: tulis NIS, Nama, Kelas, n1..n5 dipisah tanda pipa"]
        W5 --> W6["Cek sukses = !out.fail() lalu tutup file"]
        W6 --> W7(["return sukses"])
    end
```

### 6.2 `tampilTabel()`, `cariSiswa()` & `eksporLaporan()`

```mermaid
flowchart LR
    subgraph Cari["cariSiswa(data, jumlah)"]
        P1(["Mulai"]) --> P2{"jumlah <= 0?"}
        P2 -->|Ya| P3["Cetak Belum ada data"] --> P8(["Selesai"])
        P2 -->|Tidak| P4["kata = keKecil(bacaString('Nama / NIS'))"]
        P4 --> P5["Loop i = 0..jumlah-1: cek cocokNama atau cocokNIS pakai find()"]
        P5 --> P6{"ketemu > 0?"}
        P6 -->|Ya| P7["Cetak header (sekali) & baris yang cocok + jumlah ketemu"] --> P8
        P6 -->|Tidak| P9["Cetak Tidak ditemukan siswa yang cocok"] --> P8
    end

    subgraph Laporan["eksporLaporan(data, jumlah, kkm, kkmMapel, namaFile)"]
        L1(["Mulai"]) --> L2{"jumlah <= 0?"}
        L2 -->|Ya| L3(["return false"])
        L2 -->|Tidak| L4["Buka ofstream out(namaFile)"]
        L4 --> L5["Ambil waktu sistem via dapatkanTanggalWaktu() (header ctime)"]
        L5 --> L6["Tulis tabel (buatGarisTabel, buatHeaderTabel, buatBarisTabel)"]
        L6 --> L7["Tulis ringkasan statistik & daftar remedial lalu tutup file"]
        L7 --> L8(["return !out.fail()"])
    end
```
