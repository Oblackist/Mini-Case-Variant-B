/*
  MINI-CASE - Variant B
  E-ticaret platformasinda mehsul axtarisi ve cesidleme muherriki
  Ulvi Aliyev | KOM25 | Verilenler strukturlari ve alqoritmler

  1. Problem ve struktur: vector<Product> indeksle O(1) muraciet verir.
     Mehsullar qiymete gore artan siraya duzulur. Beraber qiymetlerde
     ilkin reytinq sirasi saxlanmalidir. Buna gore kataloqda Merge Sort
     secilir: sabitdir, lakin O(N) elave yaddas teleb edir.

  2. Alqoritmler ozumuz terefinden funksiyalarla reallasdirilib.
     Teoriya (en yaxsi / orta / en pis; elave yaddas):
     Insertion Sort: Theta(N) / Theta(N^2) / Theta(N^2); O(1).
     Merge Sort:     Theta(N log N) her uc halda; O(N).
     Quick Sort:     Theta(N log N) / Theta(N log N) / Theta(N^2);
                     O(log N) stek (kicik hissede rekursiya).
     Qiymet araligi: iki ikili axtaris O(log N) + K netice O(K).

  3. Alti test ssenarisi main funksiyasindan avtomatik ise dusur.
  4. Empirik olcme: chrono, 3 tekrar, median, cedvel ve ASCII qrafik.
  5. Texniki refleksiya: kohne generator 10000-den sonra qiymetleri
     sifirlayirdi; artan/azalan girisler dogru deyildi. Quick Sort
     beraber qiymetlerde ilkin sirani poza bilir. N > 10^7 ucun
     diskde hisseli Merge Sort, mehdud bufer ve indekslerin cesidlenmesi
     yaddas serfini azalda biler.
     AI seffafligi: ChatGPT kodun yenilenmesine, testlerin ve hesabat
     cixisinin hazirlanmasina, kompilyasiya ve icra yoxlamasina komek edib.

  Kompilyasiya: g++ -std=c++17 -O2 main.cpp -o mini_case.exe
  Icra (PowerShell): .\mini_case.exe
*/

#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Product {
    int price;
    int rating;
    size_t uid; // Girişdəki ilkin mövqe
    string name;
};

// Insertion Sort - eyni qiymetleri yerinden oynatmir.
void insertion_sort(vector<Product>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        Product key = move(arr[i]);
        size_t j = i;
        while (j > 0 && arr[j - 1].price > key.price) {
            arr[j] = move(arr[j - 1]);
            --j;
        }
        arr[j] = move(key);
    }
}

// Merge Sort - beraber qiymetde sol hissedeki mehsul evvel secilir.
void merge_sort_rec(vector<Product>& arr, vector<Product>& buffer,
                    size_t left, size_t right) {
    if (right - left <= 1) return;
    size_t mid = left + (right - left) / 2;
    merge_sort_rec(arr, buffer, left, mid);
    merge_sort_rec(arr, buffer, mid, right);

    size_t i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (arr[i].price <= arr[j].price)
            buffer[k++] = move(arr[i++]);
        else
            buffer[k++] = move(arr[j++]);
    }
    while (i < mid) buffer[k++] = move(arr[i++]);
    while (j < right) buffer[k++] = move(arr[j++]);
    for (size_t p = left; p < right; ++p)
        arr[p] = move(buffer[p]);
}

void merge_sort(vector<Product>& arr) {
    vector<Product> buffer(arr.size());
    merge_sort_rec(arr, buffer, 0, arr.size());
}

// Quick Sort - ortadaki qiymet pivot olur; swap sabitliyi poza biler.
// Rekursiya yalniz kicik hissede aparilir, stek O(log N) qalir.
void quick_sort_rec(vector<Product>& arr, ptrdiff_t low, ptrdiff_t high) {
    while (low < high) {
        int pivot = arr[low + (high - low) / 2].price;
        ptrdiff_t i = low, j = high;

        while (i <= j) {
            while (arr[i].price < pivot) ++i;
            while (arr[j].price > pivot) --j;
            if (i <= j) {
                if (i != j) swap(arr[i], arr[j]);
                ++i;
                --j;
            }
        }

        if (j - low < high - i) {
            if (low < j) quick_sort_rec(arr, low, j);
            low = i;
        } else {
            if (i < high) quick_sort_rec(arr, i, high);
            high = j;
        }
    }
}

void quick_sort(vector<Product>& arr) {
    if (!arr.empty())
        quick_sort_rec(arr, 0, static_cast<ptrdiff_t>(arr.size()) - 1);
}

// Iki ikili axtaris: ilk qiymet >= min ve ilk qiymet > max.
size_t lower_bound_price(const vector<Product>& arr, int price) {
    size_t left = 0, right = arr.size();
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        if (arr[mid].price < price) left = mid + 1;
        else right = mid;
    }
    return left;
}

