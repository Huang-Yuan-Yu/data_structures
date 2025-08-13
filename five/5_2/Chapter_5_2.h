#ifndef MY_CPP_PROJECT_CHAPTER_5_2_H
#define MY_CPP_PROJECT_CHAPTER_5_2_H

#include <string>

#define MaxSize 100
typedef struct {
    int value;
    bool isEmpty;
} TreeNode;

struct TreeNode1 {
    int value;
    bool isEmpty;
};
//struct TreeNode1 treeNode1{};

struct ElementType {
    int value;
};
typedef struct BinaryTreeNode {
    ElementType data;
    BinaryTreeNode *leftChild, *rightChild;
    BinaryTreeNode *parent; // 三叉链表：父指针指针
} BinTNode, *BinTN;

typedef struct LinkNode {
    BinTN b;
    struct LinkNode *linkNode;
} linkNode;
typedef struct LinkQueue {
    linkNode *front, *rear;
} linkQueue;

typedef struct ThreadNode {
    int data;
    struct ThreadNode *leftChild, *rightChild;
    int leftTag, rightTag;
} ThreadNode, *ThreadTree;

class Chapter_5_2 {
public:
    static void printString(const std::__cxx11::basic_string<char> &str);

    static void testTreeNode();

    static void testBinTN();
};

class Chapter_5_2_3 {
public:
    static void findPre(BinTN t);

    static void createInThread(ThreadTree &tree);

    static ThreadTree createNode(int value);

    static ThreadTree *findSuccessorNode(ThreadTree &node);

    static void traversalTree(ThreadTree root);

    static ThreadTree *findPredecessor(ThreadTree &node);

    static ThreadTree *findPreSuccessor(ThreadTree &node);
};

#endif
