#include <cassert>
#include <cstddef>
#include <iostream>

using namespace std;

struct Node {
    int value;
    Node* next;
    explicit Node(int v) : value(v), next(nullptr) {}
};


class SinglyLinkedList {
    Node* head_ = nullptr;
    std::size_t size_ = 0;

public:
    SinglyLinkedList() = default;
    ~SinglyLinkedList() { clear(); }

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    void push_front(int value) {
        Node* node = new Node(value);
        node->next = head_;
        head_ = node;
        ++size_;
    }

    bool pop_front(int& out_value) {
        if (head_ == nullptr) return false;
        Node* old = head_;
        out_value = old->value;
        head_ = head_->next;
        delete old;
        --size_;
        return true;
    }

    bool contains(int target) const {
        for (const Node* cur = head_; cur != nullptr; cur = cur->next) {
            if (cur->value == target) return true;
        }
        return false;
    }

    void clear() {
        while (head_ != nullptr) {
            Node* old = head_;
            head_ = head_->next;
            delete old;
        }
        size_ = 0;
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
};

int main() {
    SinglyLinkedList list;
    int popped = 0;
    assert(list.empty());
    assert(!list.pop_front(popped));

    list.push_front(10);
    list.push_front(20);
    list.push_front(30);
    assert(list.size() == 3);
    assert(list.contains(20));
    assert(!list.contains(99));

    assert(list.pop_front(popped) && popped == 30);
    assert(list.pop_front(popped) && popped == 20);
    assert(list.pop_front(popped) && popped == 10);
    assert(list.empty());

    cout << "01_linear_linked_list OK\n";
    return 0;
}
