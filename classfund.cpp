#include <iostream>
#include <fstream>
#include <ctime>
#include <string>

using namespace std;

// 1. STRUKTUR DATA
struct Anggota {
    string nim, nama;
    long long tagihan, dibayar;
};

struct Transaksi {
    string jenis, nim, keterangan;
    long long nominal;
    string tanggal, jam;
};

// 2. VARIABEL GLOBAL
Anggota anggota[100];
Transaksi transaksi[10000];

int jumlahAnggota = 0;
int jumlahTransaksi = 0;

// 3. FUNGSI INPUT
string inputTeks(string pesan) {
    string teks;
    cout << pesan;
    getline(cin, teks);

    for(int i = 0; i < teks.length(); i++) {
        if(teks[i] == '|') {
            teks[i] = '/';
        }
    }

    return teks;
}

long long ubahAngka(string teks) {
    if(teks.empty()) return -1;

    long long angka = 0;
    for(int i = 0; i < teks.length(); i++) {
        if(teks[i] < '0' || teks[i] > '9') {
            return -1;
        }
        int digit = teks[i] - '0';
        if(angka > (9223372036854775807LL - digit) / 10) {
            return -1;
        }
        angka = angka * 10 + digit;
    }
    return angka;
}

long long inputAngka(string pesan) {
    while(true) {
        long long angka = ubahAngka(inputTeks(pesan));
        if(angka >= 0) return angka;
        cout << "Masukkan angka yang valid!\n";
    }
}

// 4. FUNGSI TANGGAL DAN WAKTU
void ambilWaktu(string &tanggal, string &jam) {
    time_t sekarang = time(0);
    tm *waktu = localtime(&sekarang);

    char tgl[20], jm[20];
    strftime(tgl, 20, "%d-%m-%Y", waktu);
    strftime(jm, 20, "%H:%M:%S", waktu);

    tanggal = tgl;
    jam = jm;
}
// 5. FUNGSI TABEL
void garis(int panjang) {
    for(int i = 0; i < panjang; i++) {
        cout << "-";
    }
    cout << endl;
}

void kolom(string teks, int lebar) {
    if(teks.length() > lebar) {
        teks = teks.substr(0, lebar);
    }
    cout << "| " << teks;
    for(int i = teks.length(); i < lebar; i++) {
        cout << " ";
    }
    cout << " ";
}

void akhirBaris() {
    cout << "|" << endl;
}

// 6. PENYIMPANAN DATA
void simpanData() {
    ofstream f1("anggota.txt");
    for(int i = 0; i < jumlahAnggota; i++) {
        f1 << anggota[i].nim << "|"
           << anggota[i].nama << "|"
           << anggota[i].tagihan << "|"
           << anggota[i].dibayar << endl;
    }
    f1.close();
    ofstream f2("transaksi.txt");
    for(int i = 0; i < jumlahTransaksi; i++) {
        f2 << transaksi[i].jenis << "|"
           << transaksi[i].nim << "|"
           << transaksi[i].keterangan << "|"
           << transaksi[i].nominal << "|"
           << transaksi[i].tanggal << "|"
           << transaksi[i].jam << endl;
    }
    f2.close();
}

int pecahData(string baris, string data[]) {
    int jumlah = 0;
    size_t posisi;
    while((posisi = baris.find('|')) != string::npos) {
        if(jumlah >= 5) return 0;

        data[jumlah++] = baris.substr(0, posisi);
        baris.erase(0, posisi + 1);
    }
    data[jumlah++] = baris;
    return jumlah;
}

void muatData() {
    string baris, data[6];
    ifstream f1("anggota.txt");
    while(getline(f1, baris) && jumlahAnggota < 100) {
        if(pecahData(baris, data) == 4) {
            long long tagihan = ubahAngka(data[2]);
            long long dibayar = ubahAngka(data[3]);

            if(tagihan >= 0 && dibayar >= 0 && dibayar <= tagihan) {
                anggota[jumlahAnggota].nim = data[0];
                anggota[jumlahAnggota].nama = data[1];
                anggota[jumlahAnggota].tagihan = tagihan;
                anggota[jumlahAnggota].dibayar = dibayar;
                jumlahAnggota++;
            }
        }
    }

    f1.close();
    ifstream f2("transaksi.txt");
    while(getline(f2, baris) && jumlahTransaksi < 10000) {
        if(pecahData(baris, data) == 6) {
            long long nominal = ubahAngka(data[3]);

            if(nominal >= 0) {
                transaksi[jumlahTransaksi].jenis = data[0];
                transaksi[jumlahTransaksi].nim = data[1];
                transaksi[jumlahTransaksi].keterangan = data[2];
                transaksi[jumlahTransaksi].nominal = nominal;
                transaksi[jumlahTransaksi].tanggal = data[4];
                transaksi[jumlahTransaksi].jam = data[5];
                jumlahTransaksi++;
            }
        }
    }
    f2.close();
}

