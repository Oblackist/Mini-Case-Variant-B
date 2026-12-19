#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class OpenHashTable {
    enum class SlotState : uint8_t { Empty, Occupied, Deleted };

    struct Slot {
        string key;
        int value = 0;
        SlotState state = SlotState::Empty;
    };

    vector<Slot> slots_;
    size_t occupied_ = 0;
    size_t tombstones_ = 0;

    static size_t fnv1a_hash(const string& key) {
        size_t h = 14695981039346656037ULL;
        for (unsigned char c : key) {
            h ^= c;
            h *= 1099511628211ULL;
        }
        return h;
    }

    void rehash(size_t new_capacity) {
        vector<Slot> old = slots_;
        slots_.assign(new_capacity, Slot{});
        occupied_ = 0;
        tombstones_ = 0;
        for (const auto& s : old) {
            if (s.state == SlotState::Occupied) {
                insert(s.key, s.value);
            }
        }
    }

public:
    explicit OpenHashTable(size_t initial_capacity = 16)
        : slots_(initial_capacity < 8 ? 8 : initial_capacity) {}

    void insert(const string& key, int value) {
        if ((occupied_ + tombstones_ + 1) * 10 >= slots_.size() * 7) {
            size_t next_cap = (occupied_ * 2 >= slots_.size())
                                       ? slots_.size() * 2
                                       : slots_.size();
            rehash(next_cap);
        }

        size_t start = fnv1a_hash(key) % slots_.size();
        size_t first_deleted = slots_.size();

        for (size_t step = 0; step < slots_.size(); ++step) {
            size_t idx = (start + step) % slots_.size();
            Slot& slot = slots_[idx];

            if (slot.state == SlotState::Empty) {
                size_t target = (first_deleted != slots_.size()) ? first_deleted : idx;
                if (slots_[target].state == SlotState::Deleted) --tombstones_;
                slots_[target] = {key, value, SlotState::Occupied};
                ++occupied_;
                return;
            }
            if (slot.state == SlotState::Deleted && first_deleted == slots_.size()) {
                first_deleted = idx;
            } else if (slot.state == SlotState::Occupied && slot.key == key) {
                slot.value = value;
                return;
            }
        }
    }

    bool find(const string& key, int& out_value) const {
        size_t start = fnv1a_hash(key) % slots_.size();
        for (size_t step = 0; step < slots_.size(); ++step) {
            size_t idx = (start + step) % slots_.size();
            const Slot& slot = slots_[idx];
            if (slot.state == SlotState::Empty) return false;
            if (slot.state == SlotState::Occupied && slot.key == key) {
                out_value = slot.value;
                return true;
            }
        }
        return false;
    }

    bool erase(const string& key) {
        size_t start = fnv1a_hash(key) % slots_.size();
        for (size_t step = 0; step < slots_.size(); ++step) {
            size_t idx = (start + step) % slots_.size();
            Slot& slot = slots_[idx];
            if (slot.state == SlotState::Empty) return false;
            if (slot.state == SlotState::Occupied && slot.key == key) {
                slot.state = SlotState::Deleted;
                --occupied_;
                ++tombstones_;
                return true;
            }
        }
        return false;
    }

    size_t size() const { return occupied_; }
};

int main() {
    OpenHashTable ht(8);
    ht.insert("K1", 100);
    ht.insert("K2", 200);
    ht.insert("K1", 150); // update

    int v = 0;
    assert(ht.find("K1", v) && v == 150);
    assert(ht.erase("K1"));
    assert(!ht.find("K1", v));
    assert(ht.find("K2", v) && v == 200);

    for (int i = 0; i < 100; ++i) {
        ht.insert("ITEM_" + std::to_string(i), i);
    }
    assert(ht.find("ITEM_77", v) && v == 77);
    assert(ht.size() == 101);

    cout << "03_hashing_open_addressing OK\n";
    return 0;
}
