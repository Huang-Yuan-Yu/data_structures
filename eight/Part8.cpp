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

public:
    void test() {
        testSort();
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
        notSentryStraightInsertionSort(notSentryArray, length9);
        BubbleSort(notSentryArray2, length9);
        QuickSort(notSentryArray3, 0, length9 - 1);

        ArrayUtils::printArray(notSentryArray3, length9);
    }
};