// 7. FUNGSI PENCARIAN DAN PERHITUNGAN
int cariAnggota(string nim) {
    for(int i = 0; i < jumlahAnggota; i++) {
        if(anggota[i].nim == nim) {
            return i;
        }
    }
    return -1;
}

long long totalTagihan(int index = 0) {
    if(index == jumlahAnggota) return 0;
    return anggota[index].tagihan +
           totalTagihan(index + 1);
}

long long totalDibayar(int index = 0) {
    if(index == jumlahAnggota) return 0;
    return anggota[index].dibayar +
           totalDibayar(index + 1);
}

long long hitungSaldo() {
    long long saldo = 0;
    for(int i = 0; i < jumlahTransaksi; i++) {
        if(transaksi[i].jenis == "MASUK") {
            saldo += transaksi[i].nominal;
        }
        else {
            saldo -= transaksi[i].nominal;
        }
    }
    return saldo;
}

// 8. FUNGSI MENYIMPAN TRANSAKSI
void tambahTransaksi(string jenis, string nim, string keterangan, long long nominal) {
    transaksi[jumlahTransaksi].jenis = jenis;
    transaksi[jumlahTransaksi].nim = nim;
    transaksi[jumlahTransaksi].keterangan = keterangan;
    transaksi[jumlahTransaksi].nominal = nominal;

    ambilWaktu(
        transaksi[jumlahTransaksi].tanggal,
        transaksi[jumlahTransaksi].jam
    );
    jumlahTransaksi++;
}

// 9. TAMBAH ANGGOTA
void tambahAnggota() {
    if(jumlahAnggota >= 100) {
        cout << "Kapasitas anggota penuh!\n";
        return;
    }
    cout << "\n=== TAMBAH ANGGOTA ===\n";
    string nim = inputTeks("NIM  : ");
    if(nim.empty() || cariAnggota(nim) != -1) {
        cout << "NIM kosong atau sudah terdaftar!\n";
        return;
    }

    string nama = inputTeks("Nama : ");

    if(nama.empty()) {
        cout << "Nama tidak boleh kosong!\n";
        return;
    }

    anggota[jumlahAnggota].nim = nim;
    anggota[jumlahAnggota].nama = nama;
    anggota[jumlahAnggota].tagihan = 0;
    anggota[jumlahAnggota].dibayar = 0;

    jumlahAnggota++;

    simpanData();

    cout << "Anggota berhasil ditambahkan!\n";
}

// ==========================================
// 10. BUAT PERIODE KAS MINGGUAN
// ==========================================

void buatPeriode() {
    if(jumlahAnggota == 0) {
        cout << "Tambahkan anggota terlebih dahulu!\n";
        return;
    }

    if(jumlahTransaksi >= 10000) {
        cout << "Kapasitas transaksi penuh!\n";
        return;
    }
    cout << "\n=== BUAT PERIODE KAS MINGGUAN ===\n";
    long long nominal = inputAngka("Kas per anggota: Rp");
    if(nominal <= 0) {
        cout << "Nominal harus lebih dari 0!\n";
        return;
    }
    for(int i = 0; i < jumlahAnggota; i++) {
        if(anggota[i].tagihan > 9223372036854775807LL - nominal) {
            cout << "Nominal terlalu besar!\n";
            return;
        }
    }
    for(int i = 0; i < jumlahAnggota; i++) {
        anggota[i].tagihan += nominal;
    }
    string tanggal, jam;
    ambilWaktu(tanggal, jam);
    simpanData();
    cout << "\nPeriode kas berhasil dibuat!\n";
    cout << "Tanggal : " << tanggal << endl;
    cout << "Nominal : Rp" << nominal << endl;
    cout << "Jumlah anggota: " << jumlahAnggota << endl;
}

// 11. CATAT PEMBAYARAN
void catatPembayaran() {
    cout << "\n=== CATAT PEMBAYARAN ===\n";
    string nim = inputTeks("Masukkan NIM: ");
    int index = cariAnggota(nim);
    if(index == -1) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }
    long long sisa = anggota[index].tagihan - anggota[index].dibayar;
    cout << "Nama       : " << anggota[index].nama << endl;
    cout << "Tagihan    : Rp" << anggota[index].tagihan << endl;
    cout << "Dibayar    : Rp" << anggota[index].dibayar << endl;
    cout << "Tunggakan  : Rp" << sisa << endl;
    if(sisa == 0) {
        cout << "Tidak ada tunggakan!\n";
        return;
    }
    if(jumlahTransaksi >= 10000) {
        cout << "Kapasitas transaksi penuh!\n";
        return;
    }
    long long nominal = inputAngka("Pembayaran: Rp");
    if(nominal <= 0 || nominal > sisa) {
        cout << "Nominal pembayaran tidak valid!\n";
        return;
    }
    anggota[index].dibayar += nominal;
    tambahTransaksi(
        "MASUK", nim, "Pembayaran kas", nominal
    );
    simpanData();
    cout << "Pembayaran berhasil dicatat!\n";
}

