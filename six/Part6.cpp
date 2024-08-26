//
// Created by HYY on 2024/8/3.
//

#include <climits>
#include <iostream>
#include <vector>

#define MaxVertexNumber 10
#define QueueMaxSize 100

class Part6 {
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
    } WeightedAdjacencyMatrix;

    typedef struct ArcNode {
        int adjacencyVertex;
        struct ArcNode *nextNode;
        int arcWeighted;
    } ArcNode;
    typedef struct VertexNode {
        int data;
        ArcNode *firstArc;
    } VertexNode, AdjacencyList[MaxVertexNumber];
    typedef struct {
        AdjacencyList adjacencyList;
        int vertexNumber, arcNumber;
    } AdjacencyListGraph;

    // 6.3
    bool visited[MaxVertexNumber];

    void InitVisited() {
        for (bool &i: visited) {
            i = false;
        }
    }

    typedef struct {
        VertexNode array[QueueMaxSize];
        int intArray[QueueMaxSize];
        int front, rear;
    } Queue;

    static void InitQueue(Queue &queue) {
        queue.front = queue.rear = 0;
    }

    static bool EnterQueue(Queue &queue, VertexNode vertexNode) {
        if ((queue.rear + 1) % QueueMaxSize == queue.front) {
            return false;
        }
        queue.array[queue.rear] = vertexNode;
        queue.rear = (queue.rear + 1) % QueueMaxSize;
        return true;
    }

    static bool EnterQueue(Queue &queue, int value) {
        if ((queue.rear + 1) % QueueMaxSize == queue.front) {
            return false;
        }
        queue.intArray[queue.rear] = value;
        queue.rear = (queue.rear + 1) % QueueMaxSize;
        return true;
    }

    static bool OutQueue(Queue &queue, VertexNode &outElement) {
        if (queue.front == queue.rear) {
            return false;
        }
        outElement = queue.array[queue.front];
        queue.front = (queue.front + 1) % QueueMaxSize;
        return true;
    }

    static bool OutQueue(Queue &queue, int &outElement) {
        if (queue.front == queue.rear) {
            return false;
        }
        outElement = queue.intArray[queue.front];
        queue.front = (queue.front + 1) % QueueMaxSize;
        return true;
    }

    static bool getQueueRear(Queue queue, int &topElement) {
        if (queue.front == queue.rear) {
            return false;
        }
        topElement = queue.intArray[queue.rear - 1];
        return true;
    }

    static bool isEmpty(Queue queue) {
        return queue.front == queue.rear;
    }

    static void InitGraph(AdjacencyListGraph &graph) {
        graph.vertexNumber = 4;
        graph.arcNumber = 3;

        VertexNode vertexNode1;
        vertexNode1.data = 0;
        VertexNode vertexNode2;
        vertexNode2.data = 1;
        VertexNode vertexNode3;
        vertexNode3.data = 2;
        VertexNode vertexNode4;
        vertexNode4.data = 3;

        ArcNode arcNode1;
        arcNode1.adjacencyVertex = 0;
        ArcNode arcNode2;
        arcNode2.adjacencyVertex = 1;
        ArcNode arcNode3;
        arcNode3.adjacencyVertex = 2;
        ArcNode arcNode4;
        arcNode4.adjacencyVertex = 3;

        vertexNode1.firstArc = &arcNode2;
        arcNode2.nextNode = &arcNode3;
        vertexNode2.firstArc = &arcNode1;
        arcNode1.nextNode = &arcNode4;
        vertexNode3.firstArc = &arcNode1;
        vertexNode4.firstArc = &arcNode2;

        graph.adjacencyList[0] = vertexNode1;
        graph.adjacencyList[1] = vertexNode2;
        graph.adjacencyList[2] = vertexNode3;
        graph.adjacencyList[3] = vertexNode4;
    }

    static void Visit(AdjacencyListGraph graph, int index) {
        std::cout << "访问元素：" << graph.adjacencyList[index].data << std::endl;
    }

    static int FirstNeighbor(AdjacencyListGraph graph, int index) {
        if (graph.adjacencyList[index].firstArc == nullptr) {
            return -1; // 如果没有邻接顶点，返回 -1
        }
        return graph.adjacencyList[index].firstArc->adjacencyVertex;
    }

    static int NextNeighbors(AdjacencyListGraph graph, int &index, int neighborIndex) {
        if (graph.adjacencyList[index].firstArc->nextNode == nullptr) {
            return -1;
        }
        index = neighborIndex;
        return graph.adjacencyList[index].firstArc->nextNode->adjacencyVertex;
    }

    void BFS(AdjacencyListGraph graph, Queue &queue, int index) {
        Visit(graph, index);
        visited[index] = true;
        EnterQueue(queue, graph.adjacencyList[index]);
        while (!isEmpty(queue)) {
            OutQueue(queue, graph.adjacencyList[index]);
            for (int neighborValue = FirstNeighbor(graph, index);
                 neighborValue >= 0;
                 neighborValue = NextNeighbors(graph, index, neighborValue)) {
                if (visited[neighborValue]) {
                    continue;
                }
                Visit(graph, neighborValue + 1);
                visited[neighborValue] = true;
                EnterQueue(queue, graph.adjacencyList[neighborValue]);
            }
        }
    }

    void ReverseBFS(AdjacencyListGraph graph, Queue &queue, int index) {
        visited[index] = true;
        for (int neighborValue = FirstNeighbor(graph, index);
             neighborValue > 0;
             neighborValue = NextNeighbors(graph, index, neighborValue)) {
            if (visited[neighborValue]) {
                continue;
            }
            ReverseBFS(graph, queue, neighborValue);
        }
        std::cout << index << std::endl;
    }

    void BFSTraverse(AdjacencyListGraph &graph) {
        InitVisited();
        Queue queue;
        InitQueue(queue);
        InitGraph(graph);
        for (int i = 0; i < graph.vertexNumber; i++) {
            if (visited[i]) {
                continue;
            }
            //BFS(graph, queue, i);
            BFS_Min_Distance(graph, queue, i);
        }
    }

    // 6.4.2
    static void InitShortestArray(const int vertexNumber, int shortestPath[], int shortestDistancePre[]) {
        for (int i = 0; i < vertexNumber; i++) {
            shortestPath[i] = INT_MAX;
            shortestDistancePre[i] = -1;
        }
    }

    void BFS_Min_Distance(AdjacencyListGraph graph, Queue &queue, int searchElementIndex) {
        Visit(graph, searchElementIndex);

        int *shortestPath = new int[4];
        int *shortestDistancePre = new int[4];
        InitShortestArray(graph.vertexNumber, shortestPath, shortestDistancePre);
        shortestPath[searchElementIndex] = 0;

        visited[searchElementIndex] = true;
        EnterQueue(queue, graph.adjacencyList[searchElementIndex]);
        while (!isEmpty(queue)) {
            OutQueue(queue, graph.adjacencyList[searchElementIndex]);
            for (int neighborValue = FirstNeighbor(graph, searchElementIndex);
                 neighborValue >= 0;
                 neighborValue = NextNeighbors(graph, searchElementIndex, neighborValue)) {
                if (visited[neighborValue]) {
                    continue;
                }

                shortestPath[neighborValue] = shortestPath[searchElementIndex] + 1;
                shortestDistancePre[neighborValue] = searchElementIndex;

                Visit(graph, neighborValue + 1);
                visited[neighborValue] = true;
                EnterQueue(queue, graph.adjacencyList[neighborValue]);
            }
        }
    }

    static void floyd(const std::vector<std::vector<int>> &vertexArray,
                      std::vector<std::vector<int>> &distanceMatrix,
                      std::vector<std::vector<int>> &path) {
        size_t n = vertexArray.size();
        for (int vertex = 0; vertex < n; vertex++) {
            for (int row = 0; row < n; row++) {
                for (int col = 0; col < n; col++) {
                    int newPath = distanceMatrix[row][vertex] + distanceMatrix[vertex][col];
                    if (distanceMatrix[row][col] > newPath) {
                        distanceMatrix[row][col] = newPath;
                        path[row][col] = vertex;
                    }
                }
            }
        }
    }

    static void testFloyd() {
        const int n = 5;  // 假设有5个顶点
        std::vector<std::vector<int>> vertexArray(n, std::vector<int>(n, 0));  // 顶点数组，这里不使用，可以忽略
        std::vector<std::vector<int>> distanceMatrix(n, std::vector<int>(n, INT_MAX));
        std::vector<std::vector<int>> path(n, std::vector<int>(n, -1));
        // 初始化距离矩阵
        distanceMatrix[0][1] = 7;
        distanceMatrix[0][2] = 9;
        distanceMatrix[0][3] = 14;
        distanceMatrix[1][0] = 7;
        distanceMatrix[1][2] = 10;
        distanceMatrix[2][0] = 9;
        distanceMatrix[2][1] = 10;
        distanceMatrix[2][3] = 11;
        distanceMatrix[2][4] = 2;
        distanceMatrix[3][0] = 14;
        distanceMatrix[3][2] = 11;
        distanceMatrix[3][4] = 15;
        distanceMatrix[4][2] = 2;
        distanceMatrix[4][3] = 6;
        // 设置对角线上的距离为 0
        for (int i = 0; i < n; i++) {
            distanceMatrix[i][i] = 0;
        }
        // 运行 Floyd 算法
        floyd(vertexArray, distanceMatrix, path);
    }

    static bool topologicalSort(AdjacencyListGraph graph, Queue queue, int indegree[], int topologicalSequence[]) {
        InitQueue(queue);
        for (int i = 0; i < graph.vertexNumber; i++) {
            if (indegree[i] == 0) {
                EnterQueue(queue, i);
            }
        }
        int count = 0;
        while (!isEmpty(queue)) {
            int queueTopElement;
            getQueueRear(queue, queueTopElement);
            OutQueue(queue, queueTopElement);
            topologicalSequence[count++] = queueTopElement;
            for (ArcNode *p = graph.adjacencyList[queueTopElement].firstArc; p->adjacencyVertex > 0; p = p->nextNode) {
                int vertexData = p->adjacencyVertex;
                if (--indegree[vertexData] == 0) {
                    EnterQueue(queue, vertexData);
                }
            }
        }
        if (count == graph.vertexNumber) {
            return true;
        }
        return false;
    }

public:
    static void test() {
        AdjacencyListGraph graph;
        InitGraph(graph);
        Queue queue;
        int indegree[5] = {0, 1, 0, 2, 2};
        int topologicalSequence[5] = {-1, -1, -1, -1, -1,};
        topologicalSort(graph, queue, indegree, topologicalSequence);
    }

    static void floyd() {
        testFloyd();
    }

    void testBFS() {
        AdjacencyListGraph graph;
        BFSTraverse(graph);
    }

    static void printIntMax() {
        int max = INT_MAX;
        std::cout << max << std::endl;
    }
};