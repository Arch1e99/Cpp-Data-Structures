// ALGO2 IS1 221A LAB05
// Artur Kovalenko
// ka57748@zut.edu.pl

#include <iostream>
#include <string>
#include <sstream>
#include <ctime>
#include <cmath>
#include <cstdlib>

using namespace std;

struct some_object {
    int key;
};

// komparator
bool some_objects_cmp(some_object* const& a, some_object* const& b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return a->key >= b->key;
}

// funkcja pomocnicza do generowania losowego obiektu
some_object* create_random_some_object() {
    some_object* so = new some_object;
    so->key = rand();
    return so;
}

// funkcja do wypisania skroconej wersji kopca
template<typename T>
T my_min(const T& a, const T& b) {
    return (a < b) ? a : b;
}

template<typename T>
class binary_heap {
private:
    T* data;
    size_t size_;
    size_t capacity_;

    // pomocnicza funkcja powiekszajaca tablice dynamiczna
    void ensure_capacity(size_t min_capacity) {
        if (capacity_ >= min_capacity) {
            return;
        }

        size_t new_capacity = (capacity_ == 0) ? 1 : capacity_;
        while (new_capacity < min_capacity) {
            new_capacity *= 2;
        }

        T* new_data = new T[new_capacity];

        size_t count = (size_ < new_capacity) ? size_ : new_capacity;
        for (size_t i = 0; i < count; ++i) {
            new_data[i] = data[i];
        }

        delete[] data;
        data = new_data;
        capacity_ = new_capacity;
    }

    // (e) REKURENCYJNE PRZEKOPCOWANIE W GORE
    void heapify_up(size_t index, bool (*cmp)(const T&, const T&)) {
        if (size_ == 0 || index == 0) return;

        size_t parent = (index - 1) / 2;

        if (cmp(data[parent], data[index])) {
            return; // wlasnosc kopca spelniona
        }

        T tmp = data[parent];
        data[parent] = data[index];
        data[index] = tmp;

        heapify_up(parent, cmp);
    }

    // (f) REKURENCYJNE PRZEKOPCOWANIE W DOL
    void heapify_down(size_t index, bool (*cmp)(const T&, const T&)) {
        if (size_ == 0) return;

        size_t left = 2 * index + 1;
        size_t right = 2 * index + 2;
        size_t best = index;

        if (left < size_ && !cmp(data[best], data[left])) {
            best = left;
        }
        if (right < size_ && !cmp(data[best], data[right])) {
            best = right;
        }

        if (best == index) return;

        T tmp = data[index];
        data[index] = data[best];
        data[best] = tmp;

        heapify_down(best, cmp);
    }

public:
    binary_heap() : data(nullptr), size_(0), capacity_(0) {}

    ~binary_heap() {
        delete[] data; // nie usuwamy obiektow wskazywanych przez T*
    }

    // (a) DODANIE NOWEGO ELEMENTU
    void add(const T& value, bool (*cmp)(const T&, const T&)) {
        ensure_capacity(size_ + 1);
        data[size_] = value;

        if (size_ > 0) {
            heapify_up(size_, cmp);
        }

        ++size_;
    }

    // (b) POBRANIE I USUNIECIE MAKSIMUM (korzenia)
    T poll(bool (*cmp)(const T&, const T&)) {
        if (size_ == 0) {
            return T{};
        }

        T max_value = data[0];
        data[0] = data[size_ - 1];
        --size_;

        if (size_ > 0) {
            heapify_down(0, cmp);
        }

        return max_value;
    }

    // (c) CZYSZCZENIE KOPCA
    void clear() {
        size_ = 0;
    }

    // (d) NAPISOWA REPREZENTACJA KOPCA (skrotowa)
    string to_string(size_t max_elements = 20) const {
        ostringstream oss;
        oss << "[";

        size_t limit = my_min(max_elements, size_);
        for (size_t i = 0; i < limit; ++i) {
            oss << data[i]; // wypisze adres wskaznika
            if (i + 1 < limit) oss << ", ";
        }

        if (size_ > limit) {
            oss << ", ...";
        }

        oss << "]";
        return oss.str();
    }

    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }
};

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    const int MAX_ORDER = 7;
    binary_heap<some_object*>* bh = new binary_heap<some_object*>();

    for (int o = 1; o <= MAX_ORDER; o++) {
        const int n = static_cast<int>(pow(10.0, o));

        cout << "\nEksperyment dla n = 10^" << o << " (n = " << n << ")\n";

        clock_t t1 = clock();
        for (int i = 0; i < n; i++) {
            some_object* so = create_random_some_object();
            bh->add(so, some_objects_cmp);
        }
        clock_t t2 = clock();

        double add_total = double(t2 - t1) / CLOCKS_PER_SEC;
        double add_avg = add_total / n;

        cout << "Po dodaniu elementow:\n";
        cout << "  Rozmiar kopca: " << bh->size() << "\n";
        if (n <= 100) cout << "  Kopiec (skrotowo): " << bh->to_string(20) << "\n";
        cout << "  Czas dodawania (calkowity): " << add_total << " s\n";
        cout << "  Czas dodawania (sredni):    " << add_avg << " s\n";

        t1 = clock();
        for (int i = 0; i < n; i++) {
            some_object* polled = bh->poll(some_objects_cmp);

            if (n <= 20 && polled && i < 10) {
                cout << "  Polled[" << i << "]: key=" << polled->key
                    <<"\n";
            }

            delete polled;
        }
        t2 = clock();

        double poll_total = double(t2 - t1) / CLOCKS_PER_SEC;
        double poll_avg = poll_total / n;

        cout << "Po pobraniu wszystkich elementow:\n";
        cout << "  Rozmiar kopca: " << bh->size() << " (pusty)\n";
        cout << "  Czas pobierania (calkowity): " << poll_total << " s\n";
        cout << "  Czas pobierania (sredni):    " << poll_avg << " s\n";

        bh->clear();
    }

    delete bh;
    return 0;
}