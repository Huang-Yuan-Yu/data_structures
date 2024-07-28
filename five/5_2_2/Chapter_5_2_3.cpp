//
// Created by HYY on 2024/7/24.
//

#include <iostream>
#include "Chapter_5_2.h"

BinTN targetNode;
BinTN preNode;
BinTN finalNode;

void visit(BinTN t) {
    std::cout << t->data.value << std::endl;
    if (t == targetNode) {
        finalNode = preNode;
    } else {
        preNode = t;
    }
}

void Chapter_5_2_3::findPre(BinTN t) {
    if (t == nullptr) {
        return;
    }
    findPre(t->leftChild);
    visit(t);
    findPre(t->rightChild);
}

ThreadTree Chapter_5_2_3::createNode(int value) {
    auto newNode = new ThreadNode();
    newNode->data = value;
    newNode->leftChild = nullptr;
    newNode->rightChild = nullptr;
    newNode->leftTag = 0;
    newNode->rightTag = 0;
    return newNode;
}

void visitInThread(ThreadTree &currentNode, ThreadTree &pre) {
    if (currentNode->leftChild == nullptr) {
        currentNode->leftChild = pre;
        currentNode->leftTag = 1;
    }
    if (pre != nullptr && pre->rightChild == nullptr) {
        pre->rightChild = currentNode;
        pre->rightTag = 1;
    }
    pre = currentNode;
    std::cout << pre->data << std::endl;
}

void InThread(ThreadTree &currentNode, ThreadTree &pre) {
    if (currentNode == nullptr) {
        return;
    }
    if (currentNode->leftTag == 0) {
        InThread(currentNode->leftChild, pre);
    }
    visitInThread(currentNode, pre);
    InThread(currentNode->rightChild, pre);
}

void Chapter_5_2_3::createInThread(ThreadTree &tree) {
    if (tree == nullptr) {
        std::cout << "树为空";
        return;
    }
    ThreadTree pre = nullptr;
    InThread(tree, pre);
    if (pre->rightChild == nullptr) {
        pre->leftTag = 1;
    }
}

ThreadTree *findInfixOrderFirstNode(ThreadTree &p) {
    while (p->leftTag == 0) {
        p = p->leftChild;
    }
    return &p;
}

ThreadTree *Chapter_5_2_3::findSuccessorNode(ThreadTree &node) {
    if (node->rightTag == 1) {
        return &node->rightChild;
    } else {
        return findInfixOrderFirstNode(node->rightChild);
    }
}

ThreadTree *findInfixOrderLastNode(ThreadTree &p) {
    while (p->rightTag == 0) {
        p = p->rightChild;
    }
    return &p;
}

ThreadTree *Chapter_5_2_3::findPredecessor(ThreadTree &node) {
    if (node->leftTag == 1) {
        return &node->leftChild;
    } else {
        return findInfixOrderLastNode(node->leftChild);
    }
}

ThreadTree *Chapter_5_2_3::findPreSuccessor(ThreadTree &node){
    if (node->rightTag == 1) {
        return &node->rightChild;
    } else if (node->leftChild != nullptr) {
        return findInfixOrderFirstNode(node->leftChild);
    } else if (node->leftChild == nullptr) {
        return findInfixOrderFirstNode(node->rightChild);
    }
    return nullptr;
}

void Chapter_5_2_3::traversalTree(ThreadTree root) {
    ThreadTree pre = nullptr;
    for (auto *p = findInfixOrderFirstNode(root);
         *p != nullptr;
         *p = *findSuccessorNode(*p)) {
        visitInThread(*p, pre);
    }
}