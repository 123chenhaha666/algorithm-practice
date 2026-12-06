// 08-常用库函数速查模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 08-常用库函数速查模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

// 精确整数次方：循环乘，不用 pow
ll pow_ll(ll a, int b) {
    ll r = 1;
    while (b--) r *= a;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // ---------- 数学 <cmath> ----------
    cout << "pow(2,10)=" << pow(2, 10) << " sqrt(16)=" << sqrt(16) << endl;
    cout << "ceil(3.2)=" << ceil(3.2) << " floor(3.8)=" << floor(3.8)
         << " round(3.5)=" << round(3.5) << endl;

    // 整数绝对值：long long 用 llabs
    ll x = -1234567890123LL;
    cout << "llabs=" << llabs(x) << endl;
    cout << "abs(-5)=" << abs(-5) << " fabs(-3.14)=" << fabs(-3.14) << endl;

    // 整数次方用循环，别用 pow
    cout << "pow_ll(2,10)=" << pow_ll(2, 10) << endl;

    // 开方取整防误差
    ll xn = 1000000000LL;
    ll r = (ll)sqrtl(xn);
    while ((r + 1) * (r + 1) <= xn) r++;
    while (r * r > xn) r--;
    cout << "sqrt(1e9) 取整=" << r << endl;

    // ---------- gcd / lcm ----------
    cout << "__gcd(24,36)=" << __gcd(24, 36) << endl;
    cout << "gcd(24,36)=" << gcd(24LL, 36LL) << " lcm(4,6)=" << lcm(4LL, 6LL) << endl;

    // ---------- max / min / swap ----------
    cout << "max(3,7)=" << max(3, 7) << " min(3,7)=" << min(3, 7) << endl;
    int a1 = 3, b1 = 7;
    swap(a1, b1);
    cout << "swap 后 a1=" << a1 << " b1=" << b1 << endl;

    // ---------- 数字 <-> 字符串 ----------
    string s = to_string(12345);
    cout << "to_string=" << s << " stoi=" << stoi(s) << " stoll=" << stoll("99999999999") << endl;

    // ---------- 初始化 ----------
    int arr[5];
    memset(arr, 0, sizeof(arr));
    fill(arr, arr + 5, 7);
    cout << "fill 后: ";
    for (int i = 0; i < 5; i++) cout << arr[i] << " ";
    cout << endl;

    return 0;
}
