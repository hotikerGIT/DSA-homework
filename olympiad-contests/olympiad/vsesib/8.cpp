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
constexpr int MOD = 1e9 + 7;

static void solve();

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    // cin >> T;
    while (T--) solve();
}
// clang-format on

#include <numeric>
#include <vector>

class DSU {
public:
    DSU(int n) : p(n), s(n, 1) {
        std::iota(p.begin(), p.end(), 0);
    }

    bool share(int u, int v) {return root(u) == root(v);}

    void unite(int u, int v) {
        int ru = root(u), rv = root(v);
        if (ru == rv) {return;}
        if (s[ru] > s[rv]) {
            std::swap(u, v);
            std::swap(ru, rv);
        }
        p[ru] = rv; s[rv] += s[ru];
    }

    std::vector<int> p, s;

    int root(int x) {
        if (p[x] == x) {return x;}
        int r = root(p[x]);
        return p[x] = r;
    }
};


void solve() {
    int n, l, r;
    cin >> n >> l >> r;
    vi p(n);
    cin >> p;
    map<int, int> place_by_driver;
    for (int i = 0; i < n; ++i) {
        place_by_driver[p[i] - 1] = i;
    }

    vi possible(n, 1);
    vi marked(n);
    auto dsu = DSU(n);

    for (int i = 0; i < n; ++i) {
        int place = place_by_driver[i];

        int rp = 0;
        int lp = 0;
        if (place < n - 1) {
            if (marked[place + 1]) {
                rp = dsu.s[dsu.root(place + 1)];
                dsu.unite(place, place + 1);
            }
        }

        if (place > 0) {
            if (marked[place - 1]) {
                lp = dsu.s[dsu.root(place - 1)];
                dsu.unite(place, place - 1);
            }
        }

        if (place - lp <= 0) possible[i] += min(lp, r);
        else possible[i] += max(0ll, min(lp - l, r));
        possible[i] += min(l, rp);
        marked[place] = 1;
    }

    int ans = 1;
    for (int num : possible) ans = (ans * num) % MOD;
    cout << ans;
}