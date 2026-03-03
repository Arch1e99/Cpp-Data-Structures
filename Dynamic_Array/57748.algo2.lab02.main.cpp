// ALGO2 IS1 221A LAB02
// Artur Kovalenko
// ka57748@zut.edu.pl

#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <cassert>
#include <functional>


template <typename T>
class dynamic_array {
private:
	T* array;
    size_t size_;
    size_t capacity_;
    double growth_;

    void reallocate(size_t new_capacity) {
        T* new_array = new T[new_capacity];
        for (size_t i = 0; i < size_; ++i)
            new_array[i] = array[i];
        delete[] array;
        array = new_array;
        capacity_ = new_capacity;
    }

public:
    dynamic_array(size_t initial_capacity = 1, double growth = 2.0)
        : size_(0), capacity_(initial_capacity), growth_(growth) {
        if (capacity_ == 0) capacity_ = 1;
        if (growth_ < 1.1) growth_ = 2.0;
        array = new T[capacity_];
    }

    ~dynamic_array() {
        delete[] array;
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }

    void add(const T& value) {
        if (size_ >= capacity_) {
            size_t newcap = static_cast<size_t>(capacity_ * growth_);
            if (newcap <= capacity_) newcap = capacity_ + 1;
            reallocate(newcap);
        }
        array[size_++] = value;
    }

    T& get(size_t i) {
        if (i >= size_) {
            std::cerr << "Invalid index " << i
                << " (max allowed " << (size_ ? size_ - 1 : 0) << ")\n";
			abort();
        }
        return array[i];
    }

    const T& get(size_t i) const {
        if (i >= size_) {
            std::cerr << "Invalid index " << i
                << " (max allowed " << (size_ ? size_ - 1 : 0) << ")\n";
			abort();
        }
        return array[i];
    }

    bool set(size_t i, const T& value) {
        if (i >= size_) return false;
        array[i] = value;
        return true;
    }

    void clear(bool free_data = false) {
        if (free_data) {
            if constexpr (std::is_pointer<T>::value) {
                for (size_t i = 0; i < size_; ++i) {
                    delete array[i];
                    array[i] = nullptr;
                }
            }
        }
        size_ = 0;
    }

    T& operator[](size_t i) {
        return get(i);
    }
    const T& operator[](size_t i) const {
		return get(i);
    }

    std::string to_string(size_t preview = 5) const {
        std::ostringstream oss;
        oss << "dynamic_array<size=" << size_ << ", capacity=" << capacity_ << ">\n";
        size_t show = (preview < size_) ? preview : size_;
        oss << "[first " << show << "] ";
        for (size_t i = 0; i < show; ++i) {
            if (i) oss << ", ";
            oss << array[i];
        }
        if (size_ > show) oss << ", ...";
        return oss.str();
    }

    void bubble_sort(std::function<bool(const T&, const T&)> cmp = nullptr) {
        if (size_ < 2) return;
        for (size_t n = size_; n > 1; --n) {
            bool swapped = false;
            for (size_t i = 0; i + 1 < n; ++i) {
                bool greater;
                if (cmp) {
                    greater = cmp(array[i + 1], array[i]);
                }
                else {
                    if constexpr (std::is_pointer<T>::value)
                        greater = (*array[i + 1]) < (*array[i]);
                    else
                        greater = array[i + 1] < array[i];
                }
                if (greater) {
                    std::swap(array[i], array[i + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }
};

struct SomeData {
    int key;
    std::string payload;

    bool operator<(const SomeData& other) const {
        return key < other.key;
    }
};

std::string random_string(size_t len) {
    static const char letters[] = "abcdefghijklmnopqrstuvwxyz";
    std::string s;
    s.reserve(len);
    for (size_t i = 0; i < len; ++i)
        s.push_back(letters[rand() % 26]);
    return s;
}

std::string format_data_ptr(const SomeData* d) {
    if (!d) return "(null)";
    std::ostringstream oss;
    oss << "{" << d->key << ", \"" << d->payload << "\"}";
    return oss.str();
}

int main(int argc, char** argv) {
    srand(static_cast<unsigned>(time(nullptr)));

    dynamic_array<SomeData*> arr;

    int order = 7;
    if (argc >= 2) {
        int o = atoi(argv[1]);
        if (o > 0 && o <= 8) order = o;
    }
    int n = 1;
    for (int i = 0; i < order; ++i) n *= 10;

    std::cout << "start experiment: adding " << n
        << " elements (order 10^" << order << ")\n";

    clock_t t1 = clock();
    double worst_time = 0.0;
    int worst_index = -1;

    for (int i = 0; i < n; ++i) {
        SomeData* d = new SomeData{ rand(), random_string(6) };

        clock_t t_add1 = clock();
        arr.add(d);
        clock_t t_add2 = clock();

        double t_elem = static_cast<double>(t_add2 - t_add1) / CLOCKS_PER_SEC;
        if (t_elem > worst_time) {
            worst_time = t_elem;
            worst_index = i;
            std::cout << "new worst add() time: " << worst_time
                << " s at index " << worst_index << "\n";
        }
    }

    clock_t t2 = clock();
    double total_time = static_cast<double>(t2 - t1) / CLOCKS_PER_SEC;
    double amortized = total_time / n;

    std::cout << "\nARRAY SNAPSHOT\n";
    std::cout << "dynamic_array<size=" << arr.size()
        << ", capacity=" << arr.capacity() << ">\n";
    std::cout << "[first 5] ";
    for (size_t i = 0; i < std::min<size_t>(5, arr.size()); ++i) {
        if (i) std::cout << ", ";
        std::cout << format_data_ptr(arr[i]);
    }
    if (arr.size() > 5) std::cout << ", ...";
    std::cout << "\n";

    std::cout << "\nTIMING\n";
    std::cout << "total time: " << total_time << " s\n";
    std::cout << "amortized time per add(): " << amortized << " s\n";
    std::cout << "worst single add() time: " << worst_time
        << " s at index " << worst_index << "\n";

    size_t demo = std::min<size_t>(20, arr.size());
    dynamic_array<SomeData*> demo_arr;
    for (size_t i = 0; i < demo; ++i)
        demo_arr.add(arr[i]);
    demo_arr.bubble_sort();

    std::cout << "\nSORT (first " << demo << ") \n[first "
        << demo << "] ";
    for (size_t i = 0; i < demo; ++i) {
        if (i) std::cout << ", ";
        std::cout << format_data_ptr(demo_arr[i]);
    }
    std::cout << "\n";

    arr.clear(true);
    std::cout << "\nmemory cleared.\n";

    return 0;
}
