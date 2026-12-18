#include "buatmll.h"
#include <string>

void createMultiList(MultiList &L) {
    L.firstKupon = nullptr;
    L.firstPelanggan = nullptr;
}

adrKupon alokasiKupon(Kupon x) {
    adrKupon k = new elmKupon;
    k->info = x;
    k->next = nullptr;
    k->firstRelasi = nullptr;
    return k;
}

adrPelanggan alokasiPelanggan(Pelanggan x) {
    adrPelanggan p = new elmPelanggan;
    p->info = x;
    p->next = nullptr;
    return p;
}

adrRelasi alokasiRelasi(adrPelanggan p) {
    adrRelasi r = new elmRelasi;
    r->kePelanggan = p;
    r->next = nullptr;
    return r;
}

void insertFirstKupon(MultiList &L, adrKupon k) {
    if (L.firstKupon == nullptr) {
        L.firstKupon = k;
    } else {
        k->next = L.firstKupon;
        L.firstKupon = k;
    }
}

void insertLastPelanggan(MultiList &L, adrPelanggan p) {
    adrPelanggan q;

    if (L.firstPelanggan == nullptr) {
        L.firstPelanggan = p;
    } else {
        q = L.firstPelanggan;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

void insertRelasi(MultiList &L, string kodeKupon, string idPelanggan) {
    adrKupon k = findKupon(L, kodeKupon);
    adrPelanggan p = findPelanggan(L, idPelanggan);
    adrRelasi r;
    adrRelasi rCurr;

    if (k == nullptr || p == nullptr) {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Gagal] Kode kupon atau ID pelanggan tidak ditemukan.\n"
             << "+--------------------------------------------------------------------\n";
    } else if (isRelated(k, p)) {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Info] Pelanggan " << p->info.nama << " sudah memakai kupon " << k->info.kodeKupon << ".\n"
             << "+--------------------------------------------------------------------\n";
    } else if (p->info.totalBelanja < k->info.minBelanja) {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Ditolak] Total belanja " << p->info.nama << " (Rp" << p->info.totalBelanja
             << ") kurang dari syarat minimum kupon " << k->info.kodeKupon
             << " (Rp" << k->info.minBelanja << ").\n"
             << "+--------------------------------------------------------------------\n";
    } else {
        r = alokasiRelasi(p);
        if (k->firstRelasi == nullptr) {
            k->firstRelasi = r;
        } else {
            rCurr = k->firstRelasi;
            while (rCurr->next != nullptr) {
                rCurr = rCurr->next;
            }
            rCurr->next = r;
        }
        cout << "+--------------------------------------------------------------------\n"
             << "| [Sukses] Relasi kupon " << k->info.kodeKupon << " -> " << p->info.nama << " berhasil ditambahkan.\n"
             << "+--------------------------------------------------------------------\n";
    }
}

adrKupon findKupon(MultiList L, string kodeKupon) {
    adrKupon k = L.firstKupon;
    adrKupon found = nullptr;

    while (k != nullptr && found == nullptr) {
        if (k->info.kodeKupon == kodeKupon) {
            found = k;
        } else {
            k = k->next;
        }
    }
    return found;
}

adrPelanggan findPelanggan(MultiList L, string idPelanggan) {
    adrPelanggan p = L.firstPelanggan;
    adrPelanggan found = nullptr;

    while (p != nullptr && found == nullptr) {
        if (p->info.idPelanggan == idPelanggan) {
            found = p;
        } else {
            p = p->next;
        }
    }
    return found;
}

bool isRelated(adrKupon k, adrPelanggan p) {
    adrRelasi r;
    bool ketemu = false;

    if (k != nullptr && p != nullptr) {
        r = k->firstRelasi;
        while (r != nullptr && !ketemu) {
            if (r->kePelanggan == p) {
                ketemu = true;
            } else {
                r = r->next;
            }
        }
    }
    return ketemu;
}

