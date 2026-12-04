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

    if (n == 1) {
        cout << 1 << nn << 9;
        return;
    }

    if (n == 2) {
        cout << 1 << nn << 99;
        return;
    }

    string res;
    for (int i = 0; i < n / 2; ++i) res += '9';
    for (int i = 0; i < (n - 1 - n / 2); ++i) res += '0';
    res += "9";

    int ans = 1 + (n == 3);
    cout << ans << nn << res;

    if (n == 3) {
        cout << nn << "999";
    }

//    string chars = "6980";
//    map<char, char> rev;
//    rev['6'] = '9';
//    rev['9'] = '6';
//    rev['8'] = '8';
//    rev['0'] = '0';
//
//    for (int i = 1; i < 10; ++i) {
//        cout << "N IS " << i << nn;
//        double max = 0;
//        vi max_got;
//
//        for (int mask = 0; mask < 1 << (2 * i); ++mask) {
//            string s;
//
//            for (int bit = 0; bit < 2 * i; bit += 2) {
//                int get = ((mask >> bit) & 1) + ((mask >> (bit + 1)) & 1) * 2;
//                s += chars[get];
//            }
//
//            string rev_s;
//            for (int j = s.size() - 1; j >= 0; --j) {
//                rev_s += rev[s[j]];
//            }
//
//            if (s.back() == '0' || s.front() == '0') continue;
//            auto rat = (double)stoi(s) / stoi(rev_s);
//            if (rat < max) continue;
//
//            if (rat == max) max_got.push_back(stoi(s));
//            else {
//                max = rat;
//                max_got = {stoi(s)};
//            }
//
////            cout << s << ' ' << rev_s << ' ' << rat << nn;
//        }
//        cout << "MAX RATIO IS " << max << nn;
//        for (int num : max_got) cout << num << ' ';
//        cout << nn;
//        cout << "============================" << nn;
//    }
}