size_t upper_bound_price(const vector<Product>& arr, int price) {
    size_t left = 0, right = arr.size();
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        if (arr[mid].price <= price) left = mid + 1;
        else right = mid;
    }
    return left;
}

pair<size_t, size_t> price_range(const vector<Product>& sorted,
                                 int min_price, int max_price) {
    if (min_price > max_price) return {0, 0};
    return {lower_bound_price(sorted, min_price),
            upper_bound_price(sorted, max_price)};
}

bool is_sorted_by_price(const vector<Product>& arr) {
    for (size_t i = 1; i < arr.size(); ++i)
        if (arr[i - 1].price > arr[i].price) return false;
    return true;
}

bool is_stable_on_ties(const vector<Product>& arr) {
    for (size_t i = 1; i < arr.size(); ++i)
        if (arr[i - 1].price == arr[i].price &&
            arr[i - 1].uid > arr[i].uid) return false;
    return true;
}

// Hec bir mehsulun itmediyini ve sahələrinin deyismediyini yoxlayir.
bool same_products(const vector<Product>& original, const vector<Product>& sorted) {
    if (original.size() != sorted.size()) return false;
    vector<bool> seen(original.size(), false);
    for (const auto& p : sorted) {
        if (p.uid >= original.size() || seen[p.uid]) return false;
        const auto& old = original[p.uid];
        if (p.price != old.price || p.rating != old.rating || p.name != old.name)
            return false;
        seen[p.uid] = true;
    }
    return true;
}

struct Algorithm {
    string name;
    void (*sort)(vector<Product>&);
    bool stable;
};

const Algorithm algorithms[] = {
    {"Insertion", insertion_sort, true},
    {"Merge", merge_sort, true},
    {"Quick", quick_sort, false}
};

vector<Product> products_from_prices(const vector<int>& prices) {
    vector<Product> result;
    for (size_t i = 0; i < prices.size(); ++i)
        result.push_back({prices[i], 5 - static_cast<int>(5 * i / prices.size()),
                          i, "Mehsul_" + to_string(i + 1)});
    return result;
}

// Eyni mehsul desti: tesadufi, artan ve azalan.
vector<Product> make_dataset(size_t n, const string& mode) {
    mt19937 rng(20261220);
    uniform_int_distribution<int> price(10, 999);
    vector<int> prices(n);
    for (int& p : prices) p = price(rng);
    auto result = products_from_prices(prices);

    if (mode != "Tesadufi") {
        merge_sort(result);
        if (mode == "Azalan") {
            // Qiymet qruplarini ters cevir, eyni qiymetde rating sirasi qalsin.
            vector<Product> reversed;
            reversed.reserve(n);
            size_t end = result.size();
            while (end > 0) {
                size_t start = end - 1;
                while (start > 0 && result[start - 1].price == result[end - 1].price)
                    --start;
                for (size_t i = start; i < end; ++i)
                    reversed.push_back(result[i]);
                end = start;
            }
            result = move(reversed);
        }
    }
    for (size_t i = 0; i < result.size(); ++i) result[i].uid = i;
    return result;
}

// Unit & edge cases - her ssenaride butun 3 alqoritm yoxlanilir.
bool run_tests() {
    const vector<pair<string, vector<int>>> cases = {
        {"Bos massiv", {}},
        {"Tek element", {120}},
        {"Tekrarlanan qiymetler", {100, 100, 100, 50, 100}},
        {"Menfi ve sifir", {0, -25, -5, 0}},
        {"Artan siralanmis", {10, 20, 30, 30}},
        {"Azalan siralanmis", {90, 60, 30, 10}}
    };

    int passed = 0;
    cout << "\n=== TEST HALLARI ===\n";
    for (const auto& test : cases) {
        auto original = products_from_prices(test.second);
        bool ok = true;
        for (const auto& algo : algorithms) {
            auto sorted = original;
            algo.sort(sorted);
            bool valid = is_sorted_by_price(sorted) && same_products(original, sorted)
                         && (!algo.stable || is_stable_on_ties(sorted));
            ok = ok && valid;

            auto limits = price_range(sorted, -5, 100);
            size_t expected = 0;
            for (const auto& p : original)
                if (p.price >= -5 && p.price <= 100) ++expected;
            ok = ok && limits.second - limits.first == expected;
            for (size_t i = limits.first; i < limits.second; ++i)
                ok = ok && sorted[i].price >= -5 && sorted[i].price <= 100;
        }
        cout << left << setw(28) << test.first << (ok ? "PASS" : "FAIL") << '\n';
        if (ok) ++passed;
    }
    cout << "Netice: " << passed << "/" << cases.size() << " test kecdi.\n";
    return passed == static_cast<int>(cases.size());
}

