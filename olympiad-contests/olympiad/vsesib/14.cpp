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
     cin >> T;
    while (T--) solve();
}
// clang-format on

int check(int n) {
    vi sums = {1, 4, 9};

    int last = 1 + 2 * (n - 1);
    int s = (1 + last) * n / 2;
    int save = s;
    s -= n % 4 == 0 ? 0 : sums[n % 4 - 1];
    int half = s / 2;

    vi dx = {1, 1, 4};
    vi dy = {0, 3, 5};

    int x = half;
    int y = half;
    if (n % 4 != 0) {
        x += dx[n % 4 - 1];
        y += dy[n % 4 - 1];
    }

    int ans = x * x + y * y;
    if (n % 4 == 2 && n > 2) ans -= 2;
    return ans;
}

void solve() {
    int n;
    cin >> n;
    vi sums = {1, 4, 9};

    int last = 1 + 2 * (n - 1);
    int s = (1 + last) * n / 2;
    int save = s;
    s -= n % 4 == 0 ? 0 : sums[n % 4 - 1];
    int half = s / 2;

    vi dx = {1, 1, 4};
    vi dy = {0, 3, 5};

    int x = half;
    int y = half;
    if (n % 4 != 0) {
        x += dx[n % 4 - 1];
        y += dy[n % 4 - 1];
    }

    int ans = x * x + y * y;
    if (n % 4 == 2 && n > 2) ans -= 2;
    cout << ans << ' ' << save * save << nn;

//    int max_n = 25;
//    for (int n = 1; n < max_n; ++n) {
//        vi delta(n);
//        for (int i = 0; i < n; ++i) delta[i] = 1 + 2 * i;
//
//        int best_ans = 1e18;
//        for (int mask = 0; mask < 1 << n; ++mask) {
//            int x = 0;
//            int y = 0;
//
//            for (int b = 0; b < n; ++b) {
//                int bit = (mask >> b) & 1;
//
//                if (bit) x += delta[b];
//                else y += delta[b];
//            }
//
//            chmin(best_ans, x * x + y * y);
//        }
//
//        if (best_ans != check(n)) {
//            cout << "WRONG FOR " << n << nn;
//            cout << "EXPECTED " << best_ans << " GOT " << check(n) << nn;
//        }
//    }
}