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

int gen(int x, int y, const string& s) {
    int ans = x + y;
    for (int i = 0; i < s.size(); ++i) {
        if (x + y <= 0) break;

        if (s[i] == '-') {
            if (y >= 2) {
                y--;
                x++;
            } else {
                if (x > 0) x--;
                else if (y > 0) {
                    y--;
                    x++;
                }
                else break;
            }
        } else {
            if (y > 0) y++;
            else {
                y++;
                x--;
            }
        }

        chmax(ans, x + y);
    }
    cout << ans << nn;
    return ans;
}

void determine_string(int n) {
    for (int t = 1; t < 50; ++t) {
        for (int mask = 0; mask < 1 << t; ++mask) {
            string s;
            for (int i = 0; i < t; ++i) {
                s += (mask >> i) & 1 ? '-' : '+';
            }

            set<int> diff;

            for (int x = 0; x < n; ++x) {
//                cout << "GENERATOR ON " << x << " " << y << " " << s << nn;
                diff.insert(gen(x, n - x, s));
            }

            if (diff.size() == n) {
                cout << "GOOD STRING FOR " << n << " IS " << s << nn;
                return;
            }
        }
    }
}

void out_ans(int n) {
    string payload;
    for (int i = 0; i < n - 1; ++i) {
        payload += '-';
    }

    for (int i = 0; i < n - 1; ++i) {
        payload += '+';
    }

    for (int x = 0; x < n; ++x) {
        cout << x << ' ' << n - x << ' ';
        gen(x, n - x, payload);
    }
}

void solve() {
    int n;
    cin >> n;

    string payload;
    if (n == 1) payload = '+';
    else {
        for (int i = 0; i < n - 1; ++i) {
            payload += '-';
        }

        for (int i = 0; i < n - 1; ++i) {
            payload += '+';
        }
    }

    cout << payload << endl;

    int ans;
    cin >> ans;

    cout << ans + 1 << endl;
}