void deleteRelasi(MultiList &L, string kodeKupon, string idPelanggan) {
    adrKupon k = findKupon(L, kodeKupon);
    adrPelanggan p = findPelanggan(L, idPelanggan);
    adrRelasi r;
    adrRelasi prevR;
    bool ketemu;

    if (k == nullptr || p == nullptr) {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Gagal] Kupon atau pelanggan tidak ditemukan.\n"
             << "+--------------------------------------------------------------------\n";
    } else {
        r = k->firstRelasi;
        prevR = nullptr;
        ketemu = false;

        while (r != nullptr && !ketemu) {
            if (r->kePelanggan == p) {
                ketemu = true;
                if (prevR == nullptr) {
                    k->firstRelasi = r->next;
                } else {
                    prevR->next = r->next;
                }
                r->next = nullptr;
                r->kePelanggan = nullptr;
                delete r;
            } else {
                prevR = r;
                r = r->next;
            }
        }

        if (ketemu) {
            cout << "+--------------------------------------------------------------------\n"
                 << "| [Sukses] Relasi " << kodeKupon << " - " << idPelanggan << " berhasil dihapus.\n"
                 << "+--------------------------------------------------------------------\n";
        } else {
            cout << "+--------------------------------------------------------------------\n"
                 << "| [Info] Relasi antara " << kodeKupon << " dan " << idPelanggan << " tidak ditemukan.\n"
                 << "+--------------------------------------------------------------------\n";
        }
    }
}

void deleteKupon(MultiList &L, string kodeKupon) {
    adrKupon k = L.firstKupon;
    adrKupon prevK = nullptr;
    adrRelasi delR;
    bool ketemu = false;

    while (k != nullptr && !ketemu) {
        if (k->info.kodeKupon == kodeKupon) {
            ketemu = true;
        } else {
            prevK = k;
            k = k->next;
        }
    }

    if (ketemu && k != nullptr) {
        while (k->firstRelasi != nullptr) {
            delR = k->firstRelasi;
            k->firstRelasi = delR->next;
            delR->next = nullptr;
            delR->kePelanggan = nullptr;
            delete delR;
        }

        if (prevK == nullptr) {
            L.firstKupon = k->next;
        } else {
            prevK->next = k->next;
        }
        k->next = nullptr;
        delete k;
    }
}

void deletePelanggan(MultiList &L, string idPelanggan) {
    adrPelanggan p = L.firstPelanggan;
    adrPelanggan prevP = nullptr;
    adrKupon k;
    adrRelasi r;
    adrRelasi prevR;
    adrRelasi delR;
    bool ketemu = false;

    while (p != nullptr && !ketemu) {
        if (p->info.idPelanggan == idPelanggan) {
            ketemu = true;
        } else {
            prevP = p;
            p = p->next;
        }
    }

    if (ketemu && p != nullptr) {
        k = L.firstKupon;
        while (k != nullptr) {
            r = k->firstRelasi;
            prevR = nullptr;
            while (r != nullptr) {
                if (r->kePelanggan == p) {
                    delR = r;
                    if (prevR == nullptr) {
                        k->firstRelasi = r->next;
                        r = k->firstRelasi;
                    } else {
                        prevR->next = r->next;
                        r = prevR->next;
                    }
                    delR->next = nullptr;
                    delR->kePelanggan = nullptr;
                    delete delR;
                } else {
                    prevR = r;
                    r = r->next;
                }
            }
            k = k->next;
        }

        if (prevP == nullptr) {
            L.firstPelanggan = p->next;
        } else {
            prevP->next = p->next;
        }
        p->next = nullptr;
        delete p;
        cout << "+--------------------------------------------------------------------\n"
             << "| [Sukses] Pelanggan " << idPelanggan << " beserta seluruh relasinya dihapus.\n"
             << "+--------------------------------------------------------------------\n";
    } else {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Gagal] Pelanggan " << idPelanggan << " tidak ditemukan.\n"
             << "+--------------------------------------------------------------------\n";
    }
}

