#include "ArrayUtils.h"

void ArrayUtils::printArray(const int* array, int length) {
    for (int i = 0; i < length; i++) {
        if (i == length - 1) {
            std::cout << array[i] << std::endl;
        } else {
            std::cout << array[i] << " ";
        }
    }
}
