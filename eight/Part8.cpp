//
// Created by HYY on 2024/8/3.
//

#include <iostream>
#include "../util/ArrayUtils.h"

class Part8 {
private:
    static void notSentryStraightInsertionSort(int array[], const int length) {
        int index, j, temp;
        for (index = 1; index < length; index++) {
            if (array[index] < array[index - 1]) {
                temp = array[index];
                for (j = index - 1; j >= 0 && array[j] > temp; j--) {
                    array[j + 1] = array[j];
                }
                array[j + 1] = temp;
            }
        }
    }

    static void StraightInsertionSort(int array[], const int length) {
        int index, j;
        for (index = 2; index < length; index++) {
            if (array[index] < array[index - 1]) {
                array[0] = array[index];
                for (j = index - 1; array[0] < array[j]; j--) {
                    array[j + 1] = array[j];
                }
                array[j + 1] = array[0];
            }
        }
    }

    static void InsertionSortPro(int array[], const int length) {
        int index, j;
        for (index = 2; index < length; index++) {
            if (array[index] >= array[index - 1]) {
                continue;
            }
            array[0] = array[index];
            int low = 1, high = index - 1, middle;
            while (low <= high) {
                middle = (low + high) / 2;
                if (array[middle] > array[index]) {
                    high = middle - 1;
                } else {
                    low = middle + 1;
                }
            }
            for (j = index - 1; j >= low; j--) {
                array[j + 1] = array[j];
            }
            array[j + 1] = array[0];
        }
    }

    static void ShellSort(int array[], const int length) {
        int index, j, d;
        for (d = length / 2; d >= 1; d /= 2) {
            for (index = d + 1; index < length; index++) {
                if (array[index] >= array[index - d]) {
                    continue;
                }
                array[0] = array[index];
                for (j = index - d; j > 0 && array[0] < array[j]; j -= d) {
                    array[j + d] = array[j];
                }
                array[j + d] = array[0];
            }
        }
    }

    static void swap(int &a, int &b) {
        int aTemp = a;
        a = b;
        b = aTemp;
    }

    void BubbleSort(int array[], int length) {
        int index, j;
        for (index = 0; index < length; index++) {
            bool isSwap = false;
            for (j = length - 1; j > index; j--) {
                if (array[j - 1] <= array[j]) {
                    continue;
                }
                swap(array[j - 1], array[j]);
                isSwap = true;
            }
            if (!isSwap) {
                return;
            }
        }
    }

    void QuickSort(int array[], int low, int high) {
        if (low >= high) {
            return;
        }
        int pivotPosition = Partition(array, low, high);
        QuickSort(array, low, pivotPosition - 1);
        QuickSort(array, pivotPosition + 1, high);
    }

    int Partition(int array[], int low, int high) {
        int pivotValue = array[low];
        while (low < high) {
            while (low < high && array[high] >= pivotValue) {
                high--;
            }
            array[low] = array[high];
            while (low < high && array[low] <= pivotValue) {
                low++;
            }
            array[high] = array[low];
        }
        array[low] = pivotValue;
        return low;
    }

    void SimpleSelectSort(int array[], int length) {
        for (int index = 0; index < length; index++) {
            int minIndex = index;
            for (int j = index + 1; j < length; j++) {
                if (array[j] < array[minIndex]) {
                    minIndex = j;
                }
            }
            if (minIndex != index) {
                swap(array[index], array[minIndex]);
            }
        }
    }

    void BuildBigRootHeap(int array[], int length) {
        for (int index = length / 2; index > 0; index--) {
            HeapAdjust(array, index, length);
        }
    }

    void HeapAdjust(int array[], int root, int length) {
        array[0] = array[root];
        for (int index = 2 * root; index <= length; index *= 2) {
            if (index < length && array[index] < array[index + 1]) {
                index++;
            }
            if (array[0] >= array[index]) {
                break;
            }
            array[root] = array[index];
            root = index;
        }
        array[root] = array[0];
    }

    void HeapSort(int array[], int length) {
        int dataLength = length - 1;
        BuildBigRootHeap(array, dataLength);
        for (int index = dataLength; index > 1; index--) {
            swap(array[1], array[index]);
            HeapAdjust(array, 1, index - 1);
        }
    }

    void MergeArray(int array[], int copyArray[], int low, int middle, int high) {
        int arrayI, arrayJ, copyArrayIndex;
        for (arrayI = 0; arrayI <= high; arrayI++) {
            copyArray[arrayI] = array[arrayI];
        }
        for (arrayI = low, arrayJ = middle + 1, copyArrayIndex = arrayI;
             arrayI <= middle && arrayJ <= high;
             copyArrayIndex++) {
            if (copyArray[arrayI] <= copyArray[arrayJ]) {
                array[copyArrayIndex] = copyArray[arrayI++];
            } else {
                array[copyArrayIndex] = array[arrayJ++];
            }
        }
        while (arrayI <= middle) {
            array[copyArrayIndex++] = copyArray[arrayI++];
        }
        while (arrayJ <= high) {
            array[copyArrayIndex++] = copyArray[arrayJ++];
        }
    }

    void MergeSort(int array[], int copyArray[], int low, int high) {
        if (low >= high) {
            return;
        }
        int middle = (low + high) / 2;
        MergeSort(array, copyArray, low, middle);
        MergeSort(array, copyArray, middle + 1, high);
        MergeArray(array, copyArray, low, middle, high);
    }

    typedef struct LinkNode {
        int data;
        struct LinkNode *next;
    } LinkNode, *LinkList;

    typedef struct LinkQueue {
        LinkNode *front, *rear;
    } LinkQueue;

public:
    void test() {
        testMergeArray();
    }

    static void testLinkNode() {
        LinkQueue linkQueue[10];
    }

    void testMergeArray() {
        int array[7] = {49, 38, 65, 97, 76, 13, 27};
        int copyArray[7];
        MergeSort(array, copyArray, 0, 6);
        ArrayUtils::printArray(array, 7);
        ArrayUtils::printArray(copyArray, 7);
    }

    void testHeapSort() {
        int length9 = 9;
        int heapArray[9] = {-1, 53, 17, 78, 9, 45, 65, 87, 32};
        HeapSort(heapArray, length9);
        ArrayUtils::printArray(heapArray, length9);
    }

    void testSort() {
        const int length9 = 9;
        int array[9] = {-1, 49, 38, 65, 97, 76, 13, 27, 49};
        int array2[9];
        memcpy(array2, array, sizeof(array));
        StraightInsertionSort(array, length9);
        InsertionSortPro(array2, length9);

        int array3[20] = {-1, 49, 38, 65, 97, 76, 13, 27, 49, 26, 78, 12, 34, 89, 65, 37, 23, 18, 22, 19};
        int array3Length = 20;
        ShellSort(array3, array3Length);

        int notSentryArray[9] = {99, 49, 38, 65, 97, 76, 13, 27, 49};
        int notSentryArray2[9];
        memcpy(notSentryArray2, notSentryArray, sizeof(notSentryArray));
        int notSentryArray3[9];
        memcpy(notSentryArray3, notSentryArray, sizeof(notSentryArray));
        int notSentryArray4[9];
        memcpy(notSentryArray4, notSentryArray, sizeof(notSentryArray));
        notSentryStraightInsertionSort(notSentryArray, length9);
        BubbleSort(notSentryArray2, length9);
        QuickSort(notSentryArray3, 0, length9 - 1);
        SimpleSelectSort(notSentryArray4, length9);
    }
};