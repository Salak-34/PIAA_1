#include "sorting.h"
#include <algorithm>

static void siftDown(std::vector<Movie>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].rating > arr[largest].rating)
        largest = left;
    if (right < n && arr[right].rating > arr[largest].rating)
        largest = right;

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        siftDown(arr, n, largest);
    }
}

void heapSort(std::vector<Movie>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--)
        siftDown(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        siftDown(arr, i, 0);
    }
}


void mergeSort(std::vector<Movie>& arr) {
    // TODO: na potem
}

void quickSort(std::vector<Movie>& arr) {
    // TODO: do zrobienia potem
}