// 12. CATAT PENGELUARAN
void catatPengeluaran() {
    cout << "\n=== CATAT PENGELUARAN ===\n";
    if(jumlahTransaksi >= 10000) {
        cout << "Kapasitas transaksi penuh!\n";
        return;
    }
    string keterangan = inputTeks("Keperluan: ");
    if(keterangan.empty()) {
        cout << "Keperluan tidak boleh kosong!\n";
        return;
    }
    long long saldo = hitungSaldo();
    cout << "Saldo tersedia: Rp" << saldo << endl;
    long long nominal = inputAngka("Pengeluaran: Rp");
    if(nominal <= 0 || nominal > saldo) {
        cout << "Nominal pengeluaran tidak valid!\n";
        return;
    }
    tambahTransaksi(
        "KELUAR", "-", keterangan, nominal
    );
    simpanData();
    cout << "Pengeluaran berhasil dicatat!\n";
}

// 13. REKAP KAS
void rekapKas() {
    cout << "\n=== REKAP KAS ANGGOTA ===\n";
    garis(75);
    kolom("NIM", 15);
    kolom("Nama", 20);
    kolom("Tagihan", 12);
    kolom("Dibayar", 12);
    kolom("Sisa", 10);
    akhirBaris();

    garis(75);
    for(int i = 0; i < jumlahAnggota; i++) {
        kolom(anggota[i].nim, 15);
        kolom(anggota[i].nama, 20);
        kolom(to_string(anggota[i].tagihan), 12);
        kolom(to_string(anggota[i].dibayar), 12);
        kolom(to_string(
            anggota[i].tagihan - anggota[i].dibayar
        ), 10);
        akhirBaris();
    }
    garis(75);
    long long masuk = totalDibayar();
    long long tagih = totalTagihan();
    long long keluar = 0;

    for(int i = 0; i < jumlahTransaksi; i++) {
        if(transaksi[i].jenis == "KELUAR") {
            keluar += transaksi[i].nominal;
        }
    }

    cout << "Total tagihan : Rp" << tagih << endl;
    cout << "Total dibayar : Rp" << masuk << endl;
    cout << "Tunggakan     : Rp" << tagih - masuk << endl;
    cout << "Pengeluaran   : Rp" << keluar << endl;
    cout << "Saldo kas     : Rp" << hitungSaldo() << endl;
    cout << "\n=== RIWAYAT TRANSAKSI ===\n";
    garis(85);
    kolom("Tanggal", 12);
    kolom("Jam", 10);
    kolom("Jenis", 10);
    kolom("Keterangan", 25);
    kolom("Nominal", 15);
    akhirBaris();

    garis(85);
    for(int i = 0; i < jumlahTransaksi; i++) {
        kolom(transaksi[i].tanggal, 12);
        kolom(transaksi[i].jam, 10);
        kolom(transaksi[i].jenis, 10);
        kolom(transaksi[i].keterangan, 25);
        kolom(to_string(transaksi[i].nominal), 15);
        akhirBaris();
    }
    garis(85);
}

// 14. MENU UTAMA
void menuUtama() {
    int pilihan;
    do {
        cout << "\n====================================\n";
        cout << "             CLASSFUND\n";
        cout << "       SISTEM KAS KELAS\n";
        cout << "====================================\n";
        cout << "1. Tambah Anggota\n";
        cout << "2. Buat Periode Kas Mingguan\n";
        cout << "3. Catat Pembayaran\n";
        cout << "4. Catat Pengeluaran\n";
        cout << "5. Rekap Kas\n";
        cout << "0. Keluar\n";
        cout << "====================================\n";

        pilihan = inputAngka("Pilih menu: ");
        switch(pilihan) {
            case 1:
                tambahAnggota();
                break;
            case 2:
                buatPeriode();
                break;
            case 3:
                catatPembayaran();
                break;
            case 4:
                catatPengeluaran();
                break;
            case 5:
                rekapKas();
                break;
            case 0:
                simpanData();
                cout << "Terima kasih!\n";
                break;
            default:
                cout << "Pilihan tidak tersedia!\n";
        }
    } while(pilihan != 0);
}

// 15. PROGRAM UTAMA
int main() {
    muatData();
    menuUtama();
    return 0;
}