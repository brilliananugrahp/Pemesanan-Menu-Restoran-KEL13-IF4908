#ifndef RELASI_H
#define RELASI_H

#include <iostream>
#include <string>
#include "pesanan.h"
#include "menu.h"

using namespace std;

struct infotypeRelasi {
    int jumlahPorsi;
    string catatan;
};

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    infotypeRelasi info;
    adrPesanan pesanan;
    adrNodeMenu menu;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);
bool isEmptyRelasi(const ListRelasi &L);
adrRelasi alokasiRelasi(adrPesanan P, adrNodeMenu M, int jumlahPorsi, string catatan);
void dealokasiRelasi(adrRelasi &R);
void insertFirstRelasi(ListRelasi &L, adrRelasi R);
adrRelasi findRelasi(const ListRelasi &L, adrPesanan P, adrNodeMenu M);
bool deleteRelasiTertentu(ListRelasi &L, adrPesanan P, adrNodeMenu M, adrRelasi &R);
void deleteRelasiByPesanan(ListRelasi &L, adrPesanan P);
void deleteRelasiByMenu(ListRelasi &L, adrNodeMenu M);
bool ubahJumlahPorsi(ListRelasi &L, adrPesanan P, adrNodeMenu M, int porsiBaru);
int countRelasiByPesanan(const ListRelasi &L, adrPesanan P);
int countRelasiByMenu(const ListRelasi &L, adrNodeMenu M);
void clearListRelasi(ListRelasi &L);

#endif