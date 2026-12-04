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

void solve() {
    int n, m;
    cin >> n >> m;
    vi a(n), b(m);
    cin >> a >> b;

    auto dp = make_2d<int>(m + 1, n + 1, 1e18);
    dp[0][0] = 0;

    for (int k = 1; k <= m; ++k) {
        dp[k][0] = 0;

        multiset<int> st;
        int cur_sum = 0;
        int left = 0;

        auto move_left = [&]() {
            cur_sum -= a[left];
            st.erase(st.find(dp[k][left]));
            left++;
        };

        auto add_num = [&](int index) {
            cur_sum += a[index];
            st.insert(dp[k][index]);
        };

        for (int i = 1; i <= n; ++i) {
            dp[k][i] = dp[k - 1][i];

            add_num(i - 1);
            while (left != i - 1 && cur_sum > b[k - 1]) move_left();
            if (cur_sum <= b[k - 1]) {
                chmin(dp[k][i], m - k + *st.begin());
            }
        }
    }

    int ans = dp.back().back();
    cout << (ans == 1e18 ? -1 : ans) << nn;
}