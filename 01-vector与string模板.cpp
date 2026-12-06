// 01-vector与string模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 01-vector与string模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // ---------- vector ----------
    vector<int> a;
    a.push_back(3);
    a.push_back(1);
    a.push_back(2);
    cout << "size=" << a.size() << " back=" << a.back() << endl;

    a.pop_back();
    a.resize(5, 9);  // 补到 5 个，新增填 9
    for (int x : a) cout << x << " ";
    cout << endl;

    vector<vector<int>> g(2, vector<int>(3, 0));  // 2 行 3 列
    g[0][1] = 5;
    cout << "g[0][1]=" << g[0][1] << endl;

    // ---------- string ----------
    string s = "hello";
    s += " world";
    cout << s << " len=" << s.size() << endl;
    cout << "substr(0,5)=" << s.substr(0, 5) << endl;

    size_t p = s.find("world");
    cout << "find world pos=" << p << endl;
    cout << "find missing=" << (s.find("xxx") == string::npos ? "npos" : "found") << endl;

    s[0] = 'H';
    cout << s << endl;

    // 数字转字符串 / 字符串转数字
    string t = to_string(12345);
    cout << t << " stoi=" << stoi(t) << endl;

    return 0;
}
