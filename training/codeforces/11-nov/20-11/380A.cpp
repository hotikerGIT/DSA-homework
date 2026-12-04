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

struct State {
    int start, end;
    int pref_end;
    int times;
};

void solve() {
    int m;
    cin >> m;

    vi first;
    first.reserve(1e5);

    map<int, int> type1;
    map<int, State> type2;
    int cur_size = 0;

    for (int i = 0; i < m; ++i) {
        int type;
        cin >> type;

        if (type == 1) {
            int x;
            cin >> x;

            type1[cur_size] = x;
            if (first.size() < 1e5) first.push_back(x);
            cur_size++;

        } else {
            int l, c;
            cin >> l >> c;

            type2[cur_size] = State(cur_size,
                                    cur_size + l * c - 1,
                                    l,
                                    c);
            cur_size += l * c;

            while (first.size() < 1e5 && c > 0) {
                for (int i = 0; i < l; ++i) {
                    first.push_back(first[i]);
                }
                c--;
            }
        }
    }

    int n;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        int a;
        cin >> a;
        a--;

        while (!type1.empty() && type1.begin()->first < a) type1.erase(type1.begin());
        while (!type2.empty() && type2.begin()->second.end < a) type2.erase(type2.begin());

        if (!type1.empty() && type1.begin()->first == a) {
            cout << type1.begin()->second << ' ';
            continue;
        }

        auto& state = type2.begin()->second;
        int dif = a - state.start;
        cout << first[dif % state.pref_end] << ' ';
    }
}