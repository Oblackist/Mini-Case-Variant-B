#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Product {
    int price;
    int rating;
    size_t uid;
    string name;
};

// 1. Insertion Sort: sabitdir, O(N^2) orta/en pis, O(1) elave yaddas
void insertion_sort(vector<Product>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        Product key = arr[i];
        size_t j = i;
        while (j > 0 && arr[j - 1].price > key.price) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}

namespace {

void merge_ranges(vector<Product>& arr, vector<Product>& buf,
                  size_t left, size_t mid, size_t right) {
    size_t i = left;
    size_t j = mid;
    size_t k = left;

    while (i < mid && j < right) {
        if (arr[i].price <= arr[j].price) {
            buf[k++] = arr[i++];
        } else {
            buf[k++] = arr[j++];
        }
    }
    while (i < mid) buf[k++] = arr[i++];
    while (j < right) buf[k++] = arr[j++];

    for (size_t p = left; p < right; ++p) {
        arr[p] = buf[p];
    }
}

void merge_sort_rec(vector<Product>& arr, vector<Product>& buf,
                    size_t left, size_t right) {
    if (right - left <= 1) return;
    size_t mid = left + (right - left) / 2;
    merge_sort_rec(arr, buf, left, mid);
    merge_sort_rec(arr, buf, mid, right);
    merge_ranges(arr, buf, left, mid, right);
}

void quick_sort_rec(vector<Product>& arr, size_t low, size_t high) {
    if (low >= high) return;
    int pivot = arr[low + (high - low) / 2].price;
    size_t i = low;
    size_t j = high;

    while (i <= j) {
        while (arr[i].price < pivot) ++i;
        while (arr[j].price > pivot) --j;
        if (i <= j) {
            Product tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            if (i == high) break;
            ++i;
            if (j == 0) break;
            --j;
        }
    }
    if (low < j && j < arr.size()) quick_sort_rec(arr, low, j);
    if (i < high) quick_sort_rec(arr, i, high);
}

uint64_t next_rng(uint64_t& state) {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return state;
}

vector<Product> make_dataset(size_t n, const string& mode) {
    vector<Product> v(n);
    uint64_t seed = 20261220ULL;
    for (size_t i = 0; i < n; ++i) {
        int price = 0;
        if (mode == "random") {
            price = static_cast<int>(next_rng(seed) % 10000);
        } else if (mode == "sorted") {
            price = static_cast<int>(i % 10000);
        } else {
            price = static_cast<int>((n - i) % 10000);
        }
        int rating = static_cast<int>(next_rng(seed) % 50) + 1;
        v[i] = {price, rating, i, "Item_" + to_string(i)};
    }
    return v;
}

template <typename Fn>
double run_median_ms(Fn fn, const vector<Product>& base, int repeats = 3) {
    vector<double> times;
    times.reserve(static_cast<size_t>(repeats));

    for (int r = 0; r < repeats; ++r) {
        vector<Product> copy = base;
        auto t0 = chrono::steady_clock::now();
        fn(copy);
        auto t1 = chrono::steady_clock::now();
        times.push_back(chrono::duration<double, milli>(t1 - t0).count());
    }

    for (size_t i = 1; i < times.size(); ++i) {
        double key = times[i];
        size_t j = i;
        while (j > 0 && times[j - 1] > key) {
            times[j] = times[j - 1];
            --j;
        }
        times[j] = key;
    }
    return times[times.size() / 2];
}

} // namespace

// 2. Merge Sort: sabitdir, O(N log N)
void merge_sort(vector<Product>& arr) {
    if (arr.size() <= 1) return;
    vector<Product> buf(arr.size());
    merge_sort_rec(arr, buf, 0, arr.size());
}

// 3. Quick Sort: qeyri-sabitdir, orta O(N log N)
void quick_sort(vector<Product>& arr) {
    if (arr.size() <= 1) return;
    quick_sort_rec(arr, 0, arr.size() - 1);
}

// Qiymet araligi axtarisi ucun ilk indeks
size_t lower_bound_price(const vector<Product>& sorted, int min_price) {
    size_t left = 0;
    size_t right = sorted.size();
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        if (sorted[mid].price < min_price) left = mid + 1;
        else right = mid;
    }
    return left;
}

bool is_stable_on_ties(const vector<Product>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i - 1].price == arr[i].price && arr[i - 1].uid > arr[i].uid) {
            return false;
        }
    }
    return true;
}

int main() {
    const vector<size_t> sizes = {1000, 5000, 20000};
    const vector<string> modes = {"random", "sorted", "reversed"};

    cout << "algo,mode,N,median_ms,stable_on_ties\n";
    for (const auto& mode : modes) {
        for (size_t n : sizes) {
            const auto base = make_dataset(n, mode);

            if (n <= 5000) {
                auto ins_sample = base;
                insertion_sort(ins_sample);
                double t_ins = run_median_ms(insertion_sort, base);
                cout << "insertion," << mode << "," << n << "," << t_ins << ","
                     << (is_stable_on_ties(ins_sample) ? "true" : "false") << "\n";
            }

            auto mrg_sample = base;
            merge_sort(mrg_sample);
            double t_mrg = run_median_ms(merge_sort, base);
            cout << "merge," << mode << "," << n << "," << t_mrg << ","
                 << (is_stable_on_ties(mrg_sample) ? "true" : "false") << "\n";

            auto qk_sample = base;
            quick_sort(qk_sample);
            double t_qk = run_median_ms(quick_sort, base);
            cout << "quick," << mode << "," << n << "," << t_qk << ","
                 << (is_stable_on_ties(qk_sample) ? "true" : "false") << "\n";
        }
    }

    auto catalog = make_dataset(1000, "random");
    merge_sort(catalog);
    size_t idx_min = lower_bound_price(catalog, 2000);
    size_t idx_max = lower_bound_price(catalog, 3001);
    cerr << "Range [2000, 3000] count in N=1000: "
         << (idx_max > idx_min ? idx_max - idx_min : 0) << "\n";

    return 0;
}
