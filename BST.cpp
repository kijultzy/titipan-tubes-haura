#include "BST.h"

void createBST(adrNode &root) {
    // I.S. root sembarang
    // F.S. Terbentuk BST kosong (root = nullptr)
    root = nullptr;
}

adrNode alokasiNodeBST(string kodeSKU, adrGudang lokasi) {
    // I.S. kodeSKU dan lokasi gudang terdefinisi
    // F.S. Mengembalikan alamat node BST baru dengan info (kodeSKU, lokasi) serta left dan right = nullptr
    adrNode P = new NodeBST;
    P->info.kodeSKU = kodeSKU;
    P->info.lokasiGudang = lokasi;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void insertBST(adrNode &root, adrNode baru) {
    // I.S. root mungkin kosong, node baru teralokasi
    // F.S. Node baru masuk ke BST (key sama diletakkan di subtree kanan)
    if (root == nullptr) {
        root = baru;
    } else if (baru->info.kodeSKU < root->info.kodeSKU) {
        insertBST(root->left, baru);
    } else {
        insertBST(root->right, baru);
    }
}

adrNode searchBST(adrNode root, string kodeSKU) {
    // I.S. root dan kodeSKU terdefinisi
    // F.S. Mengembalikan alamat node jika ketemu, atau NULL jika tidak ada
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (root->info.kodeSKU == kodeSKU) {
            hasil = root;
        } else if (kodeSKU < root->info.kodeSKU) {
            hasil = searchBST(root->left, kodeSKU);
        } else {
            hasil = searchBST(root->right, kodeSKU);
        }
    }
    return hasil;
}

adrNode findMinNode(adrNode root) {
    // I.S. root tidak kosong
    // F.S. Mengembalikan node dengan key terkecil pada subtree
    adrNode curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

void deleteBST(adrNode &root, string kodeSKU, adrNode &deletedNode) {
    // I.S. root dan kodeSKU terdefinisi
    // F.S. Node dengan kodeSKU dilepas dari BST dan disimpan pada deletedNode (left & right diputus)
    if (root != nullptr) {
        if (kodeSKU < root->info.kodeSKU) {
            deleteBST(root->left, kodeSKU, deletedNode);
        } else if (kodeSKU > root->info.kodeSKU) {
            deleteBST(root->right, kodeSKU, deletedNode);
        } else {
            // Kasus Daun (0 anak) dan 1 Anak
            if (root->left == nullptr) {
                deletedNode = root;
                root = root->right;
                deletedNode->left = nullptr;
                deletedNode->right = nullptr;
            } else if (root->right == nullptr) {
                deletedNode = root;
                root = root->left;
                deletedNode->left = nullptr;
                deletedNode->right = nullptr;
            } else {
                // Kasus 2 Anak (mengambil nilai terkecil dari subtree kanan)
                adrNode temp = findMinNode(root->right);
                InfotypeBST infoLama = root->info;
                // Tukar isi data root dengan successor
                root->info = temp->info;
                temp->info = infoLama;
                // Lepas node successor di subtree kanan
                deleteBST(root->right, infoLama.kodeSKU, deletedNode);
            }
        }
    } else {
        deletedNode = nullptr;
    }
}

void inOrder(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mencetak key BST secara In-Order (Left - Root - Right)
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->info.kodeSKU << " ";
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mencetak key BST secara Pre-Order (Root - Left - Right)
    if (root != nullptr) {
        cout << root->info.kodeSKU << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mencetak key BST secara Post-Order (Left - Right - Root)
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->info.kodeSKU << " ";
    }
}

string findMinSKU(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan key terkecil pada BST
    string minVal = "(Kosong)";
    if (root != nullptr) {
        adrNode curr = root;
        while (curr->left != nullptr) {
            curr = curr->left;
        }
        minVal = curr->info.kodeSKU;
    }
    return minVal;
}

string findMaxSKU(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan key terbesar pada BST
    string maxVal = "(Kosong)";
    if (root != nullptr) {
        adrNode curr = root;
        while (curr->right != nullptr) {
            curr = curr->right;
        }
        maxVal = curr->info.kodeSKU;
    }
    return maxVal;
}

int heightBST(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan tinggi pohon BST
    int h = 0;
    if (root != nullptr) {
        int leftH = heightBST(root->left);
        int rightH = heightBST(root->right);
        if (leftH > rightH) {
            h = 1 + leftH;
        } else {
            h = 1 + rightH;
        }
    }
    return h;
}

int countNodesBST(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Mengembalikan jumlah node pada BST
    int total = 0;
    if (root != nullptr) {
        total = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }
    return total;
}

void showStatistikBST(adrNode root) {
    // I.S. root terdefinisi
    // F.S. Menampilkan minimum, maksimum, tinggi pohon, dan jumlah node BST
    cout << "Nilai Minimum (SKU Terkecil) : " << findMinSKU(root) << "\n";
    cout << "Nilai Maksimum (SKU Terbesar): " << findMaxSKU(root) << "\n";
    cout << "Tinggi Pohon BST             : " << heightBST(root) << "\n";
    cout << "Jumlah Node BST              : " << countNodesBST(root) << "\n";
}
