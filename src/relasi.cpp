#include "relasi.h"

void createListRelasi(ListRelasi &L) {
    // I.S. Belum terbentuk ListRelasi kosong
    // F.S. Terbentuk ListRelasi kosong (L.first = nullptr)
    L.first = nullptr;
}

bool isEmptyRelasi(const ListRelasi &L) {
    // I.S. Terdefinisi ListRelasi L
    // F.S. Mengembalikan true jika L kosong, false jika tidak kosong
    return (L.first == nullptr);
}

adrRelasi alokasiRelasi(adrPesanan P, adrNodeMenu M, int jumlahPorsi, string catatan) {
    // I.S. Terdefinisi pointer pesanan P, pointer menu M, jumlahPorsi, dan catatan
    // F.S. Mengembalikan alamat elmRelasi baru jika P != nullptr dan M != nullptr, atau nullptr jika tidak valid
    if (P == nullptr || M == nullptr) {
        return nullptr;
    }

    adrRelasi R = new elmRelasi;
    R->pesanan = P;
    R->menu = M;
    R->info.jumlahPorsi = jumlahPorsi;
    R->info.catatan = catatan;
    R->next = nullptr;
    return R;
}

void dealokasiRelasi(adrRelasi &R) {
    // I.S. Terdefinisi pointer R
    // F.S. Memori yang ditunjuk R didealokasi dan R diset menjadi nullptr
    delete R;
    R = nullptr;
}

void insertFirstRelasi(ListRelasi &L, adrRelasi R) {
    // I.S. Terdefinisi ListRelasi L dan pointer R
    // F.S. Jika R != nullptr, R disisipkan di awal list (insert first)
    if (R != nullptr) {
        R->next = L.first;
        L.first = R;
    }
}

adrRelasi findRelasi(const ListRelasi &L, adrPesanan P, adrNodeMenu M) {
    // I.S. Terdefinisi ListRelasi L, pointer P (pesanan), dan pointer M (menu)
    // F.S. Mengembalikan alamat elmRelasi yang menghubungkan P dan M, atau nullptr jika tidak ditemukan
    adrRelasi curr = L.first;
    bool ketemu = false;

    while (curr != nullptr && !ketemu) {
        if (curr->pesanan == P && curr->menu == M) {
            ketemu = true;
        } else {
            curr = curr->next;
        }
    }

    return curr;
}

bool deleteRelasiTertentu(ListRelasi &L, adrPesanan P, adrNodeMenu M, adrRelasi &R) {
    // I.S. Terdefinisi ListRelasi L, pointer P (pesanan), pointer M (menu), dan variabel keluaran R
    // F.S. Jika relasi antara P dan M ditemukan, node dihapus dari L dan dialamatkan ke R (mengembalikan true); jika tidak ada, R = nullptr (mengembalikan false)
    R = nullptr;
    if (isEmptyRelasi(L)) {
        return false;
    }

    adrRelasi curr = L.first;
    adrRelasi prev = nullptr;
    bool ketemu = false;

    while (curr != nullptr && !ketemu) {
        if (curr->pesanan == P && curr->menu == M) {
            ketemu = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (!ketemu) {
        return false;
    }

    R = curr;
    if (prev == nullptr) {
        L.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    R->next = nullptr;
    return true;
}

void deleteRelasiByPesanan(ListRelasi &L, adrPesanan P) {
    // I.S. Terdefinisi ListRelasi L dan pointer P (pesanan)
    // F.S. Seluruh node relasi yang menunjuk ke P dihapus dan didealokasi dari L
    adrRelasi curr = L.first;
    adrRelasi prev = nullptr;

    while (curr != nullptr) {
        if (curr->pesanan == P) {
            adrRelasi hapus = curr;
            if (prev == nullptr) {
                L.first = curr->next;
                curr = L.first;
            } else {
                prev->next = curr->next;
                curr = prev->next;
            }
            dealokasiRelasi(hapus);
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void deleteRelasiByMenu(ListRelasi &L, adrNodeMenu M) {
    // I.S. Terdefinisi ListRelasi L dan pointer M (menu)
    // F.S. Seluruh node relasi yang menunjuk ke M dihapus dan didealokasi dari L
    adrRelasi curr = L.first;
    adrRelasi prev = nullptr;

    while (curr != nullptr) {
        if (curr->menu == M) {
            adrRelasi hapus = curr;
            if (prev == nullptr) {
                L.first = curr->next;
                curr = L.first;
            } else {
                prev->next = curr->next;
                curr = prev->next;
            }
            dealokasiRelasi(hapus);
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

bool ubahJumlahPorsi(ListRelasi &L, adrPesanan P, adrNodeMenu M, int porsiBaru) {
    // I.S. Terdefinisi ListRelasi L, pointer P (pesanan), pointer M (menu), dan porsiBaru
    // F.S. Jika relasi P dan M ditemukan serta porsiBaru > 0, jumlahPorsi diperbarui (mengembalikan true); jika tidak valid/tidak ditemukan, mengembalikan false
    if (porsiBaru <= 0) {
        return false;
    }

    adrRelasi R = findRelasi(L, P, M);
    if (R == nullptr) {
        return false;
    }

    R->info.jumlahPorsi = porsiBaru;
    return true;
}

int countRelasiByPesanan(const ListRelasi &L, adrPesanan P) {
    // I.S. Terdefinisi ListRelasi L dan pointer P (pesanan)
    // F.S. Mengembalikan jumlah jenis item/relasi yang dimiliki pesanan P
    int jumlah = 0;
    adrRelasi curr = L.first;

    while (curr != nullptr) {
        if (curr->pesanan == P) {
            jumlah++;
        }
        curr = curr->next;
    }

    return jumlah;
}

int countRelasiByMenu(const ListRelasi &L, adrNodeMenu M) {
    // I.S. Terdefinisi ListRelasi L dan pointer M (menu)
    // F.S. Mengembalikan jumlah pesanan yang berelasi dengan menu M
    int jumlah = 0;
    adrRelasi curr = L.first;

    while (curr != nullptr) {
        if (curr->menu == M) {
            jumlah++;
        }
        curr = curr->next;
    }

    return jumlah;
}

void clearListRelasi(ListRelasi &L) {
    // I.S. Terdefinisi ListRelasi L
    // F.S. Seluruh elemen pada L dihapus dan didealokasi hingga L kosong
    adrRelasi curr = L.first;

    while (curr != nullptr) {
        adrRelasi nextNode = curr->next;
        dealokasiRelasi(curr);
        curr = nextNode;
    }

    L.first = nullptr;
}