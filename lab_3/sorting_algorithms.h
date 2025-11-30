#pragma once
#include <vector>
#include <iostream>
#include "LinkedList.h"

struct stats {
    size_t comparison_count = 0;
    size_t copy_count = 0;

    stats& operator+=(const stats& other) {
        comparison_count += other.comparison_count;
        copy_count += other.copy_count;
        return *this;
    }
};

template <typename T>
stats insertion_sort(LinkedList<T>& list) {
    stats s;

    for (size_t i = 1; i < list.size(); ++i) {
        T key = list[i];
        s.copy_count++;

        size_t j = i;

        while (j > 0) {
            s.comparison_count++;
            if (list[j - 1] <= key) {
                break;
            }

            list[j] = list[j - 1];
            s.copy_count++;
           -- j;
        }

        list[j] = key;
        s.copy_count++;
    }

    return s;
}

template <typename T>
stats comb_sort(std::vector<T>& vec) {
    stats result;
    size_t n = vec.size();
    if (n < 2) return result;

    size_t gap = n;
    bool swapped = true;

    while (gap > 1 || swapped) {
        gap = (gap * 10) / 13;
        if (gap < 1) gap = 1;

        swapped = false;

        for (size_t i = 0; i + gap < n; i++) {
            result.comparison_count++;
            if (vec[i] > vec[i + gap]) {
                std::swap(vec[i], vec[i + gap]);
                result.copy_count += 3;
                swapped = true;
            }
        }
    }
    return result;
}

template <typename T>
void heapify(std::vector<T>& vec, size_t n, size_t i, stats& result) {
    size_t largest = i;
    size_t left = 2 * i + 1;
    size_t right = 2 * i + 2;

    if (left < n) {
        result.comparison_count++;
        if (vec[left] > vec[largest]) {
            largest = left;
        }
    }

    if (right < n) {
        result.comparison_count++;
        if (vec[right] > vec[largest]) {
            largest = right;
        }
    }

    if (largest != i) {
        std::swap(vec[i], vec[largest]);
        result.copy_count += 3;
        heapify(vec, n, largest, result);
    }
}

template <typename T>
stats heap_sort(std::vector<T>& vec) {
    stats result;
    size_t n = vec.size();
    if (n < 2) return result;

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(vec, n, i, result);
    }

    for (int i = n - 1; i > 0; i--) {
        std::swap(vec[0], vec[i]);
        result.copy_count += 3;
        heapify(vec, i, 0, result);
    }

    return result;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec) {
    os << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        os << vec[i];
        if (i < vec.size() - 1) os << ", ";
    }
    os << "]";
    return os;
}