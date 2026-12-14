#include <iostream>
#include "menu.h"
#include "pesanan.h"
#include "relasi.h"

using namespace std;

int main() {
    TreeMenu T;
    ListPesanan LP;
    ListRelasi LR;

    createTreeMenu(T);
    createListPesanan(LP);
    createListRelasi(LR);

    int pilihan = -1;

    while (pilihan != 0) {
        cout << endl;
        cout << "  SISTEM PEMESANAN MENU RESTORAN"  << endl;
        cout << "==========================================" << endl;
        cout << "--- KELOLA MENU (BST) ---" << endl;
        cout << "1.  Tambah Menu Baru" << endl;
        cout << "2.  Tampilkan Semua Menu (In-Order / Pre-Order / Post-Order)" << endl;
        cout << "3.  Cari Menu berdasarkan Kode" << endl;
        cout << "4.  Info Statistik Tree Menu (Min, Max, Tinggi, Jumlah)" << endl;
        cout << "5.  Hapus Menu berdasarkan Kode" << endl;
        cout << "--- KELOLA PESANAN (SLL) ---" << endl;
        cout << "6.  Tambah Pesanan Baru" << endl;
        cout << "7.  Tampilkan Semua Pesanan" << endl;
        cout << "8.  Cari Pesanan (Nomor Pesanan / Nomor Meja)" << endl;
        cout << "9.  Ubah Status Pembayaran Pesanan" << endl;
        cout << "10. Hapus Pesanan berdasarkan Nomor" << endl;
        cout << "--- KELOLA RELASI PESANAN & MENU (MLL) ---" << endl;
        cout << "11. Tambah Item Menu ke Pesanan" << endl;
        cout << "12. Tampilkan Detail Pesanan & Hitung Total Bayar" << endl;
        cout << "13. Ubah Jumlah Porsi Item pada Pesanan" << endl;
        cout << "14. Hapus Item Menu Tertentu dari Pesanan" << endl;
        cout << "15. Cek Jumlah Item per Pesanan / Popularitas Menu" << endl;
        cout << "0.  Keluar & Bersihkan Memori" << endl;
        cout << "==========================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            infotypeMenu dataMenu;
            cout << "Kode Menu (tanpa spasi)    : ";
            cin >> dataMenu.kode;
            cout << "Nama Menu (tanpa spasi)    : ";
            cin >> dataMenu.nama;
            cout << "Kategori (Makanan/Minuman) : ";
            cin >> dataMenu.kategori;
            cout << "Harga                      : ";
            cin >> dataMenu.harga;

            if (findMenu(T, dataMenu.kode) != nullptr) {
                cout << "Gagal: Kode menu sudah terdaftar." << endl;
            } else {
                adrNodeMenu P = alokasiNodeMenu(dataMenu);
                insertMenu(T, P);
                cout << "Menu berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            if (isEmptyTreeMenu(T)) {
                cout << "Data menu masih kosong." << endl;
            } else {
                int jenis;
                cout << "Pilih Traversal (1. In-Order, 2. Pre-Order, 3. Post-Order): ";
                cin >> jenis;
                if (jenis == 1) {
                    cout << "--- Daftar Menu (In-Order) ---" << endl;
                    traversalInOrder(T.root);
                } else if (jenis == 2) {
                    cout << "--- Daftar Menu (Pre-Order) ---" << endl;
                    traversalPreOrder(T.root);
                } else if (jenis == 3) {
                    cout << "--- Daftar Menu (Post-Order) ---" << endl;
                    traversalPostOrder(T.root);
                } else {
                    cout << "Pilihan traversal tidak valid." << endl;
                }
            }
        } else if (pilihan == 3) {
            string kode;
            cout << "Masukkan Kode Menu: ";
            cin >> kode;
            adrNodeMenu M = findMenu(T, kode);
            if (M != nullptr) {
                cout << "Ditemukan: [" << M->info.kode << "] " << M->info.nama
                     << " (" << M->info.kategori << ") - Rp" << M->info.harga << endl;
            } else {
                cout << "Menu tidak ditemukan." << endl;
            }
        } else if (pilihan == 4) {
            if (isEmptyTreeMenu(T)) {
                cout << "Tree menu kosong." << endl;
            } else {
                adrNodeMenu minM = minNodeMenu(T.root);
                adrNodeMenu maxM = maxNodeMenu(T.root);
                cout << "Jumlah Total Menu : " << countNodesMenu(T.root) << endl;
                cout << "Tinggi Tree       : " << heightTreeMenu(T.root) << endl;
                cout << "Kode Terkecil     : " << minM->info.kode << " (" << minM->info.nama << ")" << endl;
                cout << "Kode Terbesar     : " << maxM->info.kode << " (" << maxM->info.nama << ")" << endl;
            }
        } else if (pilihan == 5) {
            string kode;
            cout << "Masukkan Kode Menu yang akan dihapus: ";
            cin >> kode;
            adrNodeMenu M = findMenu(T, kode);
            if (M == nullptr) {
                cout << "Menu tidak ditemukan." << endl;
            } else {
                deleteRelasiByMenu(LR, M);
                adrNodeMenu dihapus = nullptr;
                if (deleteMenuByKode(T, kode, dihapus)) {
                    dealokasiNodeMenu(dihapus);
                    cout << "Menu beserta relasi terkait berhasil dihapus." << endl;
                }
            }
        } else if (pilihan == 6) {
            string noPesanan;
            int noMeja;
            cout << "Nomor Pesanan (tanpa spasi): ";
            cin >> noPesanan;
            cout << "Nomor Meja                 : ";
            cin >> noMeja;

            if (findPesananByNomor(LP, noPesanan) != nullptr) {
                cout << "Gagal: Nomor pesanan sudah ada." << endl;
            } else {
                adrPesanan P = alokasiPesanan(noPesanan, noMeja, false);
                insertLastPesanan(LP, P);
                cout << "Pesanan berhasil dibuat (Status: Belum Bayar)." << endl;
            }
        } else if (pilihan == 7) {
            printSemuaPesanan(LP);
        } else if (pilihan == 8) {
            int mode;
            cout << "Cari berdasarkan (1. Nomor Pesanan, 2. Nomor Meja): ";
            cin >> mode;
            if (mode == 1) {
                string noPesanan;
                cout << "Masukkan Nomor Pesanan: ";
                cin >> noPesanan;
                adrPesanan P = findPesananByNomor(LP, noPesanan);
                if (P != nullptr) {
                    cout << "Ditemukan -> No. Pesanan: " << P->info.nomorPesanan
                         << " | Meja: " << P->info.nomorMeja
                         << " | Status: " << (P->info.statusBayar ? "Lunas" : "Belum Bayar") << endl;
                } else {
                    cout << "Pesanan tidak ditemukan." << endl;
                }
            } else if (mode == 2) {
                int noMeja, filter;
                cout << "Masukkan Nomor Meja: ";
                cin >> noMeja;
                cout << "Hanya yang belum bayar? (1. Ya, 0. Semua): ";
                cin >> filter;
                adrPesanan P = findPesananByMeja(LP, noMeja, (filter == 1));
                if (P != nullptr) {
                    cout << "Ditemukan -> No. Pesanan: " << P->info.nomorPesanan
                         << " | Meja: " << P->info.nomorMeja
                         << " | Status: " << (P->info.statusBayar ? "Lunas" : "Belum Bayar") << endl;
                } else {
                    cout << "Pesanan pada meja tersebut tidak ditemukan." << endl;
                }
            } else {
                cout << "Pilihan tidak valid." << endl;
            }
        } else if (pilihan == 9) {
            string noPesanan;
            int status;
            cout << "Masukkan Nomor Pesanan: ";
            cin >> noPesanan;
            cout << "Status Baru (1. Lunas, 0. Belum Bayar): ";
            cin >> status;

            if (ubahStatusBayar(LP, noPesanan, (status == 1))) {
                cout << "Status pembayaran berhasil diperbarui." << endl;
            } else {
                cout << "Pesanan tidak ditemukan." << endl;
            }
        } else if (pilihan == 10) {
            string noPesanan;
            cout << "Masukkan Nomor Pesanan yang akan dihapus: ";
            cin >> noPesanan;
            adrPesanan P = findPesananByNomor(LP, noPesanan);
            if (P == nullptr) {
                cout << "Pesanan tidak ditemukan." << endl;
            } else {
                deleteRelasiByPesanan(LR, P);
                adrPesanan dihapus = nullptr;
                if (deletePesananByNomor(LP, noPesanan, dihapus)) {
                    dealokasiPesanan(dihapus);
                    cout << "Pesanan beserta seluruh itemnya berhasil dihapus." << endl;
                }
            }
        } else if (pilihan == 11) {
            string noPesanan, kodeMenu, catatan;
            int porsi;
            cout << "Nomor Pesanan          : ";
            cin >> noPesanan;
            cout << "Kode Menu              : ";
            cin >> kodeMenu;

            adrPesanan P = findPesananByNomor(LP, noPesanan);
            adrNodeMenu M = findMenu(T, kodeMenu);

            if (P == nullptr || M == nullptr) {
                cout << "Gagal: Nomor pesanan atau kode menu tidak ditemukan." << endl;
            } else if (findRelasi(LR, P, M) != nullptr) {
                cout << "Menu sudah ada di pesanan ini. Gunakan opsi 13 untuk ubah porsi." << endl;
            } else {
                cout << "Jumlah Porsi           : ";
                cin >> porsi;
                cout << "Catatan (tanpa spasi)  : ";
                cin >> catatan;

                if (porsi > 0) {
                    adrRelasi R = alokasiRelasi(P, M, porsi, catatan);
                    insertFirstRelasi(LR, R);
                    cout << "Item menu berhasil ditambahkan ke pesanan." << endl;
                } else {
                    cout << "Jumlah porsi harus lebih dari 0." << endl;
                }
            }
        } else if (pilihan == 12) {
            string noPesanan;
            cout << "Masukkan Nomor Pesanan: ";
            cin >> noPesanan;
            adrPesanan P = findPesananByNomor(LP, noPesanan);

            if (P == nullptr) {
                cout << "Pesanan tidak ditemukan." << endl;
            } else {
                cout << "\n=== DETAIL PESANAN " << P->info.nomorPesanan << " ===" << endl;
                cout << "Nomor Meja   : " << P->info.nomorMeja << endl;
                cout << "Status Bayar : " << (P->info.statusBayar ? "Lunas" : "Belum Bayar") << endl;
                cout << "Daftar Item  :" << endl;

                adrRelasi R = LR.first;
                int totalBayar = 0;
                int nomor = 1;
                while (R != nullptr) {
                    if (R->pesanan == P) {
                        int subtotal = R->info.jumlahPorsi * R->menu->info.harga;
                        totalBayar = totalBayar + subtotal;
                        cout << nomor << ". " << R->menu->info.nama
                             << " (" << R->info.jumlahPorsi << " x Rp" << R->menu->info.harga << ")"
                             << " = Rp" << subtotal
                             << " | Catatan: " << R->info.catatan << endl;
                        nomor++;
                    }
                    R = R->next;
                }

                if (nomor == 1) {
                    cout << "(Belum ada item menu yang dipesan)" << endl;
                }
                cout << "Total Tagihan: Rp" << totalBayar << endl;
            }
        } else if (pilihan == 13) {
            string noPesanan, kodeMenu;
            int porsiBaru;
            cout << "Nomor Pesanan    : ";
            cin >> noPesanan;
            cout << "Kode Menu        : ";
            cin >> kodeMenu;
            cout << "Jumlah Porsi Baru: ";
            cin >> porsiBaru;

            adrPesanan P = findPesananByNomor(LP, noPesanan);
            adrNodeMenu M = findMenu(T, kodeMenu);

            if (P != nullptr && M != nullptr && ubahJumlahPorsi(LR, P, M, porsiBaru)) {
                cout << "Jumlah porsi berhasil diubah." << endl;
            } else {
                cout << "Gagal mengubah porsi (data tidak ditemukan atau porsi <= 0)." << endl;
            }
        } else if (pilihan == 14) {
            string noPesanan, kodeMenu;
            cout << "Nomor Pesanan: ";
            cin >> noPesanan;
            cout << "Kode Menu    : ";
            cin >> kodeMenu;

            adrPesanan P = findPesananByNomor(LP, noPesanan);
            adrNodeMenu M = findMenu(T, kodeMenu);
            adrRelasi R = nullptr;

            if (P != nullptr && M != nullptr && deleteRelasiTertentu(LR, P, M, R)) {
                dealokasiRelasi(R);
                cout << "Item menu berhasil dihapus dari pesanan." << endl;
            } else {
                cout << "Gagal menghapus item (pesanan, menu, atau relasi tidak ditemukan)." << endl;
            }
        } else if (pilihan == 15) {
            int cek;
            cout << "Hitung berdasarkan (1. Item per Pesanan, 2. Pesanan per Menu): ";
            cin >> cek;
            if (cek == 1) {
                string noPesanan;
                cout << "Masukkan Nomor Pesanan: ";
                cin >> noPesanan;
                adrPesanan P = findPesananByNomor(LP, noPesanan);
                if (P != nullptr) {
                    cout << "Jumlah jenis menu dipesan: " << countRelasiByPesanan(LR, P) << endl;
                } else {
                    cout << "Pesanan tidak ditemukan." << endl;
                }
            } else if (cek == 2) {
                string kodeMenu;
                cout << "Masukkan Kode Menu: ";
                cin >> kodeMenu;
                adrNodeMenu M = findMenu(T, kodeMenu);
                if (M != nullptr) {
                    cout << "Menu " << M->info.nama << " dipesan pada "
                         << countRelasiByMenu(LR, M) << " transaksi pesanan." << endl;
                } else {
                    cout << "Menu tidak ditemukan." << endl;
                }
            } else {
                cout << "Pilihan tidak valid." << endl;
            }
        } else if (pilihan == 0) {
            clearListRelasi(LR);
            clearListPesanan(LP);
            clearTreeMenu(T);
            cout << "Semua memori dibersihkan. Program selesai." << endl;
        } else {
            cout << "Pilihan menu tidak valid." << endl;
        }
    }
    return 0;
}