// ALGO2 IS1 221A LAB01 
// Artur Kovalenko
// ka57748@zut.edu.pl

#include <iostream>
#include <string>
#include <sstream>
#include <ctime>
#include <cmath>
#include <stdexcept>
#include <type_traits>

template<typename T>
class linked_list {
public:
    struct node {
        T data;
        node* prev;
        node* next;
        node(const T& d, node* p = nullptr, node* n = nullptr)
            : data(d), prev(p), next(n) {
        }
    };

private:
    node* head_ = nullptr;
    node* tail_ = nullptr;
    size_t size_ = 0;

    template<typename U>
    static void maybe_delete(U&, std::false_type) {}

    template<typename U>
    static void maybe_delete(U& ptr, std::true_type) {
        if (ptr) { delete ptr; ptr = nullptr; }
    }


    void unlink_and_delete_node(node* nd, bool free_data) {
        if (!nd) return;
        if (nd->prev) nd->prev->next = nd->next; else head_ = nd->next;
        if (nd->next) nd->next->prev = nd->prev; else tail_ = nd->prev;
        if (free_data) maybe_delete(nd->data, std::is_pointer<T>{});
        delete nd;
        --size_;
    }

    node* get_node_at(size_t index) const {
        if (index >= size_) throw std::out_of_range("index out of range");
        if (index < size_ / 2) {
            node* cur = head_;
            for (size_t i = 0; i < index; ++i) cur = cur->next;
            return cur;
        }
        else {
            node* cur = tail_;
            for (size_t i = size_ - 1; i > index; --i) cur = cur->prev;
            return cur;
        }
    }

public:
    linked_list() = default;

