// clang-format off
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;

#define int long long

using vi = vector<int>; using vvi = vector<vi>;
using pii = pair<int, int>; using vpii = vector<pii>;

template <class T>
using vector2D = vector<vector<T>>;

template<class T>
using vector3D = vector<vector<vector<T>>>;

template <class T>
vector2D<T> make_2d(int n, int m, T val = T{}) {
    return vector2D<T>(n, vector<T>(m, val));
}

template <class T>
vector3D<T> make_3d(int n, int m, int k, T val = T{}) {
    return vector3D<T>(n, vector2D<T>(m, vector<T>(k, val)));
}

template<class T>
using ordered_set = tree<T, null_type, std::less<T>,
        rb_tree_tag, tree_order_statistics_node_update>;

#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define nn '\n'

template <class T, class U>
static bool chmin(T& a, const U& b) { return b < a ? (a = b, true) : false; }

template <class T, class U>
static bool chmax(T& a, const U& b) { return a < b ? (a = b, true) : false; }

template <typename T>
std::istream& operator>>(std::istream& is, std::vector<T>& v) {
    for (auto& x : v) {
        is >> x;
    }
    return is;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v) {
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i) os << ' ';
        os << v[i];
    }
    return os;
}

constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MOD = 362880;

static void solve();

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    // cin >> T;
    while (T--) solve();
}
// clang-format on

#include <iostream>
#include <vector>

class LinearSieve {
private:
    std::vector<int> primes;
    std::vector<int> lp;
    int n;

public:
    LinearSieve(int size) : n(size) {
        lp.resize(n + 1, 0);

        for (int i = 2; i <= n; ++i) {
            if (lp[i] == 0) {
                lp[i] = i;
                primes.push_back(i);
            }

            for (int p : primes) {
                if (p > lp[i] || 1LL * i * p > n) break;
                lp[i * p] = p;
            }
        }
    }

    bool isPrime(int x) const {
        if (x < 2 || x > n) return false;
        return lp[x] == x;
    }

    std::vector<int> getPrimes() const {
        return primes;
    }

    int getLeastPrimeFactor(int x) const {
        if (x < 2 || x > n) return -1;
        return lp[x];
    }

    std::vector<std::pair<int, int>> factorize(int x) const {
        std::vector<std::pair<int, int>> factors;
        while (x > 1) {
            int p = lp[x];
            int cnt = 0;
            while (x % p == 0) {
                x /= p;
                cnt++;
            }
            factors.emplace_back(p, cnt);
        }
        return factors;
    }

    // при sqrt(x) <= n
    std::vector<std::pair<long long, int>> factorize_big(long long x) const {
        std::vector<std::pair<long long, int>> factors;

        for (int p : primes) {
            if (1LL * p * p > x) break;
            if (x % p == 0) {
                int cnt = 0;
                while (x % p == 0) { x /= p; ++cnt; }
                factors.emplace_back(p, cnt);
            }
        }

        if (x > 1) factors.emplace_back(x, 1);
        return factors;
    }

    void printPrimes() const {
        for (int p : primes) {
            std::cout << p << " ";
        }
        std::cout << std::endl;
    }
};

#include <iostream>
#include <vector>
#define int long long

struct Node {
    map<int, int> cnt;
};

class SegmentTree {
private:
    std::vector<Node> tree;
    vector<int> init;
    int n;

    Node Merge(const Node& node1, const Node& node2) {
        Node res;

        for (auto& [num, times] : node1.cnt) {
            res.cnt[num] += times;
        }

        for (auto& [num, times] : node2.cnt) {
            res.cnt[num] += times;
        }

        return res;
    }

private:
    void build(int index, int tree_left, int tree_right, const std::vector<int>& start) {
        if (tree_left == tree_right) {
            tree[index].cnt[start[tree_left]] = 1;
            return;
        }

        int tree_mid = (tree_left + tree_right) / 2;
        build(index * 2, tree_left, tree_mid, start);
        build(index * 2 + 1, tree_mid + 1, tree_right, start);
        tree[index] = Merge(tree[index * 2], tree[index * 2 + 1]);
    }

    int get(int index, int tree_left, int tree_right, int left, int right, int num) {
        if (left <= tree_left && tree_right <= right) {
            auto it = tree[index].cnt.find(num);
            return it == tree[index].cnt.end() ? 0ll : it->second;
        }
        if (right < tree_left || tree_right < left) return 0;

        int tree_mid = (tree_left + tree_right) / 2;
        return  get(index * 2, tree_left, tree_mid, left, right, num) +
                get(index * 2 + 1, tree_mid + 1, tree_right, left, right, num);
    }

    void update(int index, int tree_left, int tree_right, int pos, int num) {
        if (tree_right < pos || pos < tree_left) {
            return;
        }

        tree[index].cnt[init[pos]]--;
        if (tree[index].cnt[init[pos]] == 0) tree[index].cnt.erase(init[pos]);
        tree[index].cnt[num]++;

        if (tree_left == tree_right) return;

        int tree_mid = (tree_left + tree_right) / 2;
        update(index * 2, tree_left, tree_mid, pos, num);
        update(index * 2 + 1, tree_mid + 1, tree_right, pos, num);
    }

public:
    SegmentTree(const std::vector<int>& start)
            : n(start.size()), init(start) {
        tree.resize(4 * n, Node());
        build(1, 0, n - 1, start);
    }

    void update(int pos, int num) {
        update(1, 0, n - 1, pos, num);
        init[pos] = num;
    }

    int get(int left, int right, int num) {
        return get(1, 0, n - 1, left, right, num);
    }
};

const int MAXN = 100005;
vector<int> divs[MAXN];

void precalc_divisors() {
    for (int i = 1; i < MAXN; i++) {
        for (int j = i; j < MAXN; j += i) {
            divs[j].push_back(i);
        }
    }
}

void solve() {
    precalc_divisors();

    int n, query;
    std::cin >> n >> query;
    vi a(n);
    cin >> a;

    auto T = SegmentTree(a);

    for (int i = 0; i < query; ++i) {
        int type;
        cin >> type;

        if (type == 1) {
            int p, x;
            cin >> p >> x;
            p--;
            T.update(p, x);
        } else {
            int l, r, x;
            cin >> l >> r >> x;
            l--; r--;

            int ans = 0;
            for (int div : divs[x]) {
                ans += T.get(l, r, div);
            }

            cout << ans << nn;
        }
    }
}