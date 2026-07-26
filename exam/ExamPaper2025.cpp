//
// Created by HYY on 2026/5/16.
//

#include "ExamPaper2025.h"
#include "../util/ArrayUtils.h"

void CalMultMax(int A[], int res[], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        int max = 0;
        for (j = i; j < n; j++) {
            int mult_res = A[i] * A[j];
            if (mult_res > max) {
                max = mult_res;
            }
        }
        res[i] = max;
    }
    ArrayUtils::printArray(res, n);
}

void ExamPaper2025::test() {
    int A[] = {1, 4, -9, 6};
    int res[4];
    // 2个数组长度（题目规定变量名为n）
    int n = 4;
    CalMultMax(A, res, n);
}
