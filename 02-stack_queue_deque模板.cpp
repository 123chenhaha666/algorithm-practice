// 02-stack_queue_deque模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 02-stack_queue_deque模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // ---------- stack：括号匹配 ----------
    string expr = "(())[]{}";
    stack<char> st;
    bool ok = true;
    for (char c : expr) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty()) { ok = false; break; }
            char top = st.top(); st.pop();
            if (c == ')' && top != '(') { ok = false; break; }
            if (c == ']' && top != '[') { ok = false; break; }
            if (c == '}' && top != '{') { ok = false; break; }
        }
    }
    if (!st.empty()) ok = false;
    cout << expr << " 括号匹配=" << (ok ? "YES" : "NO") << endl;

    // ---------- queue：简单 BFS 层序 ----------
    queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);
    cout << "queue: ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;

    // ---------- deque：双端操作 ----------
    deque<int> d;
    d.push_back(1);
    d.push_front(2);
    d.push_back(3);
    cout << "deque: ";
    for (int x : d) cout << x << " ";
    cout << endl;
    cout << "front=" << d.front() << " back=" << d.back() << endl;
    d.pop_front();
    d.pop_back();
    cout << "after pop front/back: ";
    for (int x : d) cout << x << " ";
    cout << endl;

    return 0;
}
