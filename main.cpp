#include "buatmll.h"

int main() {
    MultiList L;
    adrBST root;

    createMultiList(L);
    createBST(root);

    // ================= INISIALISASI 7 DATA KUPON (SYNC MLL & BST) =================
    Kupon k1 = {"HEMAT20", 20000, 100000, "2026-12-20"};
    Kupon k2 = {"GAJIAN50", 50000, 250000, "2026-12-15"};
    Kupon k3 = {"ONGKIR10", 10000, 50000, "2026-12-25"};
    Kupon k4 = {"FLASH75", 75000, 400000, "2026-12-30"};
    Kupon k5 = {"WEEKEND15", 15000, 80000, "2026-12-18"};
    Kupon k6 = {"NEWUSER30", 30000, 150000, "2027-01-10"};
    Kupon k7 = {"PROMOLAMA", 25000, 100000, "2026-10-10"};

    insertKuponBoth(L, root, k1);
    insertKuponBoth(L, root, k2);
    insertKuponBoth(L, root, k3);
    insertKuponBoth(L, root, k4);
    insertKuponBoth(L, root, k5);
    insertKuponBoth(L, root, k6);
    insertKuponBoth(L, root, k7);

    // ================= INISIALISASI 7 DATA PELANGGAN (MLL) =================
    Pelanggan p1 = {"P01", "ORD-101", "Raka", 500000};
    Pelanggan p2 = {"P02", "ORD-102", "Siti", 300000};
    Pelanggan p3 = {"P03", "ORD-103", "Dina", 160000};
    Pelanggan p4 = {"P04", "ORD-104", "Budi", 120000};
    Pelanggan p5 = {"P05", "ORD-105", "Andi", 90000};
    Pelanggan p6 = {"P06", "ORD-106", "Maya", 260000};
    Pelanggan p7 = {"P07", "ORD-107", "Eko", 75000};

    insertLastPelanggan(L, alokasiPelanggan(p1));
    insertLastPelanggan(L, alokasiPelanggan(p2));
    insertLastPelanggan(L, alokasiPelanggan(p3));
    insertLastPelanggan(L, alokasiPelanggan(p4));
    insertLastPelanggan(L, alokasiPelanggan(p5));
    insertLastPelanggan(L, alokasiPelanggan(p6));
    insertLastPelanggan(L, alokasiPelanggan(p7));

    // ================= INISIALISASI 7 DATA RELASI (MANY-TO-MANY) =================
    insertRelasi(L, "FLASH75", "P01");
    insertRelasi(L, "GAJIAN50", "P01");
    insertRelasi(L, "GAJIAN50", "P06");
    insertRelasi(L, "HEMAT20", "P02");
    insertRelasi(L, "HEMAT20", "P04");
    insertRelasi(L, "NEWUSER30", "P03");
    insertRelasi(L, "ONGKIR10", "P05");

    int pil = -1;
    while (pil != 0) {
                cout << "\n+========================================================================+\n"
             << "|  <<<<<  SISTEM PENGGUNAAN KUPON PROMO (MLL-01 & BST) - TOPIK 8  >>>>>  |\n"
             << "+========================================================================+\n"
             << "\n"
             << "+========================================================================+\n"
             << "|                    PILIH OPSI YANG INGIN DILAKUKAN                     |\n"
             << "+=====+==================================================================+\n"
             << "|  1  | Tambah Kupon Promo Baru (Sync MLL & BST)                         |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  2  | Tambah Data Pelanggan Baru (MLL)                                 |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  3  | Hubungkan Kupon ke Pelanggan (Relasi MLL)                        |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  4  | Tampilkan Semua Data MLL (Kupon->Pelanggan & Pelanggan->Kupon)   |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  5  | Cari & Cek Relasi + Hitung Count (MLL)                           |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  6  | Hapus Data MLL (1:Relasi | 2:Pelanggan)                          |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  7  | Menu Operasi Umum BST (Traversal, Min/Max, Height, Search)       |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  8  | [Khusus 1] Kupon dengan Tanggal Berakhir Terdekat                |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  9  | [Khusus 2] Pelanggan Diskon Terbanyak & Paling Sedikit/Belum     |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "| 10  | [Khusus 3] Hapus Kupon Promo + Relasi (Sync MLL & BST)           |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "| 11  | [Khusus 4] Update Nilai Diskon & Min. Belanja Kupon              |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "| 12  | [Opsional 1] Cari Kupon Melewati Tanggal Berakhir (Overdue)      |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "| 13  | [Opsional 2] Persentase Diskon Tiap Pelanggan Setahun            |\n"
             << "+-----+------------------------------------------------------------------+\n"
             << "|  0  | Keluar                                                           |\n"
             << "+=====+==================================================================+\n"
             << "INPUT OPSI : ";


        cin >> pil;

        if (pil == 1) {
            Kupon k;
            cout << "Kode Kupon (tanpa spasi) : "; cin >> k.kodeKupon;
            cout << "Nilai Diskon (Rp)        : "; cin >> k.nilaiDiskon;
            cout << "Syarat Min. Belanja (Rp) : "; cin >> k.minBelanja;
            cout << "Tgl Berakhir (YYYY-MM-DD): "; cin >> k.tglBerakhir;
            insertKuponBoth(L, root, k);

        } else if (pil == 2) {
            Pelanggan p;
            cout << "ID Pelanggan             : "; cin >> p.idPelanggan;
            cout << "Nomor Order              : "; cin >> p.nomorOrder;
            cout << "Nama Pelanggan           : "; cin >> p.nama;
            cout << "Total Belanja (Rp)       : "; cin >> p.totalBelanja;
            if (findPelanggan(L, p.idPelanggan) != NULL) {
                cout << "[Gagal] ID Pelanggan '" << p.idPelanggan << "' sudah terdaftar.\n";
            } else {
                insertLastPelanggan(L, alokasiPelanggan(p));
                cout << "[Sukses] Pelanggan '" << p.nama << "' berhasil ditambahkan.\n";
            }

        } else if (pil == 3) {
            string kode, id;
            cout << "Masukkan Kode Kupon      : "; cin >> kode;
            cout << "Masukkan ID Pelanggan    : "; cin >> id;
            insertRelasi(L, kode, id);

        } else if (pil == 4) {
            cout << "\n[1] DAFTAR KUPON BESERTA PENGGUNANYA (KUPON -> PELANGGAN):\n";
            showKuponWithPelanggan(L);
            cout << "\n[2] DAFTAR PELANGGAN BESERTA KUPONNYA (PELANGGAN -> KUPON):\n";
            showPelangganWithKupon(L);

        } else if (pil == 5) {
            string kode, id;
            cout << "Masukkan Kode Kupon      : "; cin >> kode;
            cout << "Masukkan ID Pelanggan    : "; cin >> id;
            adrKupon cariK = findKupon(L, kode);
            adrPelanggan cariP = findPelanggan(L, id);

            cout << "\n+========================================================================\n"
                 << "| HASIL PENCARIAN & CEK RELASI MLL\n"
                 << "+-------------------------------------------+----------------------------\n"
                 << "| Status Kupon                              | ";
            if (cariK != NULL) {
                cout << cariK->info.kodeKupon << " (Ditemukan)\n";
            } else {
                cout << "Tidak ditemukan\n";
            }
            cout << "+-------------------------------------------+----------------------------\n"
                 << "| Status Pelanggan                          | ";
            if (cariP != NULL) {
                cout << cariP->info.nama << " (Ditemukan)\n";
            } else {
                cout << "Tidak ditemukan\n";
            }
            cout << "+-------------------------------------------+----------------------------\n"
                 << "| Status Relasi                             | ";
            if (isRelated(cariK, cariP)) {
                cout << "SALING BERELASI\n";
            } else {
                cout << "TIDAK BERELASI\n";
            }
            cout << "+-------------------------------------------+----------------------------\n"
                 << "| Jumlah Pelanggan pada Kupon               | " << countPelangganOfKupon(L, kode) << " (" << kode << ")\n"
                 << "+-------------------------------------------+----------------------------\n"
                 << "| Jumlah Kupon pada Pelanggan               | " << countKuponOfPelanggan(L, id) << " (" << id << ")\n"
                 << "+===========================================+============================\n";


        } else if (pil == 6) {
            int sub;
            cout << "Pilih Hapus (1: Relasi Tertentu | 2: Pelanggan beserta Relasi): ";
            cin >> sub;
            if (sub == 1) {
                string kode, id;
                cout << "Kode Kupon   : "; cin >> kode;
                cout << "ID Pelanggan : "; cin >> id;
                deleteRelasi(L, kode, id);
            } else if (sub == 2) {
                string id;
                cout << "ID Pelanggan : "; cin >> id;
                deletePelanggan(L, id);
            } else {
                cout << "Pilihan tidak valid.\n";
            }

        } else if (pil == 7) {
            cout << "\n+===============================================================+\n"
                 << "|             OPERASI UMUM BINARY SEARCH TREE (BST)             |\n"
                 << "+===============================================================+\n";
            if (root == NULL) {
                cout << "|                    Tree BST masih kosong.                     |\n"
                     << "+===============================================================+\n";
            } else {
                cout << "| In-Order (Terurut Key):                                       |\n"
                     << "+---------------+---------------+---------------+---------------+\n"
                     << "| Kode Kupon\t| Diskon\t| Min. Belanja\t| Expired\t|\n"
                     << "+===============+===============+===============+===============+\n";
                printInOrder(root);

                cout << "\n+---------------------------------------------------------------+\n"
                     << "| Pre-Order:                                                    |\n"
                     << "+---------------+---------------+---------------+---------------+\n"
                     << "| Kode Kupon\t| Diskon\t| Min. Belanja\t| Expired\t|\n"
                     << "+===============+===============+===============+===============+\n";
                printPreOrder(root);

                cout << "\n+---------------------------------------------------------------+\n"
                     << "| Post-Order:                                                   |\n"
                     << "+---------------+---------------+---------------+---------------+\n"
                     << "| Kode Kupon\t| Diskon\t| Min. Belanja\t| Expired\t|\n"
                     << "+===============+===============+===============+===============+\n";
                printPostOrder(root);

                cout << "\n+---------------+------------------------------------------------\n"
                     << "| Min Key\t| " << findMinBST(root)->info.kodeKupon << "\n"
                     << "+---------------+------------------------------------------------\n"
                     << "| Max Key\t| " << findMaxBST(root)->info.kodeKupon << "\n"
                     << "+---------------+------------------------------------------------\n"
                     << "| Tinggi BST\t| " << heightBST(root) << "\n"
                     << "+---------------+------------------------------------------------\n"
                     << "| Total Node\t| " << countNodesBST(root) << "\n"
                     << "+---------------+------------------------------------------------\n";

                string cariKode;
                cout << "Cari Kode Kupon di BST (ketik '-' untuk lewati): ";
                cin >> cariKode;
                if (cariKode != "-") {
                    adrBST hasil = searchBST(root, cariKode);
                    if (hasil != NULL) {
                        cout << "+---------------+---------------+---------------+---------------+\n"
                             << "| Ditemukan\t| Diskon\t| Min. Belanja\t| Expired\t|\n"
                             << "+===============+===============+===============+===============+\n"
                             << "| " << hasil->info.kodeKupon
                             << "\t| Rp" << hasil->info.nilaiDiskon
                             << "\t| Rp" << hasil->info.minBelanja
                             << "\t| " << hasil->info.tglBerakhir << "\t|\n"
                             << "+---------------+---------------+---------------+---------------+\n";
                    } else {
                        cout << "+----------------------------------------------------------------\n"
                             << "| [Gagal] Kupon '" << cariKode << "' tidak ada di BST.\n"
                             << "+----------------------------------------------------------------\n";
                    }
                }
            }


        } else if (pil == 8) {
            string tgl;
            cout << "Masukkan Tanggal Acuan (YYYY-MM-DD): ";
            cin >> tgl;
            showKuponTerdekatExpired(L, tgl);

        } else if (pil == 9) {
            showMaxMinDiskonPelanggan(L);

        } else if (pil == 10) {
            string kode;
            cout << "Masukkan Kode Kupon yang akan dihapus dari MLL & BST: ";
            cin >> kode;
            hapusKuponBoth(L, root, kode);

        } else if (pil == 11) {
            string kode;
            int diskonBaru, minBaru;
            cout << "Masukkan Kode Kupon yang akan diupdate : "; cin >> kode;
            cout << "Masukkan Nilai Diskon Baru (Rp)        : "; cin >> diskonBaru;
            cout << "Masukkan Syarat Min. Belanja Baru (Rp) : "; cin >> minBaru;
            updateKuponBoth(L, root, kode, diskonBaru, minBaru);

        } else if (pil == 12) {
            string tgl;
            cout << "Masukkan Tanggal Sekarang (YYYY-MM-DD): ";
            cin >> tgl;
            showKuponOverdue(L, tgl);

        } else if (pil == 13) {
            string tahun;
            cout << "Masukkan Tahun Laporan (YYYY, misal 2026): ";
            cin >> tahun;
            showPersentaseDiskonSetahun(L, tahun);

        } else if (pil == 0) {
            cout << "Terima kasih, program selesai.\n";
        } else {
            cout << "Pilihan menu tidak tersedia.\n";
        }
    }

    return 0;
}