void showKuponWithPelanggan(MultiList L) {
    adrKupon k = L.firstKupon;
    adrRelasi r;

    if (k == nullptr) {
        cout << "+----------------------------------+\n"
             << "| (Daftar kupon promo kosong)      |\n"
             << "+----------------------------------+\n";
    } else {
        cout << "+---------------+---------------+---------------+---------------+------------------------\n"
             << "| Kode Kupon\t| Diskon\t| Min. Belanja\t| Expired\t| Pengguna\n"
             << "+===============+===============+===============+===============+========================\n";
        while (k != nullptr) {
            cout << "| " << k->info.kodeKupon
                 << "\t| Rp" << k->info.nilaiDiskon
                 << "\t| Rp" << k->info.minBelanja
                 << "\t| " << k->info.tglBerakhir
                 << "\t| ";
            r = k->firstRelasi;
            if (r == nullptr) {
                cout << "(belum ada)";
            } else {
                while (r != nullptr) {
                    cout << r->kePelanggan->info.nama << " (" << r->kePelanggan->info.idPelanggan << ")";
                    if (r->next != nullptr) {
                        cout << ", ";
                    }
                    r = r->next;
                }
            }
            cout << "\n";
            if (k->next != nullptr) {
                cout << "+---------------+---------------+---------------+---------------+------------------------\n";
            } else {
                cout << "+===============+===============+===============+===============+========================\n";
            }
            k = k->next;
        }
    }
}

void showPelangganWithKupon(MultiList L) {
    adrPelanggan p = L.firstPelanggan;
    adrKupon k;
    bool ada;

    if (p == nullptr) {
        cout << "+-------------------------------+\n"
             << "| (Daftar pelanggan kosong)     |\n"
             << "+-------------------------------+\n";
    } else {
        cout << "+-------+-------+---------------+---------------+---------------------------\n"
             << "| ID\t| Nama\t| Order\t\t| Belanja\t| Kupon Dipakai\n"
             << "+=======+=======+===============+===============+===========================\n";
        while (p != nullptr) {
            cout << "| " << p->info.idPelanggan
                 << "\t| " << p->info.nama
                 << "\t| " << p->info.nomorOrder
                 << "\t| Rp" << p->info.totalBelanja
                 << "\t| ";
            k = L.firstKupon;
            ada = false;
            while (k != nullptr) {
                if (isRelated(k, p)) {
                    if (ada) {
                        cout << ", ";
                    }
                    cout << k->info.kodeKupon << " (Rp" << k->info.nilaiDiskon << ")";
                    ada = true;
                }
                k = k->next;
            }
            if (!ada) {
                cout << "(belum memakai kupon)";
            }
            cout << "\n";
            if (p->next != nullptr) {
                cout << "+-------+-------+---------------+---------------+---------------------------\n";
            } else {
                cout << "+=======+=======+===============+===============+===========================\n";
            }
            p = p->next;
        }
    }
}

int countPelangganOfKupon(MultiList L, string kodeKupon) {
    adrKupon k = findKupon(L, kodeKupon);
    adrRelasi r;
    int total = 0;

    if (k != nullptr) {
        r = k->firstRelasi;
        while (r != nullptr) {
            total++;
            r = r->next;
        }
    }
    return total;
}

int countKuponOfPelanggan(MultiList L, string idPelanggan) {
    adrPelanggan p = findPelanggan(L, idPelanggan);
    adrKupon k;
    int total = 0;

    if (p != nullptr) {
        k = L.firstKupon;
        while (k != nullptr) {
            if (isRelated(k, p)) {
                total++;
            }
            k = k->next;
        }
    }
    return total;
}

