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
    int n, m, t;
    cin >> n >> m >> t;
    vi a(n), b(n), c(m);
    cin >> a >> b >> c;

    vpii prog(n);
    for (int i = 0; i < n; ++i) {
        prog[i] = {a[i], b[i]};
    }

    ranges::sort(prog.begin(), prog.end(), [&](pii p, pii q) {
        int diff_p = p.second - p.first;
        int diff_q = q.second - q.first;

        if (diff_p == diff_q) return p.first < q.first;

        if (diff_p * diff_q <= 0) {
            return diff_p > diff_q;
        }

        return p.first < q.first;
    });

    int p = 0;
    for (; p < prog.size() && prog[p].second - prog[p].first >= 0; ++p) {
        if (t >= prog[p].first) {
            t += prog[p].second - prog[p].first;
        } else break;
    }

    int sum_c = 0;
    for (int num : c) sum_c += num;

    if (t < sum_c) {
        cout << "EPIC FAIL";
        return;
    }

    int diff_sum = 0;
    for (int i = p; i < n; ++i) {
        diff_sum += prog[i].first - prog[i].second;
    }

    if (t < diff_sum + sum_c) {
        cout << "SCHOOL";
        return;
    }

    vpii left(prog.begin() + p, prog.end());
    ranges::sort(all(left), [&](pii x, pii y) {
        return x.second > y.second;
    });

    for (auto & i : left) {
        if (t < i.first) {
            cout << "SCHOOL";
            return;
        }
        t += i.second - i.first;
    }

    cout << "SUPER";
}