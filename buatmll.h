#ifndef BUATMLL_H_INCLUDED
#define BUATMLL_H_INCLUDED

#include "buatbst.h"

struct Pelanggan {
    string idPelanggan;
    string nomorOrder;
    string nama;
    int totalBelanja;
};

typedef struct elmKupon *adrKupon;
typedef struct elmPelanggan *adrPelanggan;
typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrPelanggan kePelanggan;
    adrRelasi next;
};

struct elmKupon {
    Kupon info;
    adrKupon next;
    adrRelasi firstRelasi;
};

struct elmPelanggan {
    Pelanggan info;
    adrPelanggan next;
};

struct MultiList {
    adrKupon firstKupon;
    adrPelanggan firstPelanggan;
};

void createMultiList(MultiList &L);
// I.S.: Sembarang
// F.S.: Terbentuk MultiList L kosong (firstKupon = NULL, firstPelanggan = NULL)

adrKupon alokasiKupon(Kupon data);
// I.S.: Data kupon terdefinisi
// F.S.: Mengembalikan alamat elemen Kupon baru

adrPelanggan alokasiPelanggan(Pelanggan data);
// I.S.: Data pelanggan terdefinisi
// F.S.: Mengembalikan alamat elemen Pelanggan baru

adrRelasi alokasiRelasi(adrPelanggan P);
// I.S.: Alamat elemen Pelanggan P terdefinisi
// F.S.: Mengembalikan alamat elemen Relasi baru yang menunjuk ke P

void insertFirstKupon(MultiList &L, adrKupon K);
// I.S.: List Kupon pada L terdefinisi, K teralokasi
// F.S.: K ditambahkan sebagai elemen pertama (insertFirst) pada list Kupon

void insertLastPelanggan(MultiList &L, adrPelanggan P);
// I.S.: List Pelanggan pada L terdefinisi, P teralokasi
// F.S.: P ditambahkan sebagai elemen terakhir (insertLast) pada list Pelanggan

void insertRelasi(MultiList &L, string kodeKupon, string idPelanggan);
// I.S.: L terdefinisi
// F.S.: Jika Kupon & Pelanggan valid, belum berelasi, dan memenuhi minBelanja, relasi ditambahkan (insertLast)

adrKupon findKupon(MultiList L, string kodeKupon);
// I.S.: L terdefinisi
// F.S.: Mengembalikan alamat Kupon dengan kodeKupon yang dicari, atau NULL jika tidak ada

adrPelanggan findPelanggan(MultiList L, string idPelanggan);
// I.S.: L terdefinisi
// F.S.: Mengembalikan alamat Pelanggan dengan idPelanggan yang dicari, atau NULL jika tidak ada

bool isRelated(adrKupon K, adrPelanggan P);
// I.S.: K dan P terdefinisi
// F.S.: Mengembalikan true jika Kupon K memiliki relasi ke Pelanggan P, false jika tidak

void deleteRelasi(MultiList &L, string kodeKupon, string idPelanggan);
// I.S.: L terdefinisi
// F.S.: Menghapus relasi spesifik antara kodeKupon dan idPelanggan jika ditemukan

void deleteKupon(MultiList &L, string kodeKupon);
// I.S.: L terdefinisi
// F.S.: Menghapus elemen Kupon dengan kodeKupon beserta seluruh sub-list relasinya

void deletePelanggan(MultiList &L, string idPelanggan);
// I.S.: L terdefinisi
// F.S.: Menghapus elemen Pelanggan dengan idPelanggan beserta seluruh relasi yang menunjuk kepadanya

void showKuponWithPelanggan(MultiList L);
// I.S.: L terdefinisi
// F.S.: Menampilkan seluruh Kupon beserta daftar Pelanggan yang menggunakannya

void showPelangganWithKupon(MultiList L);
// I.S.: L terdefinisi
// F.S.: Menampilkan seluruh Pelanggan beserta daftar Kupon yang digunakan

int countPelangganOfKupon(MultiList L, string kodeKupon);
// I.S.: L terdefinisi
// F.S.: Mengembalikan jumlah Pelanggan yang memakai Kupon kodeKupon

int countKuponOfPelanggan(MultiList L, string idPelanggan);
// I.S.: L terdefinisi
// F.S.: Mengembalikan jumlah Kupon yang dipakai Pelanggan idPelanggan



int tanggalKeHari(string tgl);
// I.S.: tgl berformat YYYY-MM-DD
// F.S.: Mengembalikan nilai jumlah hari absolut untuk keperluan perhitungan selisih tanggal

void convertTanggalToInteger(string &tglAcuan, int &yy, int &mm, int &dd);
// I.S.: tglAcuan terdefinisi dengan format YYYY-MM-DD (minimal 10 karakter angka pada posisi tahun, bulan, dan hari); yy, mm, dd sembarang
// F.S.: yy berisi tahun (4 digit), mm berisi bulan (2 digit), dan dd berisi hari (2 digit) dalam bentuk integer hasil konversi dari tglAcuan


void insertKuponBoth(MultiList &L, adrBST &root, Kupon data);
// I.S.: L dan root BST terdefinisi
// F.S.: Menambahkan kupon promo baru ke list Kupon MLL dan BST secara sinkron



void showKuponTerdekatExpired(MultiList L, string tglAcuan);
// I.S.: L terdefinisi, tglAcuan berformat YYYY-MM-DD
// F.S.: [Khusus 1] Menampilkan kupon promo aktif dengan tanggal berakhir terdekat dari tglAcuan

void showMaxMinDiskonPelanggan(MultiList L);
// I.S.: L terdefinisi
// F.S.: [Khusus 2] Menampilkan pelanggan dengan diskon terbanyak & pelanggan yang belum/paling sedikit mendapat diskon

void hapusKuponBoth(MultiList &L, adrBST &root, string kodeKupon);
// I.S.: L dan root BST terdefinisi
// F.S.: [Khusus 3] Menghapus kupon promo beserta relasinya dari MLL sekaligus dari BST

void updateKuponBoth(MultiList &L, adrBST root, string kodeKupon, int diskonBaru, int minBelanjaBaru);
// I.S.: L dan root BST terdefinisi
// F.S.: [Khusus 4] Mencari kupon promo lalu mengupdate nilaiDiskon & minBelanja pada MLL dan BST



void showKuponOverdue(MultiList L, string tglAcuan);
// I.S.: L terdefinisi, tglAcuan berformat YYYY-MM-DD
// F.S.: [Opsional 1] Menampilkan kupon promo yang sudah melewati tanggal berakhir (overdue)

void showPersentaseDiskonSetahun(MultiList L, string tahun);
// I.S.: L terdefinisi, tahun berformat YYYY (atau "ALL" untuk seluruh tahun)
// F.S.: [Opsional 2] Menampilkan persentase diskon yang diperoleh tiap pelanggan selama setahun


#endif