int tanggalKeHari(string tgl) {
    int yy = stoi(tgl.substr(0, 4));
    int mm = stoi(tgl.substr(5, 2));
    int dd = stoi(tgl.substr(8, 2));

    if (mm <= 2) {
        yy -= 1;
        mm += 12;
    }
    return 365 * yy + yy / 4 - yy / 100 + yy / 400 + (153 * (mm - 3) + 2) / 5 + dd;
}

void convertTanggalToInteger(string &tglAcuan, int &yy, int &mm, int &dd) {
    yy = stoi(tglAcuan.substr(0, 4));
    mm = stoi(tglAcuan.substr(5, 2));
    dd = stoi(tglAcuan.substr(8, 2));
}

void insertKuponBoth(MultiList &L, adrBST &root, Kupon data) {
    if (findKupon(L, data.kodeKupon) != nullptr || searchBST(root, data.kodeKupon) != nullptr) {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Gagal] Kode kupon '" << data.kodeKupon << "' sudah terdaftar.\n"
             << "+--------------------------------------------------------------------\n";
    } else {
        insertFirstKupon(L, alokasiKupon(data));
        insertBST(root, data);
        cout << "+--------------------------------------------------------------------\n"
             << "| [Sukses] Kupon '" << data.kodeKupon << "' tersimpan di MLL dan BST.\n"
             << "+--------------------------------------------------------------------\n";
    }
}

void showKuponTerdekatExpired(MultiList L, string tglAcuan) {
    adrKupon k = L.firstKupon;
    adrKupon kBest = nullptr;
    int yy, mm, dd;
    int closey, closem, closed;
    int curry, currm, currd;
    int i = 1;
    bool isValid;
    bool isCloser;
    bool isSameClosest;

    convertTanggalToInteger(tglAcuan, yy, mm, dd);

    while (k != nullptr) {
        convertTanggalToInteger(k->info.tglBerakhir, curry, currm, currd);

        isValid = (curry > yy) || (curry == yy && currm > mm) || (curry == yy && currm == mm && currd >= dd);

        if (isValid) {
            if (kBest == nullptr) {
                kBest = k;
                closey = curry;
                closem = currm;
                closed = currd;
            } else {
                isCloser = (curry < closey) || (curry == closey && currm < closem) || (curry == closey && currm == closem && currd < closed);
                if (isCloser) {
                    kBest = k;
                    closey = curry;
                    closem = currm;
                    closed = currd;
                }
            }
        }
        k = k->next;
    }

    if (kBest == nullptr) {
        cout << "\n+-------------------------------------------+\n"
             << "| Tidak ada kupon aktif yang berlaku.       |\n"
             << "+-------------------------------------------+\n";
    } else {
        k = L.firstKupon;
        cout << "\n+------------------------------------------------------------------------------------------\n"
             << "| KUPON DENGAN TANGGAL BERAKHIR TERDEKAT DARI " << tglAcuan << "\n"
             << "+-------+---------------+---------------+---------------+---------------+------------------\n"
             << "| No\t| Kode Kupon\t|  Diskon\t|  Min. Belanja\t| Expired\t| Keterangan\n"
             << "+=======+===============+===============+===============+===============+==================\n";
        while (k != nullptr) {
            convertTanggalToInteger(k->info.tglBerakhir, curry, currm, currd);

            isValid = (curry > yy) || (curry == yy && currm > mm) || (curry == yy && currm == mm && currd >= dd);
            isSameClosest = (curry == closey) && (currm == closem) && (currd == closed);

            if (isValid && isSameClosest) {
                cout << "| " << i
                     << "\t| " << k->info.kodeKupon
                     << "\t|  " << k->info.nilaiDiskon
                     << "\t|  " << k->info.minBelanja
                     << "\t| " << k->info.tglBerakhir
                     << "\t| " << (tanggalKeHari(k->info.tglBerakhir) - tanggalKeHari(tglAcuan)) << " hari lagi\n";
            }
            k = k->next;
        }
        i++;
        cout << "+=======+===============+===============+===============+===============+==================\n";
    }
}

