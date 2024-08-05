#include <iostream>

//
// Created by HYY on 2024/7/28.
//
class Service5_4 {
private:
#define MaxTreeSize 100
    typedef struct {
        int data;
        int parentIndex;
    } PTNode;
    typedef struct {
        PTNode tree[MaxTreeSize];
        int count;
    } ParentTree;

    struct CTNode {
        int child;
        struct CTNode *next;
    };
    typedef struct {
        int data;
        struct CTNode *firstChild;
    } ChildTreeBox;
    typedef struct {
        ChildTreeBox tree[MaxTreeSize];
        int count, rootIndex;
    } ChildTree;

    typedef struct ChildBrotherNode {
        int data;
        struct ChildBrotherNode *fistChild, *rightBrother;
    } CBNode, *CBTree;
public:
    static void print() {
        std::cout << "好！";
    }
};