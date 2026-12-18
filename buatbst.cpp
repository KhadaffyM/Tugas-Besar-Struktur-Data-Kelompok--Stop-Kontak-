#include "buatbst.h"

void createBST(adrBST &root) {
    root = nullptr;
}

adrBST alokasiBST(Kupon data) {
    adrBST B = new elmBST;
    B->info = data;
    B->left = nullptr;
    B->right = nullptr;
    return B;
}

void insertBST(adrBST &root, Kupon data) {
    if (root == nullptr) {
        root = alokasiBST(data);
    } else if (data.kodeKupon < root->info.kodeKupon) {
        insertBST(root->left, data);
    } else if (data.kodeKupon > root->info.kodeKupon) {
        insertBST(root->right, data);
    }
}

adrBST searchBST(adrBST root, string kodeKupon) {
    adrBST hasil = nullptr;
    if (root != nullptr) {
        if (root->info.kodeKupon == kodeKupon) {
            hasil = root;
        } else if (kodeKupon < root->info.kodeKupon) {
            hasil = searchBST(root->left, kodeKupon);
        } else {
            hasil = searchBST(root->right, kodeKupon);
        }
    }
    return hasil;
}

adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->left != nullptr) {
            curr = curr->left;
        }
    }
    return curr;
}

adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    if (curr != nullptr) {
        while (curr->right != nullptr) {
            curr = curr->right;
        }
    }
    return curr;
}

void deleteBST(adrBST &root, string kodeKupon) {
    if (root != nullptr) {
        if (kodeKupon < root->info.kodeKupon) {
            deleteBST(root->left, kodeKupon);
        } else if (kodeKupon > root->info.kodeKupon) {
            deleteBST(root->right, kodeKupon);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == nullptr) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else {
                adrBST successor = findMinBST(root->right);
                root->info = successor->info;
                deleteBST(root->right, successor->info.kodeKupon);
            }
        }
    }
}

void printInOrder(adrBST root) {
    if (root != nullptr) {
        printInOrder(root->left);
        cout << "| " << root->info.kodeKupon
             << "\t| Rp" << root->info.nilaiDiskon
             << "\t| Rp" << root->info.minBelanja
             << "\t| " << root->info.tglBerakhir << "\t|\n"
             << "+---------------+---------------+---------------+---------------+\n";
        printInOrder(root->right);
    }
}

void printPreOrder(adrBST root) {
    if (root != nullptr) {
        cout << "| " << root->info.kodeKupon
             << "\t| Rp" << root->info.nilaiDiskon
             << "\t| Rp" << root->info.minBelanja
             << "\t| " << root->info.tglBerakhir << "\t|\n"
             << "+---------------+---------------+---------------+---------------+\n";
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(adrBST root) {
    if (root != nullptr) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << "| " << root->info.kodeKupon
             << "\t| Rp" << root->info.nilaiDiskon
             << "\t| Rp" << root->info.minBelanja
             << "\t| " << root->info.tglBerakhir << "\t|\n"
             << "+---------------+---------------+---------------+---------------+\n";
    }
}

int heightBST(adrBST root) {
    int hasil = 0;
    if (root != nullptr) {
        int leftH = heightBST(root->left);
        int rightH = heightBST(root->right);
        if (leftH > rightH) {
            hasil = leftH + 1;
        } else {
            hasil = rightH + 1;
        }
    }
    return hasil;
}

int countNodesBST(adrBST root) {
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }
    return jumlah;
}
