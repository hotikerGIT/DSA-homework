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
    auto matrix = make_2d<int>(n, n, 0);
    for (int i = 0; i < n; ++i) cin >> matrix[i];

    auto reach = make_2d<int>(n, n, 1e18);

    queue<vi> q;
    q.push({0, 0, 0});

    while (!q.empty()) {
        auto& cur = q.front();
        int i = cur[0];
        int j = cur[1];
        int d = cur[2];
        q.pop();

        if (!chmin(reach[i][j], d)) continue;

        vi dx = {0, 0, 1, -1};
        vi dy = {1, -1, 0, 0};

        for (int p = 0; p < 4; ++p) {
            int x = i + dx[p];
            int y = j + dy[p];

            if (x < 0 || x == n || y < 0 || y == n) continue;

            if ((i + j) % 2 == 0) {
                if (matrix[x][y] < matrix[i][j]) q.push({x, y, d + 1});
            }
            else {
                if (matrix[x][y] > matrix[i][j]) q.push({x, y, d + 1});
            }
        }
    }

    int ans = reach.back().back();
    cout << (ans == 1e18 ? -1 : ans + 1);
}