// 05-常用算法模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 05-常用算法模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // ---------- sort / stable_sort / nth_element ----------
    vector<int> a = {5, 2, 9, 1, 5, 6, 3, 8};
    sort(a.begin(), a.end());
    cout << "升序: ";
    for (int x : a) cout << x << " ";
    cout << endl;

    sort(a.begin(), a.end(), greater<int>());
    cout << "降序: ";
    for (int x : a) cout << x << " ";
    cout << endl;

    vector<int> b = {5, 2, 9, 1, 5, 6, 3, 8};
    nth_element(b.begin(), b.begin() + 2, b.end());  // 第 3 小（下标 2）归位
    cout << "第3小=" << b[2] << endl;

    // ---------- 二分 ----------
    vector<int> c = {1, 2, 2, 2, 3, 5, 7, 9};
    auto lo = lower_bound(c.begin(), c.end(), 2);  // 第一个 >=2
    auto hi = upper_bound(c.begin(), c.end(), 2);  // 第一个 >2
    cout << "2 出现次数=" << (hi - lo) << endl;
    cout << "binary_search(5)=" << binary_search(c.begin(), c.end(), 5) << endl;

    // ---------- unique 去重 ----------
    vector<int> d = {1, 1, 2, 3, 3, 3, 4, 4};
    d.erase(unique(d.begin(), d.end()), d.end());
    cout << "去重: ";
    for (int x : d) cout << x << " ";
    cout << endl;

    // ---------- reverse / find / count / accumulate ----------
    reverse(d.begin(), d.end());
    cout << "反转: ";
    for (int x : d) cout << x << " ";
    cout << endl;

    cout << "find(3) 下标=" << (find(d.begin(), d.end(), 3) - d.begin()) << endl;
    cout << "count(4)=" << count(d.begin(), d.end(), 4) << endl;
    ll sum = accumulate(d.begin(), d.end(), 0LL);
    cout << "sum=" << sum << endl;

    // ---------- next_permutation 全排列 ----------
    vector<int> p = {1, 2, 3};
    sort(p.begin(), p.end());
    cout << "全排列: ";
    do {
        cout << "(" << p[0] << p[1] << p[2] << ") ";
    } while (next_permutation(p.begin(), p.end()));
    cout << endl;

    // ---------- gcd ----------
    cout << "__gcd(24,36)=" << __gcd(24, 36) << endl;
    cout << "gcd(24,36)=" << gcd(24LL, 36LL) << " lcm(4,6)=" << lcm(4LL, 6LL) << endl;

    return 0;
}
