// 03-priority_queue模板.cpp
// g++ -std=c++17 -O2 -Wall -o out 03-priority_queue模板.cpp
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using ll = long long;

// 小根堆别名
template <class T>
using MinHeap = priority_queue<T, vector<T>, greater<T>>;

struct Node {
    int val;
    int id;
};

// 小根堆比较器：val 小的在堆顶
struct CmpMin {
    bool operator()(const Node &a, const Node &b) const {
        return a.val > b.val;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // 默认大根堆：堆顶是最大值
    priority_queue<int> big;
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6}) big.push(x);
    cout << "大根堆依次弹出: ";
    while (!big.empty()) {
        cout << big.top() << " ";
        big.pop();
    }
    cout << endl;

    // 小根堆：堆顶是最小值
    MinHeap<int> small;
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6}) small.push(x);
    cout << "小根堆依次弹出: ";
    while (!small.empty()) {
        cout << small.top() << " ";
        small.pop();
    }
    cout << endl;

    // Top-K：求前 3 大，用小根堆只留 3 个
    vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    MinHeap<int> topk;
    int k = 3;
    for (int x : v) {
        topk.push(x);
        if ((int)topk.size() > k) topk.pop();
    }
    cout << "前" << k << "大(小根堆内): ";
    while (!topk.empty()) {
        cout << topk.top() << " ";
        topk.pop();
    }
    cout << endl;

    // 自定义结构体小根堆
    priority_queue<Node, vector<Node>, CmpMin> pq;
    pq.push({10, 1});
    pq.push({2, 2});
    pq.push({7, 3});
    cout << "结构体小根堆依次弹出(val,id): ";
    while (!pq.empty()) {
        Node t = pq.top();
        cout << "(" << t.val << "," << t.id << ") ";
        pq.pop();
    }
    cout << endl;

    return 0;
}
