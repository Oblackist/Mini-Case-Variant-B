#include <cassert>
#include <cstddef>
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

void insertion_sort(vector<Product>& arr);
void merge_sort(vector<Product>& arr);
void quick_sort(vector<Product>& arr);
size_t lower_bound_price(const vector<Product>& sorted, int min_price);

namespace {

bool is_sorted_by_price(const vector<Product>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i - 1].price > arr[i].price) return false;
    }
    return true;
}

bool is_stable_on_ties(const vector<Product>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i - 1].price == arr[i].price && arr[i - 1].uid > arr[i].uid) {
            return false;
        }
    }
    return true;
}

} // namespace

int main() {
    // 1. Bos massiv
    {
        vector<Product> v;
        merge_sort(v);
        quick_sort(v);
        insertion_sort(v);
        assert(v.empty());
        assert(lower_bound_price(v, 50) == 0);
    }

    // 2. Tek element
    {
        vector<Product> v = {{120, 5, 0, "Single"}};
        auto m = v;
        merge_sort(m);
        assert(m.size() == 1 && m[0].price == 120);
    }

    // 3. Tekrarlanan qiymetler (stability)
    {
        vector<Product> ties = {
            {100, 3, 0, "A"},
            {100, 5, 1, "B"},
            {100, 1, 2, "C"},
            {50,  4, 3, "D"}
        };
        auto ins = ties;
        auto mrg = ties;
        insertion_sort(ins);
        merge_sort(mrg);
        assert(is_sorted_by_price(ins) && is_stable_on_ties(ins));
        assert(is_sorted_by_price(mrg) && is_stable_on_ties(mrg));
        assert(mrg[1].name == "A" && mrg[2].name == "B" && mrg[3].name == "C");
    }

    // 4. Menfi ve sifir qiymetler
    {
        vector<Product> v = {{0, 2, 0, "Z"}, {-25, 5, 1, "Neg"}, {-5, 4, 2, "Mid"}};
        merge_sort(v);
        assert(v[0].price == -25 && v[1].price == -5 && v[2].price == 0);
        assert(lower_bound_price(v, -5) == 1);
    }

    // 5. Artiq siralanmis giris
    {
        vector<Product> v = {{10, 1, 0, "1"}, {20, 2, 1, "2"}, {30, 3, 2, "3"}};
        quick_sort(v);
        assert(is_sorted_by_price(v));
    }

    // 6. Ters siralanmis giris
    {
        vector<Product> v = {{90, 1, 0, "9"}, {60, 2, 1, "6"}, {30, 3, 2, "3"}, {10, 4, 3, "1"}};
        merge_sort(v);
        assert(v[0].price == 10 && v[3].price == 90);
    }

    cout << "Part 2 tests OK (6/6 edge cases)\n";
    return 0;
}
