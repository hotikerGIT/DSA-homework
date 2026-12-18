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

struct Edge {
    int to;
    int diff;

    bool operator<(const Edge& other) const { return diff > other.diff; }
};

void solve() {
    int n, m, s;
    cin >> n >> m >> s;
    vi h(n + 1);
    for (int i = 1; i <= n; ++i) cin >> h[i];

    vector<multiset<Edge>> graph(n + 1), graph_jump(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].emplace(v, h[u] - h[v]);
        graph[v].emplace(u, h[v] - h[u]);

        graph_jump[u].emplace(v, h[u] - h[v]);
        graph_jump[v].emplace(u, h[v] - h[u]);
    }

    vi distance(n + 1, 1e18);

    struct State {
        int v, dist, jump;
    };

    deque<State> q;
    q.emplace_back(s, 0, -1);

    while (!q.empty()) {
        auto state = q.front();
        q.pop_front();

        chmin(distance[state.v], state.dist);
        auto& edges = graph[state.v];

        while (!edges.empty() && edges.begin()->diff >= 0) {
            int next_dist = state.dist + 1;
            int next_jump = 2 * edges.begin()->diff;

            q.emplace_back(edges.begin()->to,
                      next_dist,
                      next_jump);

            edges.erase(edges.begin());
        }

        if (state.jump == -1) continue;

        auto& edges_jump = graph_jump[state.v];

        while (!edges_jump.empty() && -edges_jump.begin()->diff <= state.jump) {
            int next_dist = state.dist;
            int next_jump = -1;

            q.emplace_front(edges_jump.begin()->to,
                      next_dist,
                      next_jump);

            edges_jump.erase(edges_jump.begin());
        }
    }

    for (int i = 1; i <= n; ++i) {
        int d = distance[i];
        cout << (d == 1e18 ? -1 : d) << ' ';
    }
    cout << nn;
}