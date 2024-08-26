#include "ArrayUtils.h"

void ArrayUtils::printArray(const int* array, int length) {
    for (int i = 0; i < length; i++) {
        std::cout << array[i] << " ";
    }
}
