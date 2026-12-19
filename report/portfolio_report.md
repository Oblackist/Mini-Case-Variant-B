# Portfolyo Hesabatı — Fərdi Tətbiqi Portfolio və Mini-Case Tapşırığı

* **Universitet:** Qarabağ Universiteti
* **Fakültə:** Mühəndislik
* **Müəllim:** Şamil Hümbətov
* **Tələbə:** Ülvi Əliyev
* **Qrup nömrəsi:** KOM25
* **Fənn:** Verilənlər Strukturları və Alqoritmlər
* **Seçilmiş Mini-Case:** Variant B — E-Ticarət Platformasında Məhsul Axtarışı və Çeşidləmə Mühərriki
* **Tarix:**17 Dekabr 2026

---

## 1. Problem Analizi və Struktur Seçimi (2.0 bal)

E-ticarət kataloqunda məhsullar `price`, `rating`, `uid` (ilkin daxilolma/reytinq sırası) və `name` sahələri ilə saxlanılır. İstifadəçi qiymətə görə çeşidləmə tələb etdikdə **sabitlik (stability)** kritikdir: eyni qiymətə malik iki məhsulun əvvəlki sırası pozulmamalıdır. Bundan əlavə, müəyyən `[min_price, max_price]` aralığındakı məhsulları tapmaq üçün çeşidlənmiş massiv üzərində ikili sərhəd axtarışı (`lower_bound_price`) tətbiq olunur.

### Zaman–Yaddaş Kompromisi (Time-Space Trade-off)

| Alqoritm / Struktur | Əlavə Yaddaş | Sabitlik | Nə vaxt üstündür |
| :--- | :--- | :--- | :--- |
| **Insertion Sort** | `O(1)` | Bəli | Kiçik `N` və ya demək olar ki, sıralanmış girişlər |
| **Merge Sort** | `O(N)` | Bəli | Sabitlik və zəmanətli `O(N log N)` tələb olunduqda |
| **Quick Sort** | `O(log N)` (stek) | Xeyr (standart swap-da) | Böyük `N`-də az əlavə yaddaşla yüksək sürət lazım olduqda |

**Mühəndislik qərarı:** Əsas çeşidləmə mühərriki kimi **Merge Sort** seçilib, çünki həm sabitlik tələbini ödəyir, həm də tərs sıralanmış girişlərdə `O(N^2)`-ə degradasiya etmir. **Quick Sort** və **Insertion Sort** isə müqayisə və davranış analizi üçün paralel saxlanılıb.

---

## 2. Mənbə Kodu və Sənədləşdirmə (2.5 bal)

Layihədə hazır kitabxana çeşidləmə/axtarış funksiyalarından (`std::sort`, `std::stable_sort`, `std::lower_bound`) istifadə edilməyib; bütün alqoritmlər sıfırdan C++17 ilə yazılıb.

* **I Hissə (4 mövzu):**
  * `part1_portfolio/01_linear_linked_list/linked_list.cpp` — `SinglyLinkedList` (`push_front`, `pop_front`, `contains`, `clear`, RAII destruktor).
  * `part1_portfolio/02_sorting_merge_quick/merge_quick.cpp` — Rekursiv `merge_sort_int`.
  * `part1_portfolio/03_hashing_open_addressing/hash_table.cpp` — FNV-1a heş və Linear Probing + tombstone dəstəkli `OpenHashTable`.
  * `part1_portfolio/04_nonlinear_bst_or_graph/bst.cpp` — `BST` (`insert`, `search`, rekursiv yaddaş təmizlənməsi).
* **II Hissə (Variant B):**
  * `part2_minicase_variant_b/src/main.cpp` — `insertion_sort`, `merge_sort`, `quick_sort`, `lower_bound_price`, deterministik LCG generatoru və `std::chrono::steady_clock` ölçmə dövrəsi.
  * `part2_minicase_variant_b/src/tests.cpp` — Unit və edge-case yoxlamaları.

---

## 3. Test Halları — Unit & Edge Cases (1.5 bal)

`part2_minicase_variant_b/src/tests.cpp` daxilində aşağıdakı 6 ssenari yoxlanılır:

1. **Boş massiv (`empty`):** `size == 0` halında crash və səhv indeks olmadan keçir.
2. **Tək element (`single`):** `N = 1` halında dəyişməz qalır.
3. **Təkrarlanan qiymətlər (`ties` / stability):** Eyni `price` dəyərinə malik məhsullarda `uid` artan sırasının qorunması yoxlanılır.
4. **Mənfi və sıfır qiymətlər (`negative / zero`):** Endirim/korreksiya və ya səhv giriş ssenarilərində müqayisənin düzgün işləməsi.
5. **Artıq sıralanmış giriş (`sorted`):** Artan ardıcıllığın qorunması.
6. **Tərs sıralanmış giriş (`reversed`):** Azalan ardıcıllığın düzgün çevrilməsi.

---

## 4. Nəzəri və Empirik Performans Analizi (2.0 bal)

### 4.1 Nəzəri Mürəkkəblik

| Alqoritm | Ən Yaxşı (`Ω`) | Orta (`Θ`) | Ən Pis (`O`) | Yaddaş |
| :--- | :--- | :--- | :--- | :--- |
| **Insertion Sort** | `Ω(N)` | `Θ(N^2)` | `O(N^2)` | `O(1)` |
| **Merge Sort** | `Ω(N log N)` | `Θ(N log N)` | `O(N log N)` | `O(N)` |
| **Quick Sort** | `Ω(N log N)` | `Θ(N log N)` | `O(N^2)` | `O(log N)` |

### 4.2 Empirik Ölçmələr (`benchmark.csv`)

Aşağıdakı cədvəli `.\bench.exe > part2_minicase_variant_b\results\benchmark.csv` əmrindən alınan faktiki nəticələrlə doldur (eyni `N` və `mode` üçün 3–5 təkrarın medianı tövsiyə olunur):

| Alqoritm | Rejim (`mode`) | N | Orta/Median Müddət (ms) | Qeyd |
| :--- | :--- | :--- | :--- | :--- |
| `insertion` | `random` / `sorted` / `reversed` | 1000, 5000 | `[results.csv]` | `N > 5000` üçün kəskin artır |
| `merge` | `random` / `sorted` / `reversed` | 1000, 5000, 20000 | `[results.csv]` | Sabit `O(N log N)` davranışı |
| `quick` | `random` / `sorted` / `reversed` | 1000, 5000, 20000 | `[results.csv]` | Pivot seçimindən asılıdır |

*(Qrafik: `results/benchmark.csv` əsasında Python `matplotlib` və ya Excel/PowerPoint ilə `N`–`ms` xətti qrafiki əlavə edilməlidir.)*

---

## 5. Texniki Refleksiya və AI Şəffaflıq Bəyanatı (2.0 bal)
**İstifadə məqsədi: Bu layihədə AI yalnız repozitoriya strukturunun planlaşdırılması, ilkin kod skeletlərinin müzakirəsi və hesabat şablonunun qurulması üçün köməkçi alət kimi istifadə olunub.**

### 5.1 Texniki Refleksiya (1.0 bal)
* **Əsas bug / məhdudiyyət:** Sadə `quick_sort_rec` implementasiyasında `int low, int high` indeksləri böyük `N`-də daşma riski yarada bilər və eyni qiymətli elementlərdə `uid` nəzərə alınmadığı üçün sabitlik pozula bilər; həmçinin `merge_sort` hər çağırışda əlavə `buf` ayırır.
* **`N > 10^7` üçün optimallaşdırma:** Kataloqu `price` diapazonuna görə shard/bucket-lərə bölmək, xarici yaddaşda (external merge sort / chunked disk I/O) işləmək, `std::size_t` indekslərdən və cache-friendly düzülüşdən istifadə etmək, paralel chunk çeşidləməsi tətbiq etmək.

### 5.2 AI Şəffaflıq Bəyanatı (1.0 bal)
* **AI-dən istifadə olunan hissələr:** Repo strukturunun planlaşdırılması, kod skeletlərinin ilkin qaralaması, rubrika üzrə hesabat şablonunun tərtibi və edge-case siyahısının strukturlaşdırılması.
* **Tələbə tərəfindən icra və yoxlama:** Faylların repozitoriyaya yerləşdirilməsi, şəxsi məlumatların doldurulması, `g++ -O2 -std=c++17` ilə kompilyasiya, `tests.cpp` və `benchmark.csv` nəticələrinin əldə edilməsi və qrafiklərin hazırlanması.
