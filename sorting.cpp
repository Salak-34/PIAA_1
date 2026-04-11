#include "sorting.h"
#include <algorithm>
#include <cmath>


static void merge(std::vector<Movie>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<Movie> L(arr.begin() + left, arr.begin() + left + n1);
    std::vector<Movie> R(arr.begin() + mid + 1, arr.begin() + mid + 1 + n2);

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].rating <= R[j].rating)
            arr[k++] = std::move(L[i++]);
        else
            arr[k++] = std::move(R[j++]);
    }
    while (i < n1) arr[k++] = std::move(L[i++]);
    while (j < n2) arr[k++] = std::move(R[j++]);
}

static void mergeSortImpl(std::vector<Movie>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortImpl(arr, left, mid);
    mergeSortImpl(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void mergeSort(std::vector<Movie>& arr) {
    if (arr.size() <= 1) return;
    mergeSortImpl(arr, 0, (int)arr.size() - 1);
}


static int medianOfThree(std::vector<Movie>& arr, int left, int right) {
    int mid = left + (right - left) / 2;
    if (arr[left].rating > arr[mid].rating)
        std::swap(arr[left], arr[mid]);
    if (arr[left].rating > arr[right].rating)
        std::swap(arr[left], arr[right]);
    if (arr[mid].rating > arr[right].rating)
        std::swap(arr[mid], arr[right]);
    return mid;
}

static void quickSortImpl(std::vector<Movie>& arr, int left, int right) {
    if (left >= right) return;

    int pivotIdx = medianOfThree(arr, left, right);
    std::swap(arr[pivotIdx], arr[right]);
    double pivot = arr[right].rating;

    int lt = left;
    int gt = right;
    int i = left;

    while (i <= gt) {
        if (arr[i].rating < pivot) {
            std::swap(arr[lt], arr[i]);
            lt++;
            i++;
        } else if (arr[i].rating > pivot) {
            std::swap(arr[i], arr[gt]);
            gt--;
        } else {
            i++;
        }
    }
    quickSortImpl(arr, left, lt - 1);
    quickSortImpl(arr, gt + 1, right);
}

void quickSort(std::vector<Movie>& arr) {
    if (arr.size() <= 1) return;
    quickSortImpl(arr, 0, (int)arr.size() - 1);
}


static void insertionSort(std::vector<Movie>& arr, int left, int right) {
    for (int i = left + 1; i <= right; i++) {
        Movie key = std::move(arr[i]);
        int j = i - 1;
        while (j >= left && arr[j].rating > key.rating) {
            arr[j + 1] = std::move(arr[j]);
            j--;
        }
        arr[j + 1] = std::move(key);
    }
}

static void siftDown(std::vector<Movie>& arr, int start, int end, int offset) {
    int root = start;
    while (true) {
        int child = 2 * (root - offset) + 1 + offset;
        if (child > end) break;
        if (child + 1 <= end && arr[child].rating < arr[child + 1].rating)
            child++;
        if (arr[root].rating < arr[child].rating) {
            std::swap(arr[root], arr[child]);
            root = child;
        } else {
            break;
        }
    }
}

static void heapSortRange(std::vector<Movie>& arr, int left, int right) {
    int n = right - left + 1;
    for (int i = left + n / 2 - 1; i >= left; i--)
        siftDown(arr, i, right, left);
    for (int i = right; i > left; i--) {
        std::swap(arr[left], arr[i]);
        siftDown(arr, left, i - 1, left);
    }
}

static void introSortImpl(std::vector<Movie>& arr, int left, int right, int depthLimit) {
    while (right - left > 16) {
        if (depthLimit == 0) {
            heapSortRange(arr, left, right);
            return;
        }
        depthLimit--;

        int pivotIdx = medianOfThree(arr, left, right);
        std::swap(arr[pivotIdx], arr[right]);
        double pivot = arr[right].rating;

        int lt = left, gt = right, i = left;
        while (i <= gt) {
            if (arr[i].rating < pivot) {
                std::swap(arr[lt], arr[i]);
                lt++; i++;
            } else if (arr[i].rating > pivot) {
                std::swap(arr[i], arr[gt]);
                gt--;
            } else {
                i++;
            }
        }

        if (lt - left < right - gt) {
            introSortImpl(arr, left, lt - 1, depthLimit);
            left = gt + 1;
        } else {
            introSortImpl(arr, gt + 1, right, depthLimit);
            right = lt - 1;
        }
    }
    insertionSort(arr, left, right);
}

void introSort(std::vector<Movie>& arr) {
    if (arr.size() <= 1) return;
    int n = (int)arr.size();
    int depthLimit = 2 * (int)std::log2(n);
    introSortImpl(arr, 0, n - 1, depthLimit);
}
