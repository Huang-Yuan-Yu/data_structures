//
// Created by HYY on 2024/8/3.
//

#include <climits>
#include <iostream>

#define MaxVertexNumber 100

class Part6_2 {
private:
    typedef struct {
        char vertex[MaxVertexNumber];
        bool edge[MaxVertexNumber][MaxVertexNumber];
        int vertexNumber, arcNumber;
    } AdjacencyMatrix;

    typedef struct {
        char vertex[MaxVertexNumber];
        int edge[MaxVertexNumber][MaxVertexNumber];
        int vertexNumber, arcNumber;
    } WeightedGraph;

    typedef struct ArcNode {
        int adjacencyVertex;
        struct ArcNode *nextNode;
        int arcWeighted;
    } ArcNode;
    typedef struct VertexNode {
        int data;
        ArcNode *first;
    } VertexNode, AdjacencyList[MaxVertexNumber];
    typedef struct {
        AdjacencyList adjacencyList;
        int vertexNumber, arcNumber;
    } AdjacencyListGraph;

public:
    void test() {
        int max = INT_MAX;
        std::cout << max << std::endl;

    }
};