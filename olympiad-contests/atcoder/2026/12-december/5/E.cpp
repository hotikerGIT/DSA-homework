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
constexpr int MOD = 998244353;

static void solve();

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    // cin >> T;
    while (T--) solve();
}
// clang-format on

#include <vector>
#include <cassert>
#include <algorithm>

template <long long MOD>
class Math {
public:
    explicit Math(int N) : N_(N) {
        fact_.resize(N_ + 1);
        invfact_.resize(N_ + 1);

        fact_[0] = 1;
        for (int i = 1; i <= N_; ++i) fact_[i] = fact_[i - 1] * i % MOD;

        invfact_[N_] = pow_mod(fact_[N_], MOD - 2);
        for (int i = N_; i >= 1; --i) invfact_[i - 1] = invfact_[i] * i % MOD;
    }

    static long long pow_mod(long long base, long long exp) {
        base %= MOD;
        if (base < 0) base += MOD;
        long long res = 1;

        while (exp > 0) {
            if (exp & 1) res = res * base % MOD;
            base = base * base % MOD;
            exp >>= 1;
        }

        return res;
    }

    static long long inv_mod(long long num) {
        assert(num % MOD != 0);
        return pow_mod(num, MOD - 2);
    }

    long long C(int n, int k) const {
        if (k < 0 || k > n || n > N_) return 0;
        return fact_[n] * invfact_[k] % MOD * invfact_[n - k] % MOD;
    }

    long long C_big(long long n, long long k) const {
        if (k < 0 || k > n) return 0;

        long long m = std::min(k, n - k);
        if (m > N_) return -1;

        long long n0 = n % MOD;
        if (n0 < m) return 0;

        long long num = 1;
        for (long long i = 0; i < m; ++i)
            num = num * ((n0 - i) % MOD) % MOD;

        return num * invfact_[(int)m] % MOD;
    }

private:
    int N_;
    std::vector<long long> fact_, invfact_;
};

void solve() {
    int a, b, k;
    cin >> a >> b >> k;

    vi rem_a, rem_b;
    set<int> rems_a, rems_b;

    rem_a.push_back(9 % a);
    rems_a.insert(rem_a.back());

    rem_b.push_back(9 % b);
    rems_b.insert(rem_b.back());

    while (true) {
        int ra = ((rem_a.back() + 1) * 10 - 1 + a) % a;
        if (rems_a.contains(ra)) break;
        rems_a.insert(ra);
        rem_a.push_back(ra);
    }

    while (true) {
        int rb = ((rem_b.back() + 1) * 10 - 1 + b) % b;
        if (rems_b.contains(rb)) break;
        rems_b.insert(rb);
        rem_b.push_back(rb);
    }

    int good_a = -1, bad_b = -1;
    for (int i = 0; i < rems_a.size(); ++i) if (rem_a[i] == 0) good_a = i + 1;
    for (int i = 0; i < rems_b.size(); ++i) if (rem_b[i] == 0) bad_b = i + 1;

    if (good_a == -1) {
        cout << -1;
        return;
    }

    int rots = 0;

    if (bad_b != -1) {
        int match = bad_b / gcd(good_a, bad_b);

        if (match == 1) {
            cout << -1 << nn;
            return;
        }

        rots = (k - 1) / (match - 1);
    }

    int pw = (k + rots) * good_a;

    cout << (Math<MOD>::pow_mod(10, pw) + MOD - 1) % MOD << nn;
}