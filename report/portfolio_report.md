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

E-ticarət kataloqunda məhsullar `price`, `rating`, `uid` (ilkin daxilolma/reytinq sırası) və `name` sahələri ilə saxlanılır. İstifadəçi qiymətə görə çeşidləmə tələb etdikdə **sabitlik (stability)** kritikdir: eyni qiymətə malik iki məhsulun əvvəlki sırası pozulmamalıdır. Bundan əlavə, müəyyən `[min_price, max_price]` aralığındakı məhsulları tapmaq üçün çeşidlənmiş massiv üzərində ikili sərhəd axtarışı (`lower_bound_price`, `upper_bound_price`) tətbiq olunur.

### Zaman–Yaddaş Kompromisi (Time-Space Trade-off)

| Alqoritm / Struktur | Əlavə Yaddaş | Sabitlik | Nə vaxt üstündür |
| :--- | :--- | :--- | :--- |
| **Insertion Sort** | `O(1)` | Bəli | Kiçik `N` və ya demək olar ki, sıralanmış girişlər |
| **Merge Sort** | `O(N)` | Bəli | Sabitlik və zəmanətli `O(N log N)` tələb olunduqda |
| **Quick Sort** | `O(log N)` (kiçik hissədə rekursiya ilə stek) | Xeyr (standart swap-da) | Böyük `N`-də az əlavə yaddaşla yüksək sürət lazım olduqda |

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
  * `part2_minicase_variant_b/src/main.cpp` — bütün üç çeşidləmə alqoritmi, ikili sərhəd axtarışı, sabitlik yoxlaması, altı test ssenarisi, nümunə kataloq və `std::chrono::steady_clock` ilə ölçmələr. Tək C++17 faylı kimi kompilyasiya olunur.

---

## 3. Test Halları — Unit & Edge Cases (1.5 bal)

`part2_minicase_variant_b/src/main.cpp` daxilində aşağıdakı 6 ssenari hər üç alqoritm üzrə yoxlanılır. Faktiki icra nəticəsi 6/6 PASS oldu. Məhsulların itirilməməsi və qiymət aralığı üzrə axtarış da yoxlanılıb.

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
| **İkili sərhəd axtarışı** | `Ω(log N)` | `Θ(log N)` | `O(log N)` | `O(1)` |

Aralıqdakı K məhsulun göstərilməsi ümumilikdə `O(log N + K)` vaxt tələb edir. Kodun Quick Sort hissəsində yalnız kiçik hissədə rekursiya aparıldığı üçün stek yaddaşı `O(log N)` qalır.

### 4.2 Empirik ölçmələr

Windows mühitində `g++ -std=c++17 -O2` ilə kompilyasiya edilmiş proqramın real icra nəticələri aşağıdadır. Hər alqoritm eyni giriş massivinin ayrıca surətində 3 dəfə işlədilib, median göstərilib. Girişin hazırlanması və doğruluq yoxlaması ölçmə intervalına daxil edilməyib.

| Giriş | N | Insertion (ms) | Merge (ms) | Quick (ms) |
| :--- | ---: | ---: | ---: | ---: |
| Təsadüfi | 1000 | 0.8599 | 0.1326 | 0.0656 |
| Təsadüfi | 5000 | 28.4876 | 0.7093 | 0.4415 |
| Təsadüfi | 20000 | 413.7621 | 3.2076 | 2.0125 |
| Artan | 1000 | 0.0059 | 0.0948 | 0.0118 |
| Artan | 5000 | 0.0321 | 0.5997 | 0.1136 |
| Artan | 20000 | 0.1295 | 2.9015 | 0.5950 |
| Azalan | 1000 | 1.5452 | 0.1102 | 0.0180 |
| Azalan | 5000 | 51.0583 | 0.6869 | 0.1606 |
| Azalan | 20000 | 764.0961 | 2.6814 | 0.6677 |

Bütün 9 giriş/ölçü kombinasiyasında Insertion və Merge Sort sabitlik yoxlamasından keçdi. Quick Sort hər kombinasiyada sabitliyi pozdu. Vaxt kompüterdən və sistemin yüklənməsindən asılı olaraq dəyişir.

**Qrafik — N = 20 000, hər giriş qrupu üçün nisbi icra vaxtı.**

```text
Təsadüfi
Insertion 413.7621  ##############################
Merge       3.2076  #
Quick       2.0125  #

Artan
Insertion   0.1295  #
Merge       2.9015  ##############################
Quick       0.5950  ######

Azalan
Insertion 764.0961  ##############################
Merge       2.6814  #
Quick       0.6677  #
```

Hər qrupun ən böyük vaxtı 30 işarəyə uyğun gəlir, müsbət vaxt ən azı bir işarə ilə göstərilir. Proqram bütün 9 qrup üçün qrafiki avtomatik yenidən yaradır.

Nümunədə 75–120 AZN aralığında 6 məhsul tapılıb. 75 AZN qiymətində olan iki məhsulun ilkin reytinq sırası Merge və Insertion Sort ilə qorunub, Quick Sort ilə dəyişib.

---

## 5. Texniki Refleksiya və AI Şəffaflıq Bəyanatı (2.0 bal)
**İstifadə məqsədi:** ChatGPT Part 2 C++ kodunun yenilənməsi, testlərin bir faylda birləşdirilməsi, performans ölçmələri, nümunə çıxışı və hesabatın hazırlanması üçün istifadə olunub.

### 5.1 Texniki Refleksiya (1.0 bal)
* **Əsas problem:** Köhnə giriş generatorunda qiymətlərin 10000 modulu ilə hesablanması böyük N üçün artan və azalan sıralamanı pozurdu. Yenilənmiş generator eyni məhsul dəstinin üç fərqli sırasını yaradır. Quick Sort bərabər qiymətlərdə ilkin sıranı poza bilir və Merge Sort əlavə bufer tələb edir.
* **`N > 10^7` üçün optimallaşdırma:** Kataloqu `price` diapazonuna görə shard/bucket-lərə bölmək, xarici yaddaşda (external merge sort / chunked disk I/O) işləmək, `std::size_t` indekslərdən və cache-friendly düzülüşdən istifadə etmək, paralel chunk çeşidləməsi tətbiq etmək.

### 5.2 AI Şəffaflıq Bəyanatı (1.0 bal)
* **AI-dən istifadə olunan hissələr:** Alqoritmlərin təkmilləşdirilməsi, testlərin birləşdirilməsi, nümunə və performans çıxışlarının yaradılması, kompilyasiya və faktiki icra yoxlaması, GitHub yeniləməsi.
* **Tələbənin işi:** Kodu VS Code-da açaraq alqoritmləri izah etmək, proqramı öz mühitində yenidən icra etmək və nəticələri təqdim etmək.
