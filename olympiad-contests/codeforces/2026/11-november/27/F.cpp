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
    vvi bigraph(2 * n + 1);
    vvi graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;

        graph[a].push_back(b);
        graph[b].push_back(a);

        if (c == 1) {
            bigraph[a].push_back(b + n);
            bigraph[b].push_back(a + n);
        } else {
            bigraph[a + n].push_back(b);
            bigraph[b + n].push_back(a);
        }
    }

    vi visited(2 * n + 1);
    vi components(2 * n + 1);
    vi components_good(2 * n + 1);

    auto get_friend = [&](int v) {
        if (v <= n) return v + n;
        return v - n;
    };

    auto dfs_comp = [&](int cur, int id, auto&& self) -> void {
        if (components[cur]) return;
        components[cur] = id;
        for (int next : graph[cur]) self(next, id, self);
    };

    auto dfs_cycle = [&](int cur, int start, auto&& self) -> bool {
        if (visited[cur] == 1) return true;
        if (visited[cur] == 2) return false;
        visited[cur] = 1;

        bool ans = false;
        for (int next : bigraph[cur]) {
            ans |= self(next, start, self);
        }

        visited[cur] = 2;
        return ans;
    };

    int cid = 0;
    for (int v = 1; v <= n; ++v) {
        if (!components[v]) {
            ++cid;
            dfs_comp(v, cid, dfs_comp);
        }
    }
    for (int v = n + 1; v <= 2 * n; ++v) {
        components[v] = components[v - n];
    }

    for (int v = 1; v <= 2 * n; ++v) {
        int cv = components[v];
        if (components_good[cv]) continue;
        components_good[cv] |= dfs_cycle(v, v, dfs_cycle);
    }

    int ans = 0;
    for (int good : components_good) ans += good;
    cout << ans << nn;
}