    ~linked_list() {
        clear(false);
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void add(const T& value) {
        node* nd = new node(value, tail_, nullptr);
        if (!head_) head_ = nd; else tail_->next = nd;
        tail_ = nd;
        ++size_;
    }

    void add_front(const T& value) {
        node* nd = new node(value, nullptr, head_);
        if (!tail_) tail_ = nd; else head_->prev = nd;
        head_ = nd;
        ++size_;
    }

    bool remove_back(bool free_data = false) {
        if (!tail_) return false;
        unlink_and_delete_node(tail_, free_data);
        return true;
    }

    bool remove_front(bool free_data = false) {
        if (!head_) return false;
        unlink_and_delete_node(head_, free_data);
        return true;
    }

    T& at(size_t index) {
        return get_node_at(index)->data;
    }

    const T& at(size_t index) const {
        return get_node_at(index)->data;
    }

    void set(size_t index, const T& value, bool free_old_data = false) {
        node* nd = get_node_at(index);
        if (free_old_data) maybe_delete(nd->data, std::is_pointer<T>{});
        nd->data = value;
    }

    node* find(const T& pattern, int (*cmp)(const T&, const T&)) const {
        for (node* cur = head_; cur; cur = cur->next) {
            if (cmp(cur->data, pattern) == 0) return cur;
        }
        return nullptr;
    }

    bool find_and_remove(const T& pattern, int (*cmp)(const T&, const T&), bool free_data = false) {
        node* cur = head_;
        while (cur) {
            if (cmp(cur->data, pattern) == 0) {
                unlink_and_delete_node(cur, free_data);
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    void add_ordered(const T& value, int (*cmp)(const T&, const T&)) {
        if (!head_) { add(value); return; }
        node* cur = head_;
        while (cur && cmp(cur->data, value) <= 0) cur = cur->next;
        if (!cur) { add(value); }
        else if (!cur->prev) { add_front(value); }
        else {
            node* nd = new node(value);
            nd->prev = cur->prev;
            nd->next = cur;
            cur->prev->next = nd;
            cur->prev = nd;
            ++size_;
        }
    }

    void clear(bool free_data = false) {
        node* cur = head_;
        while (cur) {
            node* next = cur->next;
            if (free_data) maybe_delete(cur->data, std::is_pointer<T>{});
            delete cur;
            cur = next;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }

    std::string to_string(size_t limit = 5, std::string(*elem_to_string)(const T&) = nullptr) const {
        std::ostringstream oss;
        oss << "linked_list@" << this << " size=" << size_ << " [";
        size_t count = 0;
        for (node* cur = head_; cur && count < limit; cur = cur->next, ++count) {
            if (count) oss << ", ";
            if (elem_to_string) oss << elem_to_string(cur->data);
            else oss << "...";
        }
        if (size_ > limit) oss << ", ...";
        oss << "]";
        return oss.str();
    }
};

struct some_object {
    int field_1;
    char field_2;
};


std::string some_object_ptr_to_string(some_object* const& p) {
    if (!p) return "{NULL}";
    std::ostringstream oss;
    oss << "{" << p->field_1 << ", '" << p->field_2 << "'}";
    return oss.str();
}

int some_objects_cmp_ptr(some_object* const& a, some_object* const& b) {
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    int diff = a->field_1 - b->field_1;
    if (diff != 0) return diff;
    return static_cast<int>(a->field_2) - static_cast<int>(b->field_2);
}

some_object* gen_random_object() {
    some_object* so = new some_object;
    so->field_1 = rand() % 10001;
    so->field_2 = static_cast<char>('a' + (rand() % 26));
    return so;
}

some_object* gen_random_pattern() {
    return gen_random_object();
}

int main() {
    srand(12345);
    linked_list<some_object*>* ll = new linked_list<some_object*>();

    const int MAX_ORDER = 6;
    const int SEARCH_TRIALS = 10000;

    // czesc 1 eksperyment czasowy 
    for (int o = 1; o <= MAX_ORDER; ++o) {
        int n = static_cast<int>(pow(10, o));
        std::cout << "rzad: 10^" << o << " (n = " << n << ") \n";

        clock_t t1 = clock();
        for (int i = 0; i < n; ++i) ll->add(gen_random_object());
        clock_t t2 = clock();
        double total_add_ms = (t2 - t1) * 1000.0 / CLOCKS_PER_SEC;
        double avg_add_ms = total_add_ms / n;
        std::cout << ll->to_string(5, some_object_ptr_to_string) << "\n";
        std::cout << "Dodawanie: total = " << total_add_ms << " ms, avg = " << avg_add_ms << " ms/op\n";

        t1 = clock();
        int removed = 0;
        for (int i = 0; i < SEARCH_TRIALS; ++i) {
            some_object* pattern = gen_random_pattern();
            if (ll->find_and_remove(pattern, some_objects_cmp_ptr, true)) removed++;
            delete pattern;
        }
        t2 = clock();
        double total_find_ms = (t2 - t1) * 1000.0 / CLOCKS_PER_SEC;
        double avg_find_ms = total_find_ms / SEARCH_TRIALS;
        std::cout << ll->to_string(5, some_object_ptr_to_string) << "\n";
        std::cout << "Find+Remove: total = " << total_find_ms << " ms, avg = " << avg_find_ms
            << " ms/op, removed = " << removed << "\n";

        ll->clear(true);
        std::cout << "Po clear(): " << ll->to_string(3, some_object_ptr_to_string) << "\n\n";
    }

    // czesc 2 wyw wszystkich fun
    std::cout << "demonstracja funkcji (od a do k)\n";

    auto* A = new some_object{ 10, 'a' };
    auto* B = new some_object{ 20, 'b' };
    auto* C = new some_object{ 30, 'c' };
    ll->add(A);
    ll->add(B);
    ll->add(C);
    std::cout << "(a) add: " << ll->to_string(5, some_object_ptr_to_string) << "\n";

    auto* F = new some_object{ 5, 'f' };
    ll->add_front(F);
    std::cout << "(b) add_front: " << ll->to_string(5, some_object_ptr_to_string) << "\n";

    ll->remove_back(true);
    std::cout << "(c) remove_back: " << ll->to_string(5, some_object_ptr_to_string) << "\n";

    ll->remove_front(true);
    std::cout << "(d) remove_front: " << ll->to_string(5, some_object_ptr_to_string) << "\n";

    some_object* elem = ll->at(0);
    std::cout << "(e) at(0): " << some_object_ptr_to_string(elem) << "\n";

    auto* X = new some_object{ 99, 'x' };
    ll->set(0, X, true);
    std::cout << "(f) set(0): " << ll->to_string(5, some_object_ptr_to_string) << "\n";

    auto* pattern = new some_object{ 20, 'b' };
    auto* found = ll->find(pattern, some_objects_cmp_ptr);
    std::cout << "(g) find: " << (found ? "znaleziono" : "nie znaleziono") << "\n";

    ll->find_and_remove(pattern, some_objects_cmp_ptr, true);
    std::cout << "(h) find_and_remove: " << ll->to_string(5, some_object_ptr_to_string) << "\n";
    delete pattern;

    ll->clear(true);
    ll->add_ordered(new some_object{ 15, 'a' }, some_objects_cmp_ptr);
    ll->add_ordered(new some_object{ 5, 'b' }, some_objects_cmp_ptr);
    ll->add_ordered(new some_object{ 25, 'c' }, some_objects_cmp_ptr);
    std::cout << "(i) add_ordered: " << ll->to_string(5, some_object_ptr_to_string) << "\n";

    ll->clear(true);
    std::cout << "(j) clear: " << ll->to_string(3, some_object_ptr_to_string) << "\n";

    delete ll;
    return 0;
}
