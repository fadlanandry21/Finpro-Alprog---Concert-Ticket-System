# Sistem Tiket Konser

**Mata Kuliah:** Algorithm and Programming \
**Project:** Sistem Tiket Konser \

Sistem Tiket Konser adalah aplikasi berbasis terminal yang dibuat
menggunakan bahasa C untuk mengelola pemesanan tiket konser. Sistem
memiliki dua role, yaitu **User** dan **Admin**. User dapat melakukan
pemesanan tanpa login, sedangkan Admin wajib login untuk mengelola
kategori, harga, stok tiket, dan data pemesan.

Data aplikasi disimpan secara lokal menggunakan file handling C.

------------------------------------------------------------------------

## Daftar Isi

1.  [Gambaran Umum](#gambaran-umum)
2.  [Tujuan Project](#tujuan-project)
3.  [Role dan Hak Akses](#role-dan-hak-akses)
4.  [Fitur Sistem](#fitur-sistem)
5.  [Kategori dan Harga Tiket](#kategori-dan-harga-tiket)
6.  [Workflow Sistem](#workflow-sistem)
7.  [Struktur Data](#struktur-data)
8.  [Penyimpanan Data](#penyimpanan-data)
9.  [Daftar Function](#daftar-function)
10. [Pembagian Tugas](#pembagian-tugas)
11. [Struktur Folder](#struktur-folder)
12. [Kebutuhan dan Cara Menjalankan](#kebutuhan-dan-cara-menjalankan)
13. [Aturan Bisnis dan Validasi](#aturan-bisnis-dan-validasi)
14. [Rencana Pengerjaan](#rencana-pengerjaan)
15. [Pengujian](#pengujian)
16. [Dokumentasi dan Pengumpulan](#dokumentasi-dan-pengumpulan)
17. [Tim Pengembang](#tim-pengembang)

------------------------------------------------------------------------

## Gambaran Umum

Aplikasi menyediakan proses pemesanan tiket dan pengelolaan data konser
melalui menu terminal. User dapat melihat kategori, harga, dan
ketersediaan tiket, lalu membuat pesanan. Admin memiliki akses khusus
setelah login untuk mengelola kategori tiket, harga, stok, dan seluruh
data pemesan.

Project menerapkan konsep dasar pemrograman C:

-   `struct` untuk merepresentasikan data tiket, kategori, dan akun
    admin.
-   Array of struct untuk menyimpan data selama program berjalan.
-   Function untuk membagi program menjadi modul.
-   Percabangan dan perulangan untuk mengatur alur.
-   File handling untuk membaca dan menyimpan data.
-   Searching dan sorting untuk menemukan serta mengurutkan pesanan.
-   Validasi input, harga, jumlah, dan stok.

## Tujuan Project

1.  Menerapkan konsep algoritma dan pemrograman menggunakan bahasa C.
2.  Mengimplementasikan operasi Create, Read, Update, dan Delete (CRUD).
3.  Menerapkan sistem autentikasi sederhana untuk Admin.
4.  Menerapkan pengelolaan kategori, harga, dan stok tiket.
5.  Mengimplementasikan linear search, binary search, dan sorting.
6.  Memahami penyimpanan data secara permanen menggunakan file teks.
7.  Mengembangkan program secara kolaboratif dengan pembagian modul dan
    function.

## Role dan Hak Akses

Sistem memiliki dua role dengan hak akses berbeda.

### User

User tidak perlu login. User hanya dapat mengakses fitur pemesanan dan
informasi pesanan miliknya.

-   Melihat daftar kategori tiket.
-   Melihat harga dan stok yang tersedia.
-   Membuat pesanan tiket.
-   Melihat detail pesanan sendiri menggunakan ID pesanan.

User **tidak dapat** melihat seluruh data pemesan, mengubah harga,
mengatur stok, atau mengelola kategori.

### Admin

Admin wajib memasukkan username dan password yang valid sebelum masuk ke
Admin Dashboard.

-   Login dan logout.
-   Melihat dashboard dan ringkasan penjualan.
-   Menambahkan kategori tiket.
-   Mengubah nama kategori dan harga tiket.
-   Menghapus kategori dengan pemeriksaan agar kategori yang masih
    digunakan pesanan tidak terhapus sembarangan.
-   Menambah atau mengurangi quantity/stok tiket.
-   Melihat seluruh data pemesan dan pesanan.
-   Mengubah data pesanan.
-   Membatalkan pesanan setelah konfirmasi.
-   Mencari pesanan berdasarkan ID atau nama.
-   Mengurutkan pesanan berdasarkan ID, nama, atau total harga.

> **Batasan akses:** Fitur pengelolaan kategori, stok, harga, dan
> seluruh data pemesan hanya tersedia bagi Admin. User hanya dapat
> melihat detail pesanannya sendiri.

## Fitur Sistem

  -----------------------------------------------------------------------
  Fitur                   Hak akses               Deskripsi
  ----------------------- ----------------------- -----------------------
  Lihat kategori          User, Admin             Menampilkan nama
                                                  kategori, harga, dan
                                                  stok.

  Create order            User                    Membuat pesanan tiket.

  Lihat pesanan sendiri   User                    Melihat detail pesanan
                                                  berdasarkan ID pesanan.

  Admin login/logout      Admin                   Memverifikasi identitas
                                                  Admin dan mengakhiri
                                                  sesi.

  Create category         Admin                   Menambahkan kategori
                                                  tiket baru.

  Update category         Admin                   Mengubah nama kategori
                                                  atau harga.

  Delete category         Admin                   Menghapus kategori yang
                                                  tidak sedang digunakan.

  Manage stock            Admin                   Mengatur quantity/stok
                                                  tiket.

  Read all orders         Admin                   Melihat seluruh data
                                                  pemesan dan pesanan.

  Update order            Admin                   Mengubah data pesanan.

  Delete/cancel order     Admin                   Membatalkan pesanan dan
                                                  mengembalikan stok.

  Search                  Admin                   Mencari pesanan
                                                  berdasarkan ID atau
                                                  nama.

  Sorting                 Admin                   Mengurutkan pesanan
                                                  berdasarkan ID, nama,
                                                  atau total.

  Sales summary           Admin                   Melihat ringkasan
                                                  jumlah pesanan dan
                                                  nilai penjualan.

  File handling           Sistem                  Memuat dan menyimpan
                                                  data secara lokal.
  -----------------------------------------------------------------------

## Kategori dan Harga Tiket

Harga berikut merupakan data kategori awal atau contoh saat sistem
pertama kali diinisialisasi.

    ID Kategori Kategori     Harga per Tiket
  ------------- ---------- -----------------
              1 VIP              Rp1.500.000
              2 Festival           Rp900.000
              3 Tribune            Rp500.000

Admin dapat menambahkan kategori baru, mengubah nama dan harga, serta
mengatur stok setiap kategori. Karena kategori dapat dikelola secara
dinamis, implementasi sebaiknya menggunakan array kategori dengan
kapasitas maksimum yang disepakati kelompok, bukan menganggap jumlah
kategori selalu tiga.

## Workflow Sistem

### A. Workflow utama

``` text
START
  |
  v
Load Data (kategori, stok, pesanan, akun Admin)
  |
  v
Welcome Screen
  |
  v
Pilih Role
  |
  +-----------------------------+
  |                             |
  v                             v
USER                          ADMIN
  |                             |
  v                             v
User Menu                   Admin Login
  |                             |
  |                         Validasi Login
  |                             |
  |                     +-------+-------+
  |                     |               |
  |                   Gagal           Berhasil
  |                     |               |
  |                 Login Ulang         v
  |                                Admin Dashboard
  |                                     |
  |                                Admin Menu
  |                                     |
  |                          Kelola Kategori / Stok
  |                          Kelola Data Pemesan
  |                          Search / Sorting
  |                          Ringkasan Penjualan
  |                                     |
  |                                  Logout
  |                                     |
  +------------------+------------------+
                     |
                  Keluar
                     |
                     v
                  Save Data
                     |
                     v
                    END
```

### B. Workflow User --- Pemesanan Tiket

``` text
User Menu
   |
   v
Lihat Kategori, Harga, dan Stok
   |
   v
Pilih Kategori
   |
   v
Masukkan Nama dan Jumlah Tiket
   |
   v
Validasi Input dan Stok
   |
   +---- Stok tidak cukup ----> Tampilkan Pesan Error
   |                                  |
   |                                  v
   |                            Kembali ke Menu
   |
   v
Hitung Total Harga
   |
   v
Buat ID Pesanan
   |
   v
Simpan Pesanan dan Kurangi Stok
   |
   v
Tampilkan Bukti Pesanan dan ID
   |
   v
Kembali ke User Menu
```

### C. Workflow Admin --- Login

``` text
Pilih Admin
   |
   v
Masukkan Username dan Password
   |
   v
Validasi Kredensial
   |
   +---- Tidak Valid ----> Tampilkan Pesan Gagal
   |                             |
   |                             v
   |                        Login Ulang
   |
   v
Login Berhasil
   |
   v
Admin Dashboard
   |
   v
Admin Menu
```

Sistem sebaiknya membatasi jumlah percobaan login, misalnya tiga kali.
Setelah batas tercapai, program mengembalikan pengguna ke pemilihan role
atau menu awal.

### D. Workflow Admin --- Mengelola Kategori dan Stok

``` text
Admin Dashboard
   |
   v
Kelola Kategori dan Stok
   |
   +--> Tambah Kategori
   |       |
   |       v
   |    Input Nama, Harga, Stok Awal
   |       |
   |       v
   |    Validasi dan Simpan Kategori
   |
   +--> Ubah Kategori / Harga
   |       |
   |       v
   |    Pilih Kategori
   |       |
   |       v
   |    Ubah Data dan Simpan
   |
   +--> Atur Quantity / Stok
   |       |
   |       v
   |    Pilih Kategori
   |       |
   |       v
   |    Masukkan Stok Baru
   |       |
   |       v
   |    Validasi dan Simpan
   |
   +--> Hapus Kategori
           |
           v
       Periksa Pesanan yang Menggunakan Kategori
           |
           v
       Hapus Jika Aman
```

### E. Workflow Admin --- Mengelola Data Pemesan

``` text
Admin Dashboard
   |
   v
Kelola Data Pemesan
   |
   +--> Lihat Seluruh Pesanan
   |
   +--> Cari Pesanan (ID / Nama)
   |
   +--> Urutkan Pesanan (ID / Nama / Total)
   |
   +--> Ubah Pesanan
   |       |
   |       v
   |    Periksa Data dan Stok
   |       |
   |       v
   |    Hitung Ulang Total
   |       |
   |       v
   |    Simpan Perubahan
   |
   +--> Batalkan Pesanan
           |
           v
       Konfirmasi Pembatalan
           |
           v
       Kembalikan Stok
           |
           v
       Hapus Pesanan dan Simpan
```

## Struktur Data

Struktur utama pesanan mengikuti kesepakatan awal kelompok:

``` c
struct Tiket {
    int id;
    char nama[50];
    int kategori;
    int jumlah;
    long long total;
};
```

Keterangan:

  Atribut      Tipe data     Keterangan
  ------------ ------------- ----------------------------
  `id`         `int`         ID unik pesanan.
  `nama`       `char[50]`    Nama pemesan.
  `kategori`   `int`         ID kategori tiket.
  `jumlah`     `int`         Jumlah tiket yang dipesan.
  `total`      `long long`   Total harga pesanan.

Kategori perlu disimpan terpisah agar Admin dapat menambah dan mengubah
kategori secara dinamis:

``` c
struct Kategori {
    int id;
    char nama[30];
    long long harga;
    int stok;
};
```

Data akun Admin dapat direpresentasikan dengan struktur sederhana:

``` c
struct Admin {
    char username[30];
    char password[50];
};
```

Contoh deklarasi array:

``` c
#define MAX_TIKET 1000
#define MAX_KATEGORI 50

struct Tiket tickets[MAX_TIKET];
struct Kategori categories[MAX_KATEGORI];

int totalPesanan = 0;
int totalKategori = 0;
```

Kapasitas array dapat disesuaikan. Semua anggota harus menggunakan
deklarasi struct, nama variabel global, dan batas kapasitas yang sama.

## Penyimpanan Data

Data disimpan secara lokal menggunakan file handling C. Sistem tidak
menggunakan browser Local Storage atau database eksternal.

Rancangan file:

  -----------------------------------------------------------------------
  File                                Isi
  ----------------------------------- -----------------------------------
  `tickets.txt`                       Data pesanan, kategori, harga,
                                      stok, dan metadata ID.

  `admin.txt`                         Kredensial Admin untuk proses
                                      login.
  -----------------------------------------------------------------------

Contoh format `tickets.txt`:

``` text
M|1002
C|1|VIP|1500000|98
C|2|Festival|900000|200
C|3|Tribune|500000|300
O|1001|Nama Pemesan|1|2|3000000
```

Keterangan:

-   `M`: metadata, misalnya ID pesanan berikutnya.
-   `C`: kategori, harga, dan stok.
-   `O`: data pesanan.

Contoh format `admin.txt` untuk prototipe pembelajaran:

``` text
admin|password
```

Format tersebut hanya contoh. Kredensial awal harus ditetapkan oleh
kelompok dan tidak boleh diasumsikan sebagai akun produksi.

**Catatan keamanan:** Penyimpanan password dalam teks biasa hanya layak
untuk demonstrasi tugas dasar. Jangan gunakan password pribadi. Sistem
nyata seharusnya menyimpan password dalam bentuk hash, bukan teks biasa.

Function file handling yang digunakan:

  Function                 Kegunaan
  ------------------------ ---------------
  `fopen()`                Membuka file.
  `fclose()`               Menutup file.
  `fgets()` / `fscanf()`   Membaca data.
  `fprintf()`              Menulis data.

Pastikan format yang digunakan `loadData()` dan `saveData()` sama. Jika
menggunakan `|` sebagai pemisah, validasi nama agar tidak mengandung
karakter tersebut.

## Daftar Function

### Anggota 1 --- Struktur Data, File, Create, Read

  -----------------------------------------------------------------------
  Function                            Tanggung jawab
  ----------------------------------- -----------------------------------
  `loadData()`                        Membaca kategori, stok, metadata,
                                      dan pesanan dari file.

  `saveData()`                        Menulis kategori, stok, metadata,
                                      dan pesanan ke file.

  `generateId()`                      Menghasilkan ID pesanan unik.

  `createOrder()`                     Menambahkan pesanan baru.

  `readOrders()`                      Menampilkan seluruh pesanan untuk
                                      Admin.

  `readOrderById()`                   Menampilkan detail pesanan
                                      berdasarkan ID untuk User.
  -----------------------------------------------------------------------

Alur kerja: sepakati struct dan format file → load dan save → generate
ID → Create dan Read → tes.

Materi presentasi: `struct`, `fopen()`, `fclose()`, `fscanf()`,
`fprintf()`.

### Anggota 2 --- Update, Delete, Stok, Kategori, dan Logika

  -----------------------------------------------------------------------
  Function                            Tanggung jawab
  ----------------------------------- -----------------------------------
  `updateOrder()`                     Mengubah data pesanan.

  `deleteOrder()`                     Membatalkan pesanan setelah
                                      konfirmasi.

  `cekStok()`                         Memeriksa ketersediaan stok
                                      kategori.

  `hitungTotal()`                     Menghitung harga dikali jumlah
                                      tiket.

  `inputAngka()`                      Memvalidasi angka dan rentang
                                      input.

  `inputNama()`                       Memvalidasi nama tidak kosong.

  `addCategory()`                     Menambahkan kategori tiket.

  `updateCategory()`                  Mengubah nama atau harga kategori.

  `deleteCategory()`                  Menghapus kategori jika tidak
                                      sedang digunakan pesanan.

  `manageStock()`                     Mengatur quantity/stok tiket.
  -----------------------------------------------------------------------

Alur kerja: aturan harga dan stok → validasi → perhitungan → Update dan
Delete pesanan → pengelolaan kategori dan stok → tes.

Materi presentasi: percabangan, perulangan, validasi, perhitungan, dan
penghapusan elemen array.

### Anggota 3 --- Menu, Login, Searching, Sorting, Integrasi

  -----------------------------------------------------------------------
  Function                            Tanggung jawab
  ----------------------------------- -----------------------------------
  `main()`                            Mengatur alur utama program.

  `showWelcome()`                     Menampilkan identitas kelompok.

  `showRoleMenu()`                    Menampilkan pilihan User atau
                                      Admin.

  `showUserMenu()`                    Menampilkan menu User.

  `showAdminMenu()`                   Menampilkan menu Admin.

  `adminLogin()`                      Memvalidasi username dan password
                                      Admin.

  `adminLogout()`                     Mengakhiri sesi Admin.

  `sortById()`                        Mengurutkan pesanan berdasarkan ID.

  `findIndexById()`                   Binary search berdasarkan ID
                                      setelah data terurut.

  `searchByName()`                    Linear search berdasarkan nama.

  `sortByName()`                      Mengurutkan nama A--Z.

  `sortByTotal()`                     Mengurutkan total harga.
  -----------------------------------------------------------------------

Alur kerja: desain menu dan role → main → login → Search dan Sort →
integrasi → tes.

Materi presentasi: bubble sort, binary search, linear search, `switch`,
dan autentikasi sederhana.

## Pembagian Tugas

  ------------------------------------------------------------------------------------------
  Anggota                 Fokus pekerjaan         Nama / NIM
  ----------------------- ----------------------- ------------------------------------------
  Anggota 1               Struktur data, file,    \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
                          Create, Read            

  Anggota 2               Update, Delete, stok,   \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
                          kategori, perhitungan,  
                          validasi                

  Anggota 3               Menu, login, tampilan,  \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
                          Searching, Sorting,     
                          integrasi               
  ------------------------------------------------------------------------------------------

### Aturan Integrasi

1.  Seluruh anggota menggunakan `struct Tiket` dan `struct Kategori`
    yang sama.
2.  Seluruh anggota menyepakati nama function, parameter, tipe
    kembalian, dan variabel global sebelum integrasi.
3.  Anggota 1 menyediakan function `loadData()`, `saveData()`, dan
    struktur data lebih awal.
4.  Anggota 2 menyediakan `cekStok()`, `hitungTotal()`, dan function
    validasi agar dapat digunakan saat Create maupun Update.
5.  Anggota 2 menggunakan `findIndexById()` dari Anggota 3.
6.  Binary search hanya digunakan setelah array diurutkan berdasarkan
    ID.
7.  Saat Update, stok pesanan lama harus diperhitungkan terlebih dahulu
    agar tidak terjadi pengurangan stok ganda.
8.  Saat Delete, stok pesanan yang dibatalkan harus dikembalikan.
9.  Perubahan kategori, harga, stok, dan pesanan harus disimpan ke file.
10. Menu User tidak boleh memanggil function pengelolaan Admin.
11. Function pengelolaan Admin hanya boleh dijalankan setelah
    `adminLogin()` berhasil.
12. Saat kategori dihapus, pastikan tidak ada pesanan aktif yang masih
    menggunakan kategori tersebut.

## Struktur Folder

``` text
Sistem-Tiket-Konser/
|
|-- README.md
|-- main.c
|-- ticket.h
|-- tickets.txt
|-- admin.txt
|
|-- src/
|   |-- data.c
|   |-- create_read.c
|   |-- update_delete.c
|   |-- validation.c
|   |-- category.c
|   |-- authentication.c
|   |-- menu.c
|   |-- search.c
|   |-- sorting.c
|
|-- docs/
|   |-- workflow.png
|   |-- flowchart.png
|   |-- screenshots/
|
|-- report/
|   |-- laporan.pdf
|
|-- video/
    |-- presentasi.mp4
```

Struktur di atas merupakan usulan. Jika source code dipisah menjadi
beberapa file, gunakan header file untuk deklarasi struct, global
variable yang diperlukan, dan prototype function.

## Kebutuhan dan Cara Menjalankan

### Kebutuhan

-   Compiler bahasa C, misalnya GCC.
-   Terminal atau command prompt.
-   Text editor atau IDE, misalnya Visual Studio Code.

### Compile

Jika source code berada dalam satu file:

``` bash
gcc main.c -o concert_ticket
```

Linux/macOS:

``` bash
./concert_ticket
```

Windows:

``` bash
concert_ticket.exe
```

Jika source code dipisah menjadi beberapa file:

``` bash
gcc main.c src/data.c src/create_read.c src/update_delete.c src/validation.c src/category.c src/authentication.c src/menu.c src/search.c src/sorting.c -o concert_ticket
```

Sesuaikan perintah compile dengan file `.c` yang benar-benar digunakan.
Pastikan hanya ada satu definisi `main()`.

## Aturan Bisnis dan Validasi

1.  User dapat melakukan pemesanan tanpa login.

2.  Admin wajib login sebelum mengakses fitur pengelolaan.

3.  Nama pemesan tidak boleh kosong.

4.  Kategori harus tersedia dan aktif.

5.  Harga tiket dan stok tidak boleh bernilai negatif.

6.  Jumlah tiket yang dipesan harus lebih dari nol.

7.  Pesanan tidak boleh melebihi stok yang tersedia.

8.  Total harga dihitung dengan rumus:

    ``` text
    Total = Harga Tiket x Jumlah Tiket
    ```

9.  ID pesanan harus unik dan tidak digunakan kembali.

10. Saat pesanan dibuat, stok kategori dikurangi sesuai jumlah pesanan.

11. Saat pesanan dibatalkan, stok dikembalikan.

12. Saat pesanan diubah, stok lama dan stok baru harus diperhitungkan
    secara benar.

13. Kategori yang masih digunakan oleh pesanan tidak boleh dihapus tanpa
    penanganan data yang jelas.

14. User hanya boleh melihat detail pesanan berdasarkan ID, bukan
    seluruh data pemesan.

15. Data harus dimuat ketika program dimulai dan disimpan setelah
    perubahan serta ketika program keluar.

16. Kredensial Admin tidak boleh ditampilkan pada menu publik.

## Rencana Pengerjaan

  -----------------------------------------------------------------------
  Tanggal                             Target
  ----------------------------------- -----------------------------------
  5--6 Desember 2026                  Menyepakati struct, format file,
                                      role, hak akses, aturan stok,
                                      harga, dan workflow.

  7--8 Desember 2026                  Mengembangkan load, save, generate
                                      ID, validasi, stok, perhitungan,
                                      menu awal, dan login Admin.

  9--10 Desember 2026                 Mengembangkan Create, Read, Update,
                                      Delete, kategori, Search, dan
                                      Sorting.

  11--12 Desember 2026                Integrasi seluruh modul dan
                                      pengujian bersama.

  13--15 Desember 2026                Menyusun laporan project.

  16 Desember 2026                    Merekam video presentasi bagian
                                      masing-masing.

  17 Desember 2026                    Pemeriksaan akhir source code,
                                      laporan, dan video.

  18 Desember 2026                    Batas akhir pengumpulan pukul 23.59
                                      WIB.
  -----------------------------------------------------------------------

## Pengujian

  ------------------------------------------------------------------------
                           No. Skenario              Hasil yang diharapkan
  ---------------------------- --------------------- ---------------------
                             1 Program dijalankan    Data awal
                               tanpa file data       diinisialisasi dan
                                                     file dibuat.

                             2 User memilih role     User Menu tampil
                               User                  tanpa login.

                             3 Admin memasukkan      Admin Dashboard
                               kredensial benar      tampil.

                             4 Admin memasukkan      Akses ditolak dan
                               kredensial salah      pesan error tampil.

                             5 User mencoba membuka  Akses tidak
                               menu Admin            diberikan.

                             6 Admin menambahkan     Kategori tersimpan
                               kategori              dan tampil di daftar.

                             7 Admin mengubah harga  Harga baru tersimpan.
                               kategori              

                             8 Admin mengubah stok   Quantity baru
                                                     tersimpan dan
                                                     tervalidasi.

                             9 User memesan tiket    Pesanan dibuat dan
                               dengan input valid    stok berkurang.

                            10 User memesan melebihi Pesanan ditolak.
                               stok                  

                            11 User melihat pesanan  Detail pesanannya
                               dengan ID valid       tampil.

                            12 Admin melihat seluruh Seluruh data pemesan
                               pesanan               tampil.

                            13 Admin mengubah        Data, total, dan stok
                               pesanan               diperbarui.

                            14 Admin membatalkan     Pesanan dihapus dan
                               pesanan               stok dikembalikan.

                            15 Admin mencari dan     Hasil sesuai
                               mengurutkan pesanan   kriteria.

                            16 Program ditutup dan   Data tetap tersedia.
                               dijalankan kembali    

                            17 Admin logout          Sesi Admin berakhir
                                                     dan dashboard tidak
                                                     lagi dapat diakses.

                            18 Kategori yang masih   Sistem menolak atau
                               dipakai pesanan       meminta penanganan
                               hendak dihapus        pesanan terlebih
                                                     dahulu.
  ------------------------------------------------------------------------

## Dokumentasi dan Pengumpulan

### Laporan

-   Studi kasus: masalah nyata yang melatarbelakangi pembuatan sistem,
    disertai referensi.
-   Penjelasan fitur dan perbedaan hak akses User dan Admin.
-   Penjelasan proses login Admin.
-   Penjelasan struktur data dan file handling.
-   Penjelasan pengelolaan kategori, harga, stok, dan data pemesan.
-   Penjelasan proses perhitungan harga.
-   Workflow dan flowchart sistem.
-   Screenshot Create, Read, Update, Delete, Login, pengelolaan
    kategori, Search, dan Sorting.
-   Screenshot pesan error dan validasi input beserta penjelasannya.
-   Source code dalam bentuk teks.
-   Referensi dan pembagian tugas sesuai pekerjaan sebenarnya.

### Video Presentasi

Setiap anggota merekam penjelasan sesuai tanggung jawab masing-masing.
Presentasi perlu mencakup konsep pemrograman yang digunakan, penjelasan
function, serta demonstrasi fitur yang dibuat.

### Checklist Pengumpulan

-   [ ] Laporan PDF sesuai template.
-   [ ] Source code: Menu, Input, Output, CRUD, File, Searching,
    Sorting, Login, dan pengelolaan kategori/stok.
-   [ ] File data `.txt`.
-   [ ] Video presentasi (boleh berupa tautan YouTube).
-   [ ] PPT jika digunakan.
-   [ ] Tabel pembagian tugas sesuai pekerjaan sebenarnya.
-   [ ] Seluruh anggota memahami kode program.

------------------------------------------------------------------------

## Tim Pengembang

  -------------------------------------------------------------------------------------------------------------
  Peran                   Nama                                       NIM
  ----------------------- ------------------------------------------ ------------------------------------------
  Anggota 1 --- Data,     \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_   \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
  File, Create, Read                                                 

  Anggota 2 --- Update,   \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_   \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
  Delete, Stok, Kategori,                                            
  Logika                                                             

  Anggota 3 --- Menu,     \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_   \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_
  Login, Search, Sort,                                               
  Integrasi                                                          
  -------------------------------------------------------------------------------------------------------------

------------------------------------------------------------------------

**Mata Kuliah:** Algorithm and Programming (COMP6360004)\
**Project:** Sistem Tiket Konser\
**Tahun:** 2026\
**Deadline:** 18 Desember 2026, 23.59 WIB
