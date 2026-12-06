// 07-pair_tuple_array模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 07-pair_tuple_array模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

struct P {
    int x, y;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // ---------- pair：默认先 first 后 second ----------
    vector<pair<int, int>> v;
    v.push_back({3, 1});
    v.push_back({1, 5});
    v.push_back({3, 2});
    sort(v.begin(), v.end());
    cout << "pair 默认排序: ";
    for (auto [x, y] : v) cout << "(" << x << "," << y << ") ";
    cout << endl;

    // 自定义：x 升序，x 相同 y 降序
    sort(v.begin(), v.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second > b.second;
    });
    cout << "自定义排序: ";
    for (auto [x, y] : v) cout << "(" << x << "," << y << ") ";
    cout << endl;

    // ---------- tuple ----------
    tuple<int, int, string> t = {1, 2, "abc"};
    cout << "tuple: " << get<0>(t) << " " << get<1>(t) << " " << get<2>(t) << endl;

    // ---------- array：定长 ----------
    array<int, 5> a = {5, 3, 1, 4, 2};
    sort(a.begin(), a.end());
    cout << "array: ";
    for (int x : a) cout << x << " ";
    cout << endl;
    a.fill(0);
    cout << "fill 后: ";
    for (int x : a) cout << x << " ";
    cout << endl;

    return 0;
}
