// 04-set_map模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 04-set_map模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // ---------- set：去重 + 有序 ----------
    set<int> s;
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6, 5, 3}) s.insert(x);
    cout << "set 升序: ";
    for (int x : s) cout << x << " ";
    cout << endl;
    cout << "count(5)=" << s.count(5) << endl;

    // 成员 lower_bound：第一个 >= x
    auto it = s.lower_bound(4);
    cout << "lower_bound(4)=" << *it << endl;
    auto it2 = s.upper_bound(4);
    cout << "upper_bound(4)=" << *it2 << endl;

    // ---------- multiset：允许重复，erase 只删一个 ----------
    multiset<int> ms;
    for (int x : {2, 2, 2, 3, 3}) ms.insert(x);
    cout << "multiset size=" << ms.size() << " count(2)=" << ms.count(2) << endl;
    ms.erase(ms.find(2));  // 只删一个 2
    cout << "删一个后 count(2)=" << ms.count(2) << endl;

    // ---------- map：计数 ----------
    map<char, int> cnt;
    string word = "banana";
    for (char c : word) cnt[c]++;
    cout << "map 计数: ";
    for (auto &[k, v] : cnt) cout << k << ":" << v << " ";
    cout << endl;

    // 查询存在性用 find，别用 []（会建零值）
    if (cnt.find('z') != cnt.end()) cout << "z 存在" << endl;
    else cout << "z 不存在（未建零值）" << endl;

    // ---------- unordered_map：平均 O(1) ----------
    unordered_map<int, int> uc;
    for (int x : {1, 2, 1, 3, 2, 1}) uc[x]++;
    cout << "unordered_map count(1)=" << uc[1] << endl;

    return 0;
}
