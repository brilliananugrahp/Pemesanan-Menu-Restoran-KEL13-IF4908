#include "menu.h"

void createTreeMenu(TreeMenu &T) {
    // I.S. Belum terbentuk TreeMenu kosong
    // F.S. Terbentuk TreeMenu kosong (T.root = nullptr)
    T.root = nullptr;
}

bool isEmptyTreeMenu(const TreeMenu &T) {
    // I.S. Terdefinisi TreeMenu T
    // F.S. Mengembalikan true jika T kosong (T.root == nullptr), false jika tidak kosong
    return (T.root == nullptr);
}

adrNodeMenu alokasiNodeMenu(infotypeMenu x) {
    // I.S. Terdefinisi data menu x
    // F.S. Mengembalikan alamat node BST baru dengan info = x, left = nullptr, right = nullptr
    adrNodeMenu P = new elmNodeMenu;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void dealokasiNodeMenu(adrNodeMenu &P) {
    // I.S. Terdefinisi pointer P
    // F.S. Memori yang ditunjuk P didealokasi dan P diset menjadi nullptr
    delete P;
    P = nullptr;
}

adrNodeMenu insertNodeMenuRec(adrNodeMenu root, adrNodeMenu P) {
    // I.S. Terdefinisi root sub-pohon node dan pointer P baru
    // F.S. Node P disisipkan ke BST berdasarkan key kode secara rekursif (mengembalikan root baru)
    if (root == nullptr) {
        return P;
    }

    if (P->info.kode < root->info.kode) {
        root->left = insertNodeMenuRec(root->left, P);
    } else if (P->info.kode > root->info.kode) {
        root->right = insertNodeMenuRec(root->right, P);
    }

    return root;
}

void insertMenu(TreeMenu &T, adrNodeMenu P) {
    // I.S. Terdefinisi TreeMenu T dan pointer P baru
    // F.S. Jika P != nullptr dan kode menu belum ada di T, P disisipkan ke T sesuai aturan BST
    if (P != nullptr) {
        P->left = nullptr;
        P->right = nullptr;
        if (findMenu(T, P->info.kode) == nullptr) {
            T.root = insertNodeMenuRec(T.root, P);
        }
    }
}

adrNodeMenu findMenuRec(adrNodeMenu root, string kodeMenu) {
    // I.S. Terdefinisi root sub-pohon node dan string kodeMenu
    // F.S. Mengembalikan alamat node dengan info.kode == kodeMenu, atau nullptr jika tidak ditemukan
    if (root == nullptr) {
        return nullptr;
    }

    if (kodeMenu == root->info.kode) {
        return root;
    } else if (kodeMenu < root->info.kode) {
        return findMenuRec(root->left, kodeMenu);
    } else {
        return findMenuRec(root->right, kodeMenu);
    }
}

adrNodeMenu findMenu(const TreeMenu &T, string kodeMenu) {
    // I.S. Terdefinisi TreeMenu T dan string kodeMenu
    // F.S. Mengembalikan alamat node dengan info.kode == kodeMenu di T, atau nullptr jika tidak ditemukan
    return findMenuRec(T.root, kodeMenu);
}

adrNodeMenu minNodeMenu(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Mengembalikan alamat node dengan kode terkecil (minimum) di sub-pohon, atau nullptr jika kosong
    if (root == nullptr) {
        return nullptr;
    }

    adrNodeMenu curr = root;
    while (curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

adrNodeMenu maxNodeMenu(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Mengembalikan alamat node dengan kode terbesar (maksimum) di sub-pohon, atau nullptr jika kosong
    if (root == nullptr) {
        return nullptr;
    }

    adrNodeMenu curr = root;
    while (curr->right != nullptr) {
        curr = curr->right;
    }
    return curr;
}

adrNodeMenu deleteNodeMenuRec(adrNodeMenu root, string kodeMenu, adrNodeMenu &dihapus) {
    // I.S. Terdefinisi root sub-pohon node, string kodeMenu, dan variabel keluaran dihapus
    // F.S. Menghapus node dengan kodeMenu (kasus daun, 1 anak, atau 2 anak) jika ada; menyimpan alamat node terhapus di dihapus (atau nullptr jika tidak ada)
    if (root == nullptr) {
        dihapus = nullptr;
        return nullptr;
    }

    if (kodeMenu < root->info.kode) {
        root->left = deleteNodeMenuRec(root->left, kodeMenu, dihapus);
        return root;
    } else if (kodeMenu > root->info.kode) {
        root->right = deleteNodeMenuRec(root->right, kodeMenu, dihapus);
        return root;
    }

    // Node target ditemukan
    dihapus = root;

    // Kasus 1: Daun (0 anak) atau Kasus 2: Hanya punya anak kanan
    if (root->left == nullptr) {
        adrNodeMenu temp = root->right;
        dihapus->left = nullptr;
        dihapus->right = nullptr;
        return temp;
    }

    // Kasus 2: Hanya punya anak kiri
    if (root->right == nullptr) {
        adrNodeMenu temp = root->left;
        dihapus->left = nullptr;
        dihapus->right = nullptr;
        return temp;
    }

    // Kasus 3: Mempunyai 2 anak -> ganti info dengan successor (minimum di sub-pohon kanan)
    adrNodeMenu succ = minNodeMenu(root->right);
    infotypeMenu infoAsli = root->info;
    infotypeMenu infoSucc = succ->info;

    adrNodeMenu nodeDihapusSucc = nullptr;
    root->right = deleteNodeMenuRec(root->right, infoSucc.kode, nodeDihapusSucc);

    // Buat node lepas yang merepresentasikan node asli yang dihapus
    dihapus = new elmNodeMenu;
    dihapus->info = infoAsli;
    dihapus->left = nullptr;
    dihapus->right = nullptr;
    if (nodeDihapusSucc != nullptr) {
        dealokasiNodeMenu(nodeDihapusSucc);
    }

    root->info = infoSucc;
    return root;
}

bool deleteMenuByKode(TreeMenu &T, string kodeMenu, adrNodeMenu &dihapus) {
    // I.S. Terdefinisi TreeMenu T, string kodeMenu, dan variabel keluaran dihapus
    // F.S. Menghapus node dengan kodeMenu dari T jika ada; mengembalikan true jika berhasil dihapus, false jika tidak ditemukan
    dihapus = nullptr;
    if (isEmptyTreeMenu(T)) {
        return false;
    }

    T.root = deleteNodeMenuRec(T.root, kodeMenu, dihapus);
    return (dihapus != nullptr);
}

void traversalInOrder(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Menampilkan seluruh info menu secara In-Order (left - root - right)
    if (root != nullptr) {
        traversalInOrder(root->left);
        cout << "[" << root->info.kode << "] " << root->info.nama
             << " (" << root->info.kategori << ") - Rp" << root->info.harga << endl;
        traversalInOrder(root->right);
    }
}

void traversalPreOrder(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Menampilkan seluruh info menu secara Pre-Order (root - left - right)
    if (root != nullptr) {
        cout << "[" << root->info.kode << "] " << root->info.nama
             << " (" << root->info.kategori << ") - Rp" << root->info.harga << endl;
        traversalPreOrder(root->left);
        traversalPreOrder(root->right);
    }
}

void traversalPostOrder(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Menampilkan seluruh info menu secara Post-Order (left - right - root)
    if (root != nullptr) {
        traversalPostOrder(root->left);
        traversalPostOrder(root->right);
        cout << "[" << root->info.kode << "] " << root->info.nama
             << " (" << root->info.kategori << ") - Rp" << root->info.harga << endl;
    }
}

int heightTreeMenu(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Mengembalikan tinggi pohon (-1 jika kosong, 0 jika hanya root)
    if (root == nullptr) {
        return -1;
    }

    int kiri = heightTreeMenu(root->left);
    int kanan = heightTreeMenu(root->right);
    return 1 + (kiri > kanan ? kiri : kanan);
}

int countNodesMenu(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Mengembalikan jumlah seluruh node pada sub-pohon
    if (root == nullptr) {
        return 0;
    }

    return 1 + countNodesMenu(root->left) + countNodesMenu(root->right);
}

void clearTreeMenuRec(adrNodeMenu root) {
    // I.S. Terdefinisi root sub-pohon node
    // F.S. Seluruh node pada sub-pohon dihapus dan didealokasi secara post-order
    if (root != nullptr) {
        clearTreeMenuRec(root->left);
        clearTreeMenuRec(root->right);
        delete root;
    }
}

void clearTreeMenu(TreeMenu &T) {
    // I.S. Terdefinisi TreeMenu T
    // F.S. Seluruh node di T didealokasi dan T.root diset menjadi nullptr
    clearTreeMenuRec(T.root);
    T.root = nullptr;
}