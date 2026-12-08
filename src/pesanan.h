#ifndef PESANAN_H
#define PESANAN_H

#include <iostream>
using namespace std;

struct infotypePesanan {
    string nomorPesanan;
    int nomorMeja;

    // true = lunas, //false = belum bayar
    bool statusBayar; 
};

typedef struct elmPesanan *adrPesanan;

struct elmPesanan {
    infotypePesanan info;
    adrPesanan next;
};

struct ListPesanan {
    adrPesanan first;
};

void createListPesanan(ListPesanan &L);
bool isEmptyPesanan(const ListPesanan &L);
adrPesanan alokasiPesanan(string nomorPesanan, int nomorMeja, bool statusBayar = false);
void dealokasiPesanan(adrPesanan &P);

void insertLastPesanan(ListPesanan &L, adrPesanan P);
adrPesanan findPesananByNomor(const ListPesanan &L, string nomorPesanan);
adrPesanan findPesananByMeja(const ListPesanan &L, int nomorMeja, bool hanyaBelumBayar = false);

bool deletePesananByNomor(ListPesanan &L, string nomorPesanan, adrPesanan &P);
bool ubahStatusBayar(ListPesanan &L, string nomorPesanan, bool statusBayar);

void printSemuaPesanan(const ListPesanan &L);
void clearListPesanan(ListPesanan &L);

#endif
