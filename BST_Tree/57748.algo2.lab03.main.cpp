// ALGO2 IS1 221A LAB03
// Artur Kovalenko
// ka57748@zut.edu.pl

#include <iostream>
#include <iomanip>
#include <cmath>
#include <random>
#include <chrono>
#include <sstream>

#include <map>
#include <vector>
#include <numeric>
#include <algorithm>
#include <functional>

using namespace std;

struct SomeObject {
    int a;
    char b;
};

// komparator dla SomeObject
struct SomeObjectCmp {
    bool operator()(const SomeObject& lhs, const SomeObject& rhs) const {
        if (lhs.a < rhs.a) return true;
        if (lhs.a > rhs.a) return false;
        return lhs.b < rhs.b;
    }
};

ostream& operator<<(ostream& os, const SomeObject& obj) {
    os << "(" << obj.a << ", " << obj.b << ")";
    return os;
}

template <typename T, typename Comparator = std::less<T>>
class bst {
    struct Node {
        T data;
        Node* parent;
        Node* left;
        Node* right;
        int id;
        Node(const T& d, int idx) : data(d), parent(nullptr), left(nullptr), right(nullptr), id(idx) {}
    };
private:
    Node* root;
    int size;
    int id_counter;
    Comparator cmp;

    bool is_equal(const T& x, const T& y) const {
        return !cmp(x, y) && !cmp(y, x);
    }

public:
    //kon
    bst(Comparator c = Comparator())
        : root(nullptr), size(0), id_counter(0), cmp(c) {
    }
    //des
    ~bst() { clear(root); }

    //add
    void add(const T& val) {
        Node* z = new Node(val, id_counter++);
        if (!root) {
            root = z;
            size = 1;
            return;
        }

        Node* x = root;
        Node* y = nullptr;
        while (x) {
            y = x;
            if (cmp(val, x->data))
                x = x->left;
            else
                x = x->right;
        }
        z->parent = y;
        if (cmp(val, y->data))
            y->left = z;
        else
            y->right = z;
        size++;
    }

    //find
    Node* find(const T& val) {
        Node* x = root;
        while (x) {
            if (is_equal(val, x->data)) return x;
            if (cmp(val, x->data))
                x = x->left;
            else
                x = x->right;
        }
        return nullptr;
    }

    // min el w poddrzewie
    Node* subtree_min(Node* u) {
        if (!u) return nullptr;
        while (u->left) u = u->left;
        return u;
    }

    // del el na pd wsk
    void erase(Node* z) {
        if (!z) return;

        if (z->left && z->right) {
            Node* s = subtree_min(z->right);
            swap(z->data, s->data);
            z = s;
        }

        Node* x = (z->left) ? z->left : z->right;
        if (x) x->parent = z->parent;

        if (!z->parent)
            root = x;
        else if (z == z->parent->left)
            z->parent->left = x;
        else
            z->parent->right = x;

        delete z;
        size--;
    }

    // del po wartosci
    void remove(const T& val) {
        Node* z = find(val);
        if (z) erase(z);
    }

    // min el w drzewie
    T get_min_node_data() const {
        Node* x = root;
        if (!x) throw runtime_error("empty tree");
        while (x->left) x = x->left;
        return x->data;
    }

    // wysokosc drzewa
    // public
    int height() const {
        return height_rec(root);
    }
    //priv
    int height_rec(Node* u) const {
        if (!u) return 0;
        return 1 + max(height_rec(u->left), height_rec(u->right));
    }

    void clear(Node* u) {
        if (!u) return;
        clear(u->left);
        clear(u->right);
        delete u;
    }

    int get_size() const { return size; }

    void print_preorder(Node* u, int& counter) {
        if (!u || counter >= 10) return;
        cout << "(" << u->id << ": [p: "
            << (u->parent ? to_string(u->parent->id) : "NULL")
            << ", l: " << (u->left ? to_string(u->left->id) : "NULL")
            << ", r: " << (u->right ? to_string(u->right->id) : "NULL")
            << "], data: " << u->data << "),\n";
        counter++;
        print_preorder(u->left, counter);
        print_preorder(u->right, counter);
    }

    void print_inorder(Node* u, int& counter) {
        if (!u || counter >= 10) return;
        print_inorder(u->left, counter);

        cout << u->data << " ";
        counter++;

        print_inorder(u->right, counter);
    }

    void show_tree() {
        cout << "binary search tree:\n";
        cout << "size: " << size << "\n";
        cout << "height: " << height() << "\n{\n";

        int counter = 0;
        print_preorder(root, counter);

        //counter = 0;
        //print_inorder(root, counter);

        cout << "\n}\n";
    }

};

struct RNG {
    mt19937 gen;
    RNG() : gen(static_cast<unsigned>(chrono::high_resolution_clock::now().time_since_epoch().count())) {}

    int rand_int() {
        uniform_int_distribution<int> d(-1'000'000, 1'000'000);
        return d(gen);
    }

    char rand_char() {
        static const char letters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
        uniform_int_distribution<int> d(0, sizeof(letters) - 2);
        return letters[d(gen)];
    }
};

void test() {
    vector<int> v(8);
    iota(v.begin(), v.end(), 0);
    map<int, int> heights, min_node_data;

    do {
        bst<int> t;
        for (int i : v)
            t.add(i);
        ++heights[t.height()];
        for (int i : v) {
            ++min_node_data[t.get_min_node_data()];
            t.remove(i);
        }
    } while (next_permutation(v.begin(), v.end()));

    for (auto [height, cnt] : heights)
        cout << height << ": " << cnt << endl;
    cout << "***" << endl;
    for (auto [data, cnt] : min_node_data)
        cout << data << ": " << cnt << endl;
    cout << "\n";
}

void performance_test() {
    //cout << fixed << setprecision(8);

    const int MAX_ORDER = 7;
    const int SEARCH_TRIES = 10000;

    RNG rng;
    using clock = chrono::high_resolution_clock;

    for (int o = 1; o <= MAX_ORDER; ++o) {
        int n = static_cast<int>(pow(10, o));
        bst<SomeObject, SomeObjectCmp> tree;

        auto t1 = clock::now();
        for (int i = 0; i < n; ++i)
            tree.add({ rng.rand_int(), rng.rand_char() });
        auto t2 = clock::now();

        double add_time = chrono::duration<double>(t2 - t1).count();
        int H = tree.height();
        double log2N = log2(n);

        cout << "o = " << o << " | n = " << n << "\n";
        cout << "add: total_time = " << add_time
            << " s, avg_per_insert = " << (add_time / n) << " s\n";
        cout << "height = " << H
            << " | height/n = " << (double)H / n
            << " | log2(n) = " << log2N
            << " | height/log2(n) = " << (double)H / log2N << "\n";

        tree.show_tree();

        int hits = 0;
        t1 = clock::now();
        for (int i = 0; i < SEARCH_TRIES; ++i) {
            SomeObject probe = { rng.rand_int(), rng.rand_char() };
            if (tree.find(probe)) hits++;
        }
        t2 = clock::now();

        double find_time = chrono::duration<double>(t2 - t1).count();
        cout << "find: total_time = " << find_time
            << " s, avg_per_search = " << (find_time / SEARCH_TRIES)
            << " s | hits = " << hits << " / " << SEARCH_TRIES << "\n\n";
    }
}

int main() {
    test();

    RNG rng;
    bst<SomeObject, SomeObjectCmp> tree;

    for (int i = 0; i < 10; ++i)
        tree.add({ rng.rand_int() % 100, char('A' + i) });

    performance_test();
    return 0;
}
