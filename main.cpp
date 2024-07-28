#include <iostream>

#include "five/5_2_2/Chapter_5_2.h"

using namespace std;

void chapter_5_2_2() {
    Chapter_5_2::printString("黄YY学习C++");
    Chapter_5_2::testTreeNode();
    Chapter_5_2::testBinTN();
}

void chapter_5_2_3() {
    auto b = new BinTNode;
    b->data.value = 666;
    b->leftChild = nullptr;
    b->rightChild = nullptr;
    Chapter_5_2_3::findPre(b);
}

void chapter_5_3_2() {
    // 创建二叉树
    ThreadTree root = Chapter_5_2_3::createNode(1);
    root->leftChild = Chapter_5_2_3::createNode(2);
    root->rightChild = Chapter_5_2_3::createNode(3);
    root->leftChild->leftChild = Chapter_5_2_3::createNode(4);
    root->leftChild->rightChild = Chapter_5_2_3::createNode(5);
    root->rightChild->leftChild = Chapter_5_2_3::createNode(6);
    root->rightChild->rightChild = Chapter_5_2_3::createNode(7);
    std::cout << "开始创建线索二叉树：" << std::endl;
    Chapter_5_2_3::createInThread(root);
    std::cout << "创建线索二叉树成功！" << std::endl;

    ThreadTree *findNode = Chapter_5_2_3::findSuccessorNode(root->leftChild);
    Chapter_5_2_3::traversalTree(root);
}

int main() {
    //chapter_5_2_2();
    //chapter_5_2_3();
    chapter_5_3_2();
    return 0;
}
