#ifndef BUATBST_H_INCLUDED
#define BUATBST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Kupon {
    string kodeKupon;
    int nilaiDiskon;
    int minBelanja;
    string tglBerakhir;
};

typedef struct elmBST *adrBST;

struct elmBST {
    Kupon info;
    adrBST left;
    adrBST right;
};


void createBST(adrBST &root);
// I.S.: Sembarang
// F.S.: Terbentuk root BST kosong (NULL)

adrBST alokasiBST(Kupon data);
// I.S.: Data kupon terdefinisi
// F.S.: Mengembalikan alamat node BST baru dengan left = NULL dan right = NULL

void insertBST(adrBST &root, Kupon data);
// I.S.: root BST terdefinisi (mungkin NULL), data kupon terdefinisi
// F.S.: Node baru berisi data kupon disisipkan sesuai aturan BST berdasarkan kodeKupon

adrBST searchBST(adrBST root, string kodeKupon);
// I.S.: root BST terdefinisi
// F.S.: Mengembalikan alamat node dengan kodeKupon yang dicari, atau NULL jika tidak ada

adrBST findMinBST(adrBST root);
// I.S.: root BST terdefinisi
// F.S.: Mengembalikan alamat node dengan key kodeKupon terkecil, atau NULL jika tree kosong

adrBST findMaxBST(adrBST root);
// I.S.: root BST terdefinisi
// F.S.: Mengembalikan alamat node dengan key kodeKupon terbesar, atau NULL jika tree kosong

void deleteBST(adrBST &root, string kodeKupon);
// I.S.: root BST terdefinisi
// F.S.: Node dengan kodeKupon dihapus dari BST (menangani kasus daun, 1 anak, dan 2 anak)

void printInOrder(adrBST root);
// I.S.: root BST terdefinisi
// F.S.: Menampilkan isi BST secara In-Order (Left - Root - Right)

void printPreOrder(adrBST root);
// I.S.: root BST terdefinisi
// F.S.: Menampilkan isi BST secara Pre-Order (Root - Left - Right)

void printPostOrder(adrBST root);
// I.S.: root BST terdefinisi
// F.S.: Menampilkan isi BST secara Post-Order (Left - Right - Root)

int heightBST(adrBST root);
// I.S.: root BST terdefinisi
// F.S.: Mengembalikan tinggi pohon (height), bernilai 0 jika tree kosong

int countNodesBST(adrBST root);
// I.S.: root BST terdefinisi
// F.S.: Mengembalikan jumlah total node di dalam BST

#endif
