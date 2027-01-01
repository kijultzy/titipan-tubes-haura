#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "MLL.h"
#include <iostream>
using namespace std;

typedef struct NodeBST *adrNode;

struct InfotypeBST {
    string kodeSKU;
    adrGudang lokasiGudang;
};

struct NodeBST {
    InfotypeBST info;
    adrNode left;
    adrNode right;
};

void createBST(adrNode &root);
adrNode alokasiNodeBST(string kodeSKU, adrGudang lokasi);
void insertBST(adrNode &root, adrNode baru);
adrNode searchBST(adrNode root, string kodeSKU);
adrNode findMinNode(adrNode root);
void deleteBST(adrNode &root, string kodeSKU, adrNode &deletedNode);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
string findMinSKU(adrNode root);
string findMaxSKU(adrNode root);
int heightBST(adrNode root);
int countNodesBST(adrNode root);
void showStatistikBST(adrNode root);


#endif // BST_H_INCLUDED
