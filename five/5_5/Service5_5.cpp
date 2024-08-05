#include <iostream>

#define Size 20

class Service5_5 {
private:
    int UFSets[Size] = {-6, 0, -2, -5, 1, 1, 2, 3, 3, 3, 4, 4, 7, 12, 13};

    static void initUFSets(int sets[]) {
        for (int i = 0; i < Size; i++) {
            sets[i] = -1;
        }
    }

    static int findRoot(int sets[], int childIndex) {
        int root = childIndex;
        while (sets[root] >= 0) {
            root = sets[root];
        }
        while (childIndex != root) {
            int parentIndexTemp = sets[childIndex];
            sets[childIndex] = root;
            childIndex = parentIndexTemp;
        }
        return root;
    }

    static void unionSet(int sets[], int arrayIndex1, int arrayIndex2) {
        if (arrayIndex1 == arrayIndex2) {
            return;
        }
        if (sets[arrayIndex1] > sets[arrayIndex2]) {
            sets[arrayIndex2] += sets[arrayIndex1];
            sets[arrayIndex1] = arrayIndex2;
        } else {
            sets[arrayIndex1] += sets[arrayIndex2];
            sets[arrayIndex2] = arrayIndex1;
        }
    }

public:
    void test() {
        int aIndex = 0;
        int cIndex = 2;
        int dIndex = 3;
        unionSet(UFSets, aIndex, cIndex);
        int findTestValue = 14;
        int findValue = findRoot(UFSets, findTestValue);
        std::cout << "findValue = " << findValue << std::endl;
        unionSet(UFSets, aIndex, dIndex);
    }
};