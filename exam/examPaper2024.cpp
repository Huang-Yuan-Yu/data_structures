//
// Created by HYY on 2026/7/25.
//

#include "examPaper2024.h"
#include <iostream>
#include <cstdlib>   // malloc, free
#include <cstring>   // memset

using namespace std;

const int MAXV = 20;      // 顶点数上限（已定义常量）
const int UNDEFINED = -1;
const int MULTIPLE_IN_DEGREE0_VERTEX = -2;

// ============ 图的类型定义（与题干一致） ============
typedef struct {
    int numVertices, numEdges;     // 顶点数和有向边数
    char VerticesList[MAXV];        // 顶点表
    int Edge[MAXV][MAXV];          // 邻接矩阵，Edge[i][j]>0 表示有边 i->j
} MGraph;

// 辅助：初始化 n 个顶点的空图
void initGraph(MGraph &g, int n) {
    memset(&g, 0, sizeof(g));       // 邻接矩阵全部置 0，避免未初始化
    g.numVertices = n;
    g.numEdges = 0;
    for (int i = 0; i < n; i++) g.VerticesList[i] = 'A' + i;
}

// 辅助：加一条有向边 u -> v
void addEdge(MGraph &g, int u, int v) {
    if (g.Edge[u][v] == 0) {
        g.Edge[u][v] = 1;
        g.numEdges++;
    }
}

// ============ 题目算法（原样，仅纠正形参拼写） ============
int uniquely(MGraph G) {
    //判定有向图是否存在唯一的拓扑序列
    int *degree,
            row,
            column,
            count = 0,
            in_degree_0_vertex = UNDEFINED,
            copy_in_degree_0_vertex;
    degree = (int *) malloc(G.numVertices * sizeof(int));
    for (column = 0; column < G.numVertices; column++) {        // 计算各顶点的入度
        degree[column] = 0;
        for (row = 0; row < G.numVertices; row++) {
            degree[column] += G.Edge[row][column];           // 第 column 列求和 = 顶点 column 的入度
        }
        if (degree[column] == 0) {
            if (in_degree_0_vertex == UNDEFINED) {  // 如果还未赋值
                in_degree_0_vertex = column;                         // 入度为0的顶点j
            } else {
                in_degree_0_vertex = MULTIPLE_IN_DEGREE0_VERTEX;                         // 有多个入度为0的顶点
            }
        }
    }
    while (in_degree_0_vertex >= 0) {                            // 仅当“恰好1个”源点才继续
        count++;
        copy_in_degree_0_vertex = in_degree_0_vertex;
        in_degree_0_vertex = UNDEFINED;                                 // 重置，看删边后是否又恰产生1个新源点
        for (column = 0; column < G.numVertices; column++) {
            if (G.Edge[copy_in_degree_0_vertex][column] > 0) {
                degree[column]--;// 被当前顶点指向的点的入度值减1
                if (degree[column] == 0) {
                    if (in_degree_0_vertex == UNDEFINED) {
                        in_degree_0_vertex = column;
                    }       // 入度为0的顶点
                    else {
                        in_degree_0_vertex = MULTIPLE_IN_DEGREE0_VERTEX;
                    }              // 有多个入度为0的顶点
                }
            }
        }
    }
    free(degree);
    if (count == G.numVertices) return 1;         // 每步都唯一且排完 → 唯一
    else return 0;                                // 否则（多源点/有环）→ 不唯一
}

// ============ 测试 ============
static void run(const char *tag, MGraph &g, int expect, const char *why) {
    int r = uniquely(g);
    cout << "[" << tag << "] uniquely = " << r
         << "  (期望 " << expect << ", " << why << ")"
         << (r == expect ? "  OK" : "  <<-- 不符") << endl;
}

void ExamPaper2024::test() {
    MGraph g;

    // 例A：链式约束 0->{1,2}, 1->2, 2->3  → 唯一
    initGraph(g, 4);
    addEdge(g, 0, 1);
    addEdge(g, 0, 2);
    addEdge(g, 1, 2);
    addEdge(g, 2, 3);
    run("A 唯一", g, 1, "每步恰1个源点");

    // 例B：0->{1,2}, 1->3, 2->3  → 输出0后 1、2 同时成源点，不唯一
    initGraph(g, 4);
    addEdge(g, 0, 1);
    addEdge(g, 0, 2);
    addEdge(g, 1, 3);
    addEdge(g, 2, 3);
    run("B 中途多源点", g, 0, "删0后1,2同为源点 in0=-2");

    // 例C：环 0->1->2->0  → 无源点，排不完
    initGraph(g, 3);
    addEdge(g, 0, 1);
    addEdge(g, 1, 2);
    addEdge(g, 2, 0);
    run("C 有环", g, 0, "初始无源点 while不进入");

    // 例D：0->2, 1->2  → 初始就有 0、1 两个源点，不唯一
    initGraph(g, 3);
    addEdge(g, 0, 2);
    addEdge(g, 1, 2);
    run("D 初始多源点", g, 0, "初始 in0=-2 while不进入");
}