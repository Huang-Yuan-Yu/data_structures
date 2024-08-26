//
// Created by HYY on 2024/8/12.
//

#include <iostream>
#include <vector>

#define MaxSize 12

class Part7_3 {
private:
    typedef struct BinarySortTree {
        int key;
        BinarySortTree *leftChild, *rightChild;
    } *BST;

    BST SearchBST(BST tree, int searchKey) {
        while (tree != nullptr && tree->key != searchKey) {
            if (searchKey < tree->key) {
                tree = tree->leftChild;
                std::cout << "往左走，当前结点为：" << tree->key << std::endl;
            } else {
                tree = tree->rightChild;
                std::cout << "往右走，当前结点为：" << tree->key << std::endl;
            }
        }
        return tree;
    }

    BST RecursiveSearchBST(BST tree, int searchKey) {
        if (tree == nullptr) {
            return nullptr;
        }
        if (tree->key == searchKey) {
            return tree;
        } else if (searchKey < tree->key) {
            std::cout << "往左走，当前结点为：" << tree->key << std::endl;
            return RecursiveSearchBST(tree->leftChild, searchKey);
        } else {
            std::cout << "往右走，当前结点为：" << tree->key << std::endl;
            return RecursiveSearchBST(tree->rightChild, searchKey);
        }
    }

    int Recursive_BST_Insert(BST &tree, int insertKey) {
        if (tree == nullptr) {
            // 对子树进行修改，相当于插入
            tree = new BinarySortTree(insertKey, nullptr, nullptr);
            std::cout << "插入成功，当前结点为：" << tree->key << std::endl;
            return 1;
        }
        if (tree->key == insertKey) {
            std::cout << "插入失败，已存在该元素" << std::endl;
            return 0;
        } else if (insertKey < tree->key) {
            // 叶子结点的左孩子一定为空
            Recursive_BST_Insert(tree->leftChild, insertKey);
        } else {
            Recursive_BST_Insert(tree->rightChild, insertKey);
        }
        return -1;
    }

    int BST_Insert(BST &tree, int insertKey) {
        if (tree == nullptr) {
            tree = new BinarySortTree(insertKey, nullptr, nullptr);
            return 1;
        }
        BST currentTree = tree;
        BST parentTree = tree;
        while (currentTree != nullptr) {
            parentTree = currentTree;
            if (insertKey == currentTree->key) {
                std::cout << "插入失败，已存在该元素" << std::endl;
                return 0;
            } else if (insertKey < currentTree->key) {
                currentTree = currentTree->leftChild;
            } else {
                currentTree = currentTree->rightChild;
            }
        }
        currentTree = new BinarySortTree(insertKey, nullptr, nullptr);
        if (currentTree->key < parentTree->key) {
            parentTree->leftChild = currentTree;
        } else {
            parentTree->rightChild = currentTree;
        }
        std::cout << "插入成功，当前结点为：" << currentTree->key << std::endl;
        return 1;
    }

    bool CreateBST(BST &tree, const std::vector<int> &keys, int keysLength) {
        tree = nullptr;
        int i = 0;
        while (i < keysLength) {
            BST_Insert(tree, keys[i]);
            //Recursive_BST_Insert(tree, keys[i]);
            i++;
        }
        return true;
    }

    typedef struct AVLNode {
        int data;
        int balanced;
        AVLNode *leftChild, *rightChild;
    } *AVLTree;

    enum Color {
        RED,
        BLACK
    };
    typedef struct RedBlackNode {
        int key;
        RedBlackNode *parentNode;
        RedBlackNode *leftChild;
        RedBlackNode *rightChild;
        Color color;
    } *RedBlackTree;

public:
    void test() {
        testBST();
    }

    void testBST() {
        // 创建一棵简单的二叉排序树
        //       5
        //      / \
        //     3   7
        //    /     \
        //   2       8
        BST manualTree = new BinarySortTree{5,
                                            new BinarySortTree{3,
                                                               new BinarySortTree{2,
                                                                                  nullptr, nullptr
                                                               }, nullptr
                                            },
                                            new BinarySortTree{7, nullptr,
                                                               new BinarySortTree{8, nullptr, nullptr}
                                            }
        };
        std::vector<int> keys = {5, 7, 3, 8, 2};
        BST tree;
        CreateBST(tree, keys, 5);

        int searchKey = 7;
        SearchBST(tree, searchKey);
        BST recursiveSearchTree = RecursiveSearchBST(tree, searchKey);
        std::cout << "递归查找结果为：" << recursiveSearchTree->key << std::endl;
        //Recursive_BST_Insert(tree, 6);
        BST_Insert(tree, 6);
        // 清理内存
        delete tree->leftChild->leftChild;
        delete tree->leftChild;
        delete tree->rightChild->rightChild;
        delete tree->rightChild;
        delete tree;
    }
};

