// ALGO2 IS1 221A LAB04
// Artur Kovalenko
// ka57748@zut.edu.pl

#include <iostream>
#include <iomanip>
#include <cmath>
#include <random>
#include <chrono>
#include <sstream>
#include <string>

#include <map>
#include <vector>
#include <numeric>
#include <algorithm>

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
class red_black_tree {
    enum Color { RED, BLACK };

    struct Node {
        T data;
        Color color;
        Node* parent;
        Node* left;
        Node* right;
        int id;
        Node(const T& d, int idx)
            : data(d), color(RED), parent(nullptr), left(nullptr), right(nullptr), id(idx) {
        }
    };

private:
    Node* root;
    int size;
    int id_counter;
    Comparator cmp;

    bool is_equal(const T& x, const T& y) const {
        return !cmp(x, y) && !cmp(y, x);
    }

    Color color_of(Node* x) const {
        return x ? x->color : BLACK; // NULL traktujemy jako czarne lisci
    }

    // rotacja w lewo: argumenty: dziecko (prawy potomek), rodzic
    void rotate_left(Node* child, Node* parent) {
        if (!parent || !child) return;
        if (child != parent->right) return; // zabezpieczenie, zgodnie z para dziecko-rodzic

        parent->right = child->left;
        if (child->left)
            child->left->parent = parent;

        child->parent = parent->parent;
        if (!parent->parent)
            root = child;
        else if (parent == parent->parent->left)
            parent->parent->left = child;
        else
            parent->parent->right = child;

        child->left = parent;
        parent->parent = child;
    }

    // rotacja w prawo: argumenty: dziecko (lewy potomek), rodzic
    void rotate_right(Node* child, Node* parent) {
        if (!parent || !child) return;
        if (child != parent->left) return;

        parent->left = child->right;
        if (child->right)
            child->right->parent = parent;

        child->parent = parent->parent;
        if (!parent->parent)
            root = child;
        else if (parent == parent->parent->left)
            parent->parent->left = child;
        else
            parent->parent->right = child;

        child->right = parent;
        parent->parent = child;
    }

    void insert_fixup(Node* z) {
        while (z != root && color_of(z->parent) == RED) {
            Node* p = z->parent;
            Node* g = p->parent;
            if (!g) break;

            if (p == g->left) {
                Node* u = g->right; // wujek
                if (color_of(u) == RED) {
                    // przypadek 1: wujek czerwony – przekolorowanie
                    p->color = BLACK;
                    u->color = BLACK;
                    g->color = RED;
                    z = g;
                }
                else {
                    if (z == p->right) {
                        // przypadek 2: zewnętrzny – zamiana w wewnętrzny
                        rotate_left(z, p);
                        std::swap(z, p);
                    }
                    // przypadek 3
                    p->color = BLACK;
                    g->color = RED;
                    rotate_right(p, g);
                }
            }
            else {
                // symetrycznie dla prawej strony
                Node* u = g->left;
                if (color_of(u) == RED) {
                    p->color = BLACK;
                    u->color = BLACK;
                    g->color = RED;
                    z = g;
                }
                else {
                    if (z == p->left) {
                        rotate_right(z, p);
                        std::swap(z, p);
                    }
                    p->color = BLACK;
                    g->color = RED;
                    rotate_left(p, g);
                }
            }
        }
        if (root)
            root->color = BLACK;
    }

    int height_rec(Node* u) const {
        if (!u) return 0;
        return 1 + max(height_rec(u->left), height_rec(u->right));
    }

    void clear_rec(Node* u) {
        if (!u) return;
        clear_rec(u->left);
        clear_rec(u->right);
        delete u;
    }

    void print_preorder(Node* u, int& counter, int limit = 100) const {
        if (!u || counter >= limit) return;
        cout << "(" << u->id << ": ["
            << (u->color == RED ? "red" : "black")
            << ", p: " << (u->parent ? std::to_string(u->parent->id) : string("NULL"))
            << ", l: " << (u->left ? std::to_string(u->left->id) : string("NULL"))
            << ", r: " << (u->right ? std::to_string(u->right->id) : string("NULL"))
            << "] " << u->data << "),\n";
        ++counter;
        print_preorder(u->left, counter, limit);
        print_preorder(u->right, counter, limit);
    }

