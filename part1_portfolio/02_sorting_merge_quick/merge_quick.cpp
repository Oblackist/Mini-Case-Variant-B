#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

using namespace std;

namespace {

void merge_ranges(vector<int>& arr, vector<int>& buf,
                  size_t left, std::size_t mid, size_t right) {
    size_t i = left;
    size_t j = mid;
    size_t k = left;

    while (i < mid && j < right) {
        if (arr[i] <= arr[j]) {
            buf[k++] = arr[i++];
        } else {
            buf[k++] = arr[j++];
        }
    }
    while (i < mid) buf[k++] = arr[i++];
    while (j < right) buf[k++] = arr[j++];

    for (std::size_t p = left; p < right; ++p) {
        arr[p] = buf[p];
    }
}

void merge_sort_rec(vector<int>& arr, vector<int>& buf,
                    size_t left, size_t right) {
    if (right - left <= 1) return;
    size_t mid = left + (right - left) / 2;
    merge_sort_rec(arr, buf, left, mid);
    merge_sort_rec(arr, buf, mid, right);
    merge_ranges(arr, buf, left, mid, right);
}

void quick_sort_rec(vector<int>& arr, size_t low, size_t high) {
    if (low >= high) return;
    int pivot = arr[low + (high - low) / 2];
    size_t i = low;
    size_t j = high;

    while (i <= j) {
        while (arr[i] < pivot) ++i;
        while (arr[j] > pivot) --j;
        if (i <= j) {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            if (i == high) break; // size_t underflow qorumasi
            ++i;
            if (j == 0) break;
            --j;
        }
    }
    if (low < j && j < arr.size()) quick_sort_rec(arr, low, j);
    if (i < high) quick_sort_rec(arr, i, high);
}

bool is_sorted_asc(const std::vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

} // namespace

void merge_sort(vector<int>& arr) {
    if (arr.size() <= 1) return;
    vector<int> buf(arr.size());
    merge_sort_rec(arr, buf, 0, arr.size());
}

void quick_sort(vector<int>& arr) {
    if (arr.size() <= 1) return;
    quick_sort_rec(arr, 0, arr.size() - 1);
}

int main() {
    vector<vector<int>> cases = {
        {},
        {5},
        {3, 3, 3, 3},
        {-10, 0, 25, -3, 12},
        {1, 2, 3, 4, 5},
        {9, 7, 5, 3, 1}
    };

    for (const auto& base : cases) {
        auto m = base;
        auto q = base;
        merge_sort(m);
        quick_sort(q);
        assert(is_sorted_asc(m));
        assert(is_sorted_asc(q));
    }

    cout << "02_sorting_merge_quick OK\n";
    return 0;
}
