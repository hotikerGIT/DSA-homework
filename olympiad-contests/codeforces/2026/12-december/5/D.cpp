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



#include <vector>
#include <iostream>

bool STOP_ON_FIRST = false;

int solution(const std::vector<int>& array);
int brute_solution(const std::vector<int>& array);

bool check_test(const std::vector<int>& array) {
    auto brute_sol = brute_solution(array);
    auto sol = solution(array);

    if (brute_sol != sol) {
        std::cout << "WRONG ANSWER ON TEST ";
        std::cout << array << std::endl;
        std::cout << "EXPECTED " << brute_sol << "\nGOT " << sol << std::endl;
        return false;
    }

    return true;
}

void verdict(bool is_correct) {
    if (is_correct) {
        std::cout << "TESTS PASSED";
    } else {
        std::cout << "WRONG SOLUTION";
    }
    std::cout << '\n';
}

void check_any(int max_n, int max_k, int start = 0) {
    if (start > max_k) {
        std::cout << "WRONG DATA: start > max_k\n";
        return;
    }

    bool correct = true;

    for (int n = 1; n <= max_n; ++n) {
        if (!correct && STOP_ON_FIRST) break;
        std::vector<int> a(n, start);

        while (true) {
            correct &= check_test(a);
            if (!correct && STOP_ON_FIRST) break;

            int i = n - 1;
            while (i >= 0 && a[i] == max_k) {
                a[i] = start;
                --i;
            }

            if (i < 0) break;
            ++a[i];
        }
    }

    verdict(correct);
}

void check_bound_by_n(int max_n) {
    bool correct = true;

    for (int n = 1; n <= max_n; ++n) {
        if (!correct && STOP_ON_FIRST) break;
        std::vector<int> a(n, 1);

        while (true) {
            correct &= check_test(a);
            if (!correct && STOP_ON_FIRST) break;

            int i = n - 1;
            while (i >= 0 && a[i] == n) {
                a[i] = 1;
                --i;
            }

            if (i < 0) break;
            ++a[i];
        }
    }

    verdict(correct);
}

int solution(const std::vector<int>& array) {
    int n = array.size();
    int total = 0;

    for (int x : array) {
        total |= x;
    }

    if (total == 0) {
        return 0;
    }

    int mn = n;

    for (int bit = 0; bit < 27; bit++) {
        if (total & (1 << bit)) {
            int cnt = 0;

            for (int x : array) {
                if (x & (1 << bit)) {
                    cnt++;
                }
            }

            mn = min(mn, cnt);
        }
    }

    return n - mn - 1;
}
int brute_solution(const std::vector<int>& array) {
    int n = array.size();
    vi index(n);
    iota(all(index), 1);

    int ans = 0;
    vi best_ar(n);
    do {
        for (int i = 0; i < n; ++i) {
            int left = 0;
            int right = 0;

            for (int j = 0; j <= i; ++j) left |= array[index[j] - 1];
            for (int j = i + 1; j < n; ++j) right |= array[index[j] - 1];

            if (left - right > 0) {
                if (ans < n - i - 1) {
                    chmax(ans, n - i - 1);
                    for (int j = 0; j < n; ++j) best_ar[j] = array[index[j] - 1];
                }
                break;
            }
        }
    } while (next_permutation(all(index)));

//    cout << best_ar << nn;
    return ans;
}

void solve() {
    check_any(5, 9, 0);
}