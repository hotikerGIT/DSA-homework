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
    string s;
    cin >> s;

    set<char> vowels = {'a', 'e', 'i', 'o', 'u'};

    int bestLen = 1;
    string bestPattern;
    bestPattern += *min_element(s.begin(), s.end());
    bestPattern += '\0';

    for (char v : vowels) {
        for (char c = 0; c < 26; ++c) {
            char ch = 'a' + c;
            if (vowels.contains(ch)) continue;

            int cnt1 = 0, cnt2 = 0;
            string m1, m2;
            m1 += v; m1 += ch;
            m2 += ch; m2 += v;
            for (char p : s) {
                if (m1[cnt1 % 2] == p) cnt1++;
                if (m2[cnt2 % 2] == p) cnt2++;
            }

            if (cnt1 % 2 == 0) cnt1--;
            if (cnt2 % 2 == 0) cnt2--;

            pair<string, int> cands[2] = {{m1, cnt1}, {m2, cnt2}};
            for (auto& [m, cnt] : cands) {
                if (cnt <= 1) continue;
                if (cnt > bestLen ||
                    (cnt == bestLen && m < bestPattern)) {
                    bestLen = cnt;
                    bestPattern = m;
                }
            }
        }
    }

    string out;
    for (int i = 0; i < bestLen; ++i)
        out += bestPattern[i % 2];
    cout << out << nn;
}