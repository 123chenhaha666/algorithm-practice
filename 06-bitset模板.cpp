// 06-bitset模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 06-bitset模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    bitset<8> b;
    b.set(1);
    b.set(3);
    b.set(5);
    cout << "b=" << b << " count=" << b.count() << endl;

    b.flip(3);   // 翻掉第 3 位
    cout << "flip(3) 后=" << b << endl;

    b.reset(1);
    cout << "reset(1) 后=" << b << " any=" << b.any() << " none=" << b.none() << endl;

    bitset<8> c;
    c.set(5);
    c.set(7);
    cout << "c=" << c << endl;
    cout << "b & c=" << (b & c) << endl;
    cout << "b | c=" << (b | c) << endl;
    cout << "b << 2=" << (b << 2) << endl;

    // 筛素数：埃氏筛 bitset 版
    const int N = 30;
    bitset<N> isPrime;
    isPrime.set();           // 全 1
    isPrime[0] = isPrime[1] = 0;
    for (int i = 2; i * i < N; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j < N; j += i) isPrime[j] = 0;
        }
    }
    cout << "30 以内素数: ";
    for (int i = 2; i < N; i++) if (isPrime[i]) cout << i << " ";
    cout << endl;

    return 0;
}
