#include "Sort.h"
#include <algorithm>
#include <vector>

// ========== 快速排序（按总库容降序） ==========
static void quickSortByCapacityImpl(std::vector<Reservoir>& data, int left, int right) {
    if (left >= right) return;

    // 取中间元素作为基准值
    double pivot = data[(left + right) / 2].totalCapacity;
    int i = left;
    int j = right;

    while (i <= j) {
        // 降序：左边保留比基准大的，右边保留比基准小的，不符合则交换
        while (data[i].totalCapacity > pivot) ++i;
        while (data[j].totalCapacity < pivot) --j;
        if (i <= j) {
            std::swap(data[i], data[j]);
            ++i;
            --j;
        }
    }

    quickSortByCapacityImpl(data, left, j);
    quickSortByCapacityImpl(data, i, right);
}

void quickSortByCapacity(std::vector<Reservoir>& data) {
    if (data.size() <= 1) return;
    quickSortByCapacityImpl(data, 0, static_cast<int>(data.size()) - 1);
}

// ========== 归并排序（按建成年份升序） ==========
static void mergeByYear(std::vector<Reservoir>& data, int left, int mid, int right) {
    std::vector<Reservoir> tmp(right - left + 1);
    int i = left;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= right) {
        if (data[i].buildYear <= data[j].buildYear) {
            tmp[k++] = data[i++];
        } else {
            tmp[k++] = data[j++];
        }
    }
    while (i <= mid) tmp[k++] = data[i++];
    while (j <= right) tmp[k++] = data[j++];

    for (int p = 0; p < k; ++p) {
        data[left + p] = tmp[p];
    }
}

static void mergeSortByYearImpl(std::vector<Reservoir>& data, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortByYearImpl(data, left, mid);
    mergeSortByYearImpl(data, mid + 1, right);
    mergeByYear(data, left, mid, right);
}

void mergeSortByYear(std::vector<Reservoir>& data) {
    if (data.size() <= 1) return;
    mergeSortByYearImpl(data, 0, static_cast<int>(data.size()) - 1);
}