void showMaxMinDiskonPelanggan(MultiList L) {
    adrPelanggan p = L.firstPelanggan;
    adrPelanggan pMaks = nullptr;
    adrPelanggan pMin = nullptr;
    adrKupon k;
    int maksDiskon = 0;
    int minDiskon = 0;
    int temp = 0;

    if (p != nullptr) {
        k = L.firstKupon;
        if (k != nullptr) {
            while (p != nullptr) {
                k = L.firstKupon;
                temp = 0;
                while (k != nullptr) {
                    if (isRelated(k, p)) {
                        temp += k->info.nilaiDiskon;
                    }
                    k = k->next;
                }
                if (pMaks == nullptr || temp > maksDiskon) {
                    maksDiskon = temp;
                    pMaks = p;
                }
                if (pMin == nullptr || temp < minDiskon) {
                    minDiskon = temp;
                    pMin = p;
                }
                p = p->next;
            }

            cout << "\n+========================================================+\n"
                 << "|    PELANGGAN DENGAN DISKON TERBANYAK & TERSEDIKIT      |\n"
                 << "+========================================================+\n"
                 << "| [+] Diskon Terbanyak                                   |\n"
                 << "+-----------------+---------------------------------------\n"
                 << "| Nama            | " << pMaks->info.nama << " (" << pMaks->info.idPelanggan << ")\n"
                 << "| Total Diskon    | Rp" << maksDiskon << "\n"
                 << "+=================+=======================================\n"
                 << "| [-] Diskon Paling Sedikit / Belum Punya Diskon         |\n"
                 << "+-----------------+---------------------------------------\n"
                 << "| Nama            | " << pMin->info.nama << " (" << pMin->info.idPelanggan << ")\n"
                 << "| Total Diskon    | Rp" << minDiskon << "\n"
                 << "+-----------------+---------------------------------------\n";
        } else {
            cout << "\n+----------------------------------------+\n"
                 << "| [Info] Data kupon masih kosong.        |\n"
                 << "+----------------------------------------+\n";
        }
    } else {
        cout << "\n+----------------------------------------+\n"
             << "| [Info] Data pelanggan masih kosong.    |\n"
             << "+----------------------------------------+\n";
    }
}

void hapusKuponBoth(MultiList &L, adrBST &root, string kodeKupon) {
    adrKupon k = findKupon(L, kodeKupon);
    adrBST b = searchBST(root, kodeKupon);

    if (k == nullptr && b == nullptr) {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Gagal] Kupon '" << kodeKupon << "' tidak ditemukan di MLL maupun BST.\n"
             << "+--------------------------------------------------------------------\n";
    } else {
        if (k != nullptr) {
            deleteKupon(L, kodeKupon);
        }
        if (b != nullptr) {
            deleteBST(root, kodeKupon);
        }
        cout << "+--------------------------------------------------------------------\n"
             << "| [Sukses] Kupon '" << kodeKupon << "' beserta seluruh relasinya dihapus dari MLL dan BST.\n"
             << "+--------------------------------------------------------------------\n";
    }
}

void updateKuponBoth(MultiList &L, adrBST root, string kodeKupon, int diskonBaru, int minBelanjaBaru) {
    adrKupon k = findKupon(L, kodeKupon);
    adrBST b = searchBST(root, kodeKupon);

    if (k != nullptr && b != nullptr) {
        k->info.nilaiDiskon = diskonBaru;
        k->info.minBelanja = minBelanjaBaru;
        b->info.nilaiDiskon = diskonBaru;
        b->info.minBelanja = minBelanjaBaru;
        cout << "+--------------------------------------------------------------------\n"
             << "| [Sukses] Kupon '" << kodeKupon << "' berhasil diupdate di MLL dan BST.\n"
             << "+--------------------------------------------------------------------\n";
    } else {
        cout << "+--------------------------------------------------------------------\n"
             << "| [Gagal] Kupon '" << kodeKupon << "' tidak ditemukan lengkap di MLL dan BST.\n"
             << "+--------------------------------------------------------------------\n";
    }
}

void showKuponOverdue(MultiList L, string tglAcuan) {
    adrKupon k = L.firstKupon;
    int yy, mm, dd;
    int curry, currm, currd;
    int idx = 0;

    convertTanggalToInteger(tglAcuan, yy, mm, dd);
    if (k == nullptr) {
        cout << "\n+------------------------------+\n"
             << "| Data kupon masih kosong.     |\n"
             << "+------------------------------+\n";
    } else {
        cout << "\n+------------------------------------------------------------------------------------------\n"
             << "| KUPON OVERDUE (MELEWATI " << tglAcuan << ")\n"
             << "+-------+---------------+---------------+---------------+---------------+------------------\n"
             << "| No\t| Kode Kupon\t|  Diskon\t|  Min. Belanja\t| Expired\t| Keterangan\n"
             << "+=======+===============+===============+===============+===============+==================\n";
        while (k != nullptr) {
            convertTanggalToInteger(k->info.tglBerakhir, curry, currm, currd);
            if (yy > curry || (yy == curry && mm > currm) || (yy == curry && mm == currm && dd > currd)) {
                idx++;
                if (idx > 1) {
                    cout << "+-------+---------------+---------------+---------------+---------------+------------------\n";
                }
                cout << "| " << idx
                     << "\t| " << k->info.kodeKupon
                     << "\t|  " << k->info.nilaiDiskon
                     << "\t|  " << k->info.minBelanja
                     << "\t| " << k->info.tglBerakhir
                     << "\t| " << (tanggalKeHari(tglAcuan) - tanggalKeHari(k->info.tglBerakhir)) << " hari yang lalu\n";
            }
            k = k->next;
        }
        if (idx == 0) {
            cout << "| Tidak ada kupon yang melewati tanggal berakhir.\n";
        }
        cout << "+=======+===============+===============+===============+===============+==================\n";
    }
}

void showPersentaseDiskonSetahun(MultiList L, string tahun) {
    adrPelanggan p;
    adrKupon k;
    int totalDiskonSetahun;
    string tahunKupon;
    double persen;

    cout << "\n+-----------------------------------------------------------------------\n"
         << "| PERSENTASE DISKON PELANGGAN SELAMA SETAHUN (TAHUN: " << tahun << ")\n";
    if (L.firstPelanggan == nullptr) {
        cout << "+----------------------------------+\n"
             << "| Data pelanggan masih kosong.     |\n"
             << "+----------------------------------+\n";
    } else {
        cout << "+---------------+---------------+-----------------------+---------------\n"
             << "| Pelanggan\t| Belanja\t| Total Diskon (" << tahun << ")\t| Persentase\n"
             << "+===============+===============+=======================+===============\n";
        p = L.firstPelanggan;
        while (p != nullptr) {
            totalDiskonSetahun = 0;
            k = L.firstKupon;

            while (k != nullptr) {
                if (isRelated(k, p)) {
                    tahunKupon = k->info.tglBerakhir.substr(0, 4);

                    if (tahunKupon == tahun) {
                        totalDiskonSetahun += k->info.nilaiDiskon;
                    }
                }
                k = k->next;
            }

            persen = 0;
            if (p->info.totalBelanja > 0) {
                persen = (totalDiskonSetahun * 100.0) / p->info.totalBelanja;
            }

            cout << "| " << p->info.nama << " (" << p->info.idPelanggan << ")"
                 << "\t| Rp" << p->info.totalBelanja
                 << "\t| Rp" << totalDiskonSetahun << "    "
                 << "\t\t| " << persen << "%\n";
            if (p->next != nullptr) {
                cout << "+---------------+---------------+-----------------------+---------------\n";
            } else {
                cout << "+===============+===============+=======================+===============\n";
            }

            p = p->next;
        }
    }
}
