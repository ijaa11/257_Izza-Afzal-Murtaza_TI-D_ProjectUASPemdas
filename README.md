# Project UAS Pemdas Kelompok 9 Kelas 2026D

# ClassFund
**Project UAS Pemdas Kelompok 9 Kelas 2026D**

## Deskripsi Proyek

ClassFund merupakan program berbasis C++ yang dirancang untuk membantu bendahara kelas dalam mengelola keuangan kas secara sederhana dan terstruktur. Program ini memungkinkan bendahara untuk mengelola data anggota, membuat periode kas mingguan, mencatat pembayaran anggota, mencatat pengeluaran, serta melihat rekapitulasi keuangan kelas.

## Anggota Kelompok

1. Zaqqy Daffa Pramudya (26051204058)
2. Yoga Sandy Kurniawa (26051204169)
3. Izza Afzal Murtaza (26051204257)
4. Fitri Ramadhani Thikara (26051204267)
5. Kalyca Suganda (26051204268)

## Fitur Program

### 1. Tambah Anggota
Menambahkan anggota kelas dengan memasukkan NIM dan nama anggota.

### 2. Buat Periode Kas Mingguan
Membuat periode pembayaran kas mingguan dengan nominal yang sama untuk seluruh anggota yang terdaftar.

### 3. Catat Pembayaran
Mencatat pembayaran kas anggota berdasarkan NIM. Pembayaran dapat dilakukan secara bertahap selama tidak melebihi total tagihan.

### 4. Catat Pengeluaran
Mencatat pengeluaran kas kelas beserta keterangan dan nominalnya. Pengeluaran tidak dapat melebihi saldo kas yang tersedia.

### 5. Rekap Kas
Menampilkan rekapitulasi keuangan yang meliputi:
- Tagihan masing-masing anggota.
- Jumlah pembayaran anggota.
- Sisa tagihan anggota.
- Total pemasukan.
- Total pengeluaran.
- Saldo kas.
- Riwayat transaksi.


## Library yang Digunakan

| Library | Fungsi |
|---|---|
| `<iostream>` | Mengelola input dan output. |
| `<fstream>` | Membaca dan menulis data ke file. |
| `<ctime>` | Mengambil informasi tanggal dan waktu transaksi. |
| `<string>` | Mengelola data teks. |

## Implementasi Materi Pemrograman Dasar

Program ClassFund menerapkan materi Pemrograman Dasar yang terdiri dari poin wajib dan poin bonus sebagai berikut.

### A. Poin Wajib

| No. | Materi | Implementasi dalam Program |
|---|---|---|
| 1 | Percabangan (`if`, `else`, `switch-case`) | Digunakan untuk menentukan pilihan menu, memvalidasi input NIM, memeriksa nominal pembayaran, serta memastikan pengeluaran tidak melebihi saldo kas. |
| 2 | Perulangan (`for`, `while`, `do-while`) | Digunakan untuk menampilkan menu secara berulang, memproses seluruh data anggota, membaca data transaksi, dan menampilkan riwayat transaksi. |
| 3 | Array | Digunakan untuk menyimpan kumpulan data anggota melalui `anggota[100]` dan data transaksi melalui `transaksi[10000]`. |
| 4 | Fungsi | Digunakan untuk membagi program menjadi beberapa bagian berdasarkan tugasnya, seperti `tambahAnggota()`, `catatPembayaran()`, `catatPengeluaran()`, dan `rekapKas()`. |
| 5 | File Handling (`<fstream>`) | Digunakan untuk menyimpan dan membaca data secara permanen melalui file `anggota.txt` dan `transaksi.txt`, menggunakan `ofstream` dan `ifstream`. |

### B. Poin Bonus

| No. | Materi | Implementasi dalam Program |
|---|---|---|
| 1 | Struct | Digunakan untuk mengelompokkan beberapa atribut yang saling berkaitan. Diterapkan melalui `struct Anggota` untuk menyimpan data anggota dan `struct Transaksi` untuk menyimpan data transaksi. |
| 2 | Pointer | Digunakan dalam fungsi `ambilWaktu()` melalui deklarasi `tm *waktu` untuk menerima dan mengakses data waktu yang dikembalikan oleh fungsi `localtime()`. |
| 3 | Rekursif | Digunakan dalam fungsi `totalTagihan()` dan `totalDibayar()` untuk menghitung total tagihan serta total pembayaran anggota secara rekursif. |


## Tujuan Proyek

Proyek ini dibuat sebagai bentuk penerapan materi Pemrograman Dasar dalam membangun sebuah program sederhana yang dapat membantu proses pengelolaan kas kelas secara lebih efektif, terstruktur, dan mudah digunakan.

---

**Project UAS Pemrograman Dasar**  
**Kelompok 9 – Kelas 2026D**