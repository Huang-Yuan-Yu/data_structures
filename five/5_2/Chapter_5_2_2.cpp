#include "Chapter_5_2.h"
#include <iostream>

void Chapter_5_2::printString(const std::string &str) {
    std::cout << str << std::endl;
}

void Chapter_5_2::testTreeNode() {
    TreeNode treeNode[MaxSize];
    for (auto &i: treeNode) {
        i.isEmpty = true;
    }
};

void Chapter_5_2::testBinTN() {
    BinTN root;
    root = (BinTN) malloc(sizeof(BinTNode));
    root->data = {1};
    root->leftChild = nullptr;
    root->rightChild = nullptr;

    BinTN newNode;
    newNode = (BinTN) malloc(sizeof(BinTNode));
    newNode->data = {2};
    newNode->leftChild = nullptr;
    newNode->rightChild = nullptr;

    root->leftChild = newNode;

    free(root);
    free(newNode);
}