void print_products(const vector<Product>& products, size_t first, size_t last) {
    cout << left << setw(14) << "Mehsul" << setw(10) << "Qiymet"
         << setw(10) << "Reytinq" << "Ilkin movqe\n";
    for (size_t i = first; i < last; ++i) {
        const auto& p = products[i];
        cout << setw(14) << p.name << setw(10) << p.price
             << setw(10) << p.rating << p.uid + 1 << '\n';
    }
}

void show_example() {
    auto original = products_from_prices({120, 75, 120, 40, 75, 120, 200, 90});
    cout << "\n=== NUMUNE: MAGAZA KATALOQU ===\n"
         << "\nIlkin reytinq sirasi:\n";
    print_products(original, 0, original.size());

    for (const auto& algo : algorithms) {
        auto sorted = original;
        algo.sort(sorted);
        cout << "\n" << algo.name << " Sort - sabitlik: "
             << (is_stable_on_ties(sorted) ? "Beli" : "Xeyr") << '\n';
        print_products(sorted, 0, sorted.size());
    }

    merge_sort(original);
    auto limits = price_range(original, 75, 120);
    cout << "\nQiymeti 75-120 AZN olan mehsullar (" << limits.second - limits.first
         << " eded):\n";
    print_products(original, limits.first, limits.second);
}

struct Result {
    double ms;
    bool stable;
};

Result benchmark(const Algorithm& algo, const vector<Product>& base) {
    double times[3];
    bool stable = true;
    for (double& ms : times) {
        auto copy = base;
        auto start = chrono::steady_clock::now();
        algo.sort(copy);
        auto finish = chrono::steady_clock::now();
        ms = chrono::duration<double, milli>(finish - start).count();

        if (!is_sorted_by_price(copy) || !same_products(base, copy))
            throw runtime_error(algo.name + ": sehv cesidleme");
        stable = stable && is_stable_on_ties(copy);
    }
    // Uc olcmenin mediani, hazir cesidleme funksiyasi olmadan.
    if (times[0] > times[1]) swap(times[0], times[1]);
    if (times[1] > times[2]) swap(times[1], times[2]);
    if (times[0] > times[1]) swap(times[0], times[1]);
    return {times[1], stable};
}

void run_benchmarks() {
    const string modes[] = {"Tesadufi", "Artan", "Azalan"};
    const size_t sizes[] = {1000, 5000, 20000};
    cout << "\n=== PERFORMANS: 3 TEKRARIN MEDIANI (ms) ===\n"
         << "Baza her alqoritm ucun eynidir. # = nisbi vaxt (sutun 30-a qeder).\n"
         << left << setw(11) << "Giris" << setw(8) << "N"
         << setw(14) << "Alqoritm" << setw(15) << "Vaxt (ms)"
         << setw(12) << "Sabitlik" << "Qrafik\n";
    cout << string(90, '-') << '\n' << fixed << setprecision(4);

    for (const auto& mode : modes) {
        for (size_t n : sizes) {
            const auto base = make_dataset(n, mode);
            Result results[3];
            double max_ms = 0;
            for (size_t i = 0; i < 3; ++i) {
                results[i] = benchmark(algorithms[i], base);
                if (results[i].ms > max_ms) max_ms = results[i].ms;
            }
            for (size_t i = 0; i < 3; ++i) {
                const auto& r = results[i];
                int bars = max_ms > 0 ? static_cast<int>(30 * r.ms / max_ms + 0.5) : 0;
                if (bars == 0 && r.ms > 0) bars = 1;
                cout << setw(11) << mode << setw(8) << n
                     << setw(14) << algorithms[i].name << setw(15) << r.ms
                     << setw(12) << (r.stable ? "Beli" : "Xeyr")
                     << string(bars, '#') << '\n';
            }
        }
        cout << string(90, '-') << '\n';
    }
    cout << "Qrafikin miqyasi her Giris/N qrupu ucun ayricadir.\n";
}

int main() {
    cout << "======================================================\n"
         << " MINI-CASE B | E-TICARET CESIDLEME VE AXTARIS\n"
         << "======================================================\n";

    if (!run_tests()) return 1;
    show_example();
    try {
        run_benchmarks();
    } catch (const exception& error) {
        cerr << "Xeta: " << error.what() << '\n';
        return 1;
    }

    cout << "\nYekun: kataloq ucun sabit Merge Sort secilir.\n"
         << "Insertion Sort kicik/artan girislerde suretlidir.\n"
         << "Quick Sort sabitlik telebini her zaman odemir.\n"
         << "Qiymet araligi: O(log N + K), K tapilan mehsul sayidir.\n";
    return 0;
}
