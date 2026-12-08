#include "pesanan.h"

void createListPesanan(ListPesanan &L) {
    L.first = nullptr;
}

bool isEmptyPesanan(const ListPesanan &L) {
    return (L.first == nullptr);
}

adrPesanan alokasiPesanan(string nomorPesanan, int nomorMeja, bool statusBayar) {
    adrPesanan P = new elmPesanan;
    P->info.nomorPesanan = nomorPesanan;
    P->info.nomorMeja = nomorMeja;
    P->info.statusBayar = statusBayar;
    P->next = nullptr;
    return P;
}

void dealokasiPesanan(adrPesanan &P) {
    delete P;
    P = nullptr;
}

void insertLastPesanan(ListPesanan &L, adrPesanan P) {
    if (P == nullptr) return;

    if (isEmptyPesanan(L)) {
        L.first = P;
    } else {
        adrPesanan Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrPesanan findPesananByNomor(const ListPesanan &L, string nomorPesanan) {
    adrPesanan Q = L.first;
    while (Q != nullptr) {
        if (Q->info.nomorPesanan == nomorPesanan) {
            return Q;
        }
        Q = Q->next;
    }
    return nullptr;
}

adrPesanan findPesananByMeja(const ListPesanan &L, int nomorMeja, bool hanyaBelumBayar) {
    adrPesanan Q = L.first;
    while (Q != nullptr) {
        if (Q->info.nomorMeja == nomorMeja) {
            if (!hanyaBelumBayar || !Q->info.statusBayar) {
                return Q;
            }
        }
        Q = Q->next;
    }
    return nullptr;
}

bool deletePesananByNomor(ListPesanan &L, string nomorPesanan, adrPesanan &P) {
    P = nullptr;
    if (isEmptyPesanan(L)) return false;

    adrPesanan curr = L.first;
    adrPesanan prev = nullptr;

    while (curr != nullptr && curr->info.nomorPesanan != nomorPesanan) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) return false;

    P = curr;
    if (prev == nullptr) {
        L.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    P->next = nullptr;
    return true;
}

bool ubahStatusBayar(ListPesanan &L, string nomorPesanan, bool statusBayar) {
    adrPesanan P = findPesananByNomor(L, nomorPesanan);
    if (P == nullptr) return false;

    P->info.statusBayar = statusBayar;
    return true;
}

void printSemuaPesanan(const ListPesanan &L) {
    if (isEmptyPesanan(L)) {
        cout << "Belum ada data pesanan." << endl;
        return;
    }

    cout << "=== Daftar Pesanan ===" << endl;
    adrPesanan Q = L.first;
    int no = 1;
    while (Q != nullptr) {
        cout << no << ". No. Pesanan : " << Q->info.nomorPesanan << endl;
        cout << "   No. Meja    : " << Q->info.nomorMeja << endl;
        cout << "   Status Bayar: " << (Q->info.statusBayar ? "Lunas" : "Belum Bayar") << endl;
        cout << "------------------------" << endl;
        Q = Q->next;
        no++;
    }
}

void clearListPesanan(ListPesanan &L) {
    adrPesanan Q = L.first;
    while (Q != nullptr) {
        adrPesanan nextNode = Q->next;
        dealokasiPesanan(Q);
        Q = nextNode;
    }
    L.first = nullptr;
}
