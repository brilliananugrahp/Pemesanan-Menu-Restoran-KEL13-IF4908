#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <string>

using namespace std;

struct infotypeMenu {
    string kode;
    string nama;
    string kategori;
    int harga;
};

typedef struct elmNodeMenu *adrNodeMenu;

struct elmNodeMenu {
    infotypeMenu info;
    adrNodeMenu left;
    adrNodeMenu right;
};

struct TreeMenu {
    adrNodeMenu root;
};

void createTreeMenu(TreeMenu &T);
bool isEmptyTreeMenu(const TreeMenu &T);
adrNodeMenu alokasiNodeMenu(infotypeMenu x);
void dealokasiNodeMenu(adrNodeMenu &P);
adrNodeMenu insertNodeMenuRec(adrNodeMenu root, adrNodeMenu P);
void insertMenu(TreeMenu &T, adrNodeMenu P);
adrNodeMenu findMenuRec(adrNodeMenu root, string kodeMenu);
adrNodeMenu findMenu(const TreeMenu &T, string kodeMenu);
adrNodeMenu minNodeMenu(adrNodeMenu root);
adrNodeMenu maxNodeMenu(adrNodeMenu root);
adrNodeMenu deleteNodeMenuRec(adrNodeMenu root, string kodeMenu, adrNodeMenu &dihapus);
bool deleteMenuByKode(TreeMenu &T, string kodeMenu, adrNodeMenu &dihapus);
void traversalInOrder(adrNodeMenu root);
void traversalPreOrder(adrNodeMenu root);
void traversalPostOrder(adrNodeMenu root);
int heightTreeMenu(adrNodeMenu root);
int countNodesMenu(adrNodeMenu root);
void clearTreeMenuRec(adrNodeMenu root);
void clearTreeMenu(TreeMenu &T);

#endif