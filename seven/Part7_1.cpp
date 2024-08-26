//
// Created by HYY on 2024/8/12.
//
#include <iostream>
#include <array>

#define MaxSize 12

class Part7_1 {
private:
    typedef struct SearchTable {
        //int array[MaxSize];
        //int *array;
        std::array<int, MaxSize> array;
        int length;
    } Table;

    static int GetSearchValueIndex(Table table, int searchValue) {
        for (int index = 0; index < table.length; index++) {
            if (searchValue == table.array[index]) {
                return index;
            }
        }
        return -1;
    }

    static int SentrySearchGetIndex(Table table, int searchValue) {
        table.array[0] = searchValue;
        int index;
        for (index = table.length - 1; searchValue != table.array[index]; index--);
        return index;
    }

    static int HalfIntervalSearchGetIndex(Table table, int searchValue) {
        int low = 0, high = table.length - 1, middle;
        while (low <= high) {
            middle = (low + high) / 2;
            if (table.array[middle] == searchValue) {
                return middle;
            } else if (table.array[middle] > searchValue) {
                high = middle - 1;
            } else {
                low = middle + 1;
            }
        }
        return -1;
    }

    typedef struct {
        int maxValue;
        int low, high;
    } IndexTable;

public:
    void test() {
        Table outOfOrderTable;
        outOfOrderTable.array = {0, 27, 35, 42, 44, 49, 53, 55, 56, 57, 58, 60};
        outOfOrderTable.length = MaxSize;
        int searchValue = 58;
        int index = GetSearchValueIndex(outOfOrderTable, searchValue);
        std::cout << "顺序查找：" << index << std::endl;
        int index2 = SentrySearchGetIndex(outOfOrderTable, searchValue);
        std::cout << "顺序查找：" << index2 << std::endl;

        Table orderedTable;
        orderedTable.array = {0, 27, 35, 42, 44, 49, 53, 55, 56, 57, 58, 60};
        orderedTable.length = MaxSize;
        int halfIntervalSearchValue = 42;
        int searchIndex = HalfIntervalSearchGetIndex(orderedTable, halfIntervalSearchValue);
        std::cout << "折半查找：" << searchIndex << std::endl;

        int half = (9 + 16) / 2;
        std::cout << "half：" << half << std::endl;
    }

    static void autoTable() {
        auto *table = new Table; // 分配 Table 的内存
        table->length = 0;
        table->array[0] = 42;
        delete table; // 释放 Table 的内存
    }
};