    void print_inorder(Node* u, int& counter, int limit = 100) const {
        if (!u || counter >= limit) return;
        print_inorder(u->left, counter, limit);
        cout << u->data << " ";
        ++counter;
        print_inorder(u->right, counter, limit);
    }

    // pomocnicze do to_string()
    void to_string_preorder(Node* u, std::ostringstream& oss) const {
        if (!u) return;
        oss << "(" << u->id << ": ["
            << (u->color == RED ? "red" : "black")
            << ", p: " << (u->parent ? std::to_string(u->parent->id) : string("NULL"))
            << ", l: " << (u->left ? std::to_string(u->left->id) : string("NULL"))
            << ", r: " << (u->right ? std::to_string(u->right->id) : string("NULL"))
            << "] " << u->data << "), ";
        to_string_preorder(u->left, oss);
        to_string_preorder(u->right, oss);
    }

    // pomocnicze do clear(bool)
    void clear_recursive(Node* u, bool free_data) {
        if (!u) return;
        clear_recursive(u->left, free_data);
        clear_recursive(u->right, free_data);

        if (free_data) {
            // clear(true) TYLKO gdy T jest wskaźnikiem
            delete u->data;
        }
        delete u;
    }

public:
    red_black_tree(Comparator c = Comparator())
        : root(nullptr), size(0), id_counter(0), cmp(c) {
    }

    ~red_black_tree() {
        clear_rec(root);
    }

    // dodanie nowego elementu
    void add(const T& val) {
        Node* z = new Node(val, id_counter++);
        Node* y = nullptr;
        Node* x = root;

        while (x) {
            y = x;
            if (cmp(z->data, x->data))
                x = x->left;
            else
                x = x->right;
        }
        z->parent = y;
        if (!y) {
            root = z;
        }
        else if (cmp(z->data, y->data)) {
            y->left = z;
        }
        else {
            y->right = z;
        }

        ++size;
        insert_fixup(z);
    }

    void add(const T& val, Comparator) {
        add(val);
    }

    // wyszukiwanie
    Node* find(const T& val) const {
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

    // dane w korzeniu – potrzebne do test()
    T get_root_data() const {
        if (!root) throw std::runtime_error("empty tree");
        return root->data;
    }

    //inorder
    void print_inorder() const {
        int counter = 0;
        print_inorder(root, counter);
        cout << "\n";
    }

    //preorder
    void show_tree() const {
        cout << "red black tree:\n";
        cout << "size: " << size << "\n{\n";
        int counter = 0;
        print_preorder(root, counter);
        cout << "}\n";
    }

    // reprezentacja napisowa drzewa
    std::string to_string() const {
        std::ostringstream oss;
        oss << "red black tree:\n";
        oss << "size: " << size << "\n{\n";
        to_string_preorder(root, oss);
        oss << "\n}\n";
        return oss.str();
    }

    // wysokosc drzewa
    int height() const {
        return height_rec(root);
    }

    // czyszczenie drzewa (bez usuwania danych T)
    void clear() {
        clear_rec(root);
        root = nullptr;
        size = 0;
    }

    // clear(true) TYLKO gdy T jest wskaznikiem
    void clear(bool free_data) {
        clear_recursive(root, free_data);
        root = nullptr;
        size = 0;
    }

    int get_size() const { return size; }
};

template<typename T>
using rbt = red_black_tree<T>;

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

void test()
{
    std::vector<int> v(8);
    std::iota(v.begin(), v.end(), 0);
    std::map<int, int> heights, root_data;
    do
    {
        rbt<int> t;
        for (int i : v)
            t.add(i, std::less<int>{});
        ++heights[t.height()];
        ++root_data[t.get_root_data()];
    } while (std::next_permutation(v.begin(), v.end()));
    for (auto [height, cnt] : heights)
        std::cout << height << ": " << cnt << std::endl;
    std::cout << "***" << std::endl;
    for (auto [data, cnt] : root_data)
        std::cout << data << ": " << cnt << std::endl;
}

void performance_test() {
    const int MAX_ORDER = 7;
    const int SEARCH_TRIES = 10000;

    RNG rng;
    using clock = chrono::high_resolution_clock;

    for (int o = 1; o <= MAX_ORDER; ++o) {
        int n = static_cast<int>(pow(10, o));
        red_black_tree<SomeObject, SomeObjectCmp> tree;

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
    cout << "\n";
    performance_test();
    return 0;
}
