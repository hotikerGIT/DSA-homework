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

void solve() {
    int n;
    cin >> n;
    vi a(n);
    cin >> a;

    int c0 = 0, c1 = 0, c2 = 0;
    for (int num : a) {
        c0 += num == 0;
        c1 += num > 0;
        c2 += num < 0;
    }

    int deleted = -1;
    int mn = 1e18;
    int ind = -1;

    if (c2 == 0) {
        if (c0 == 1) {
            for (int i = 0; i < n; ++i) {
                if (a[i] == 0) ind = i;
            }
            deleted = ind + 1;
        }
    } else if (c2 % 2 == 0) {
        for (int i = 0; i < n; ++i) {
            if (a[i] < 0) continue;

            if (a[i] < mn) {
                chmin(mn, a[i]);
                ind = i;
            }
        }

        deleted = ind + 1;

    } else {
        for (int i = 0; i < n; ++i) {
            if (a[i] >= 0) continue;

            if (a[i] < mn) {
                chmin(mn, a[i]);
                ind = i;
            }
        }

        deleted = ind + 1;
    }

    if (deleted > 0) {
        cout << 2 << ' ' << deleted << nn;
    }

    vi res;
    for (int i = 1; i <= n; ++i) {
        if (i != deleted) res.push_back(i);
    }

    for (int i = 0; i < n - 1 - (deleted > 0); ++i) {
        cout << 1 << ' ' << res[i] << ' ' << res[i + 1] << nn;
    }
}