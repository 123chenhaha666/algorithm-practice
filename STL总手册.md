# C++ STL 完整手册（竞赛向）

算法竞赛常用 STL 容器、算法、比较器与标准库数学/工具函数的速查手册。每个组件给：一句话作用、头文件、声明写法、常用成员函数（带签名）、时间复杂度、可直接抄的示例、竞赛坑点。配套可运行代码见同目录 `01-vector与string模板.cpp` 等文件，全部 `g++ -std=c++17` 编译通过。

> 竞赛统一开头（万能模板）：
>
> ```cpp
> #include <bits/stdc++.h>
> using namespace std;
> #define endl '\n'
> using ll = long long;
>
> int main() {
>     ios::sync_with_stdio(false);
>     cin.tie(0);
>     // 代码
>     return 0;
> }
> ```
>
> `bits/stdc++.h` 是 GCC 万能头，一次包含所有标准库头文件，竞赛直接用。

---

## 0. 容器选型总表

| 容器 | 头文件 | 有序？ | 重复？ | 随机访问 | 插入/查找 | 典型用途 |
| --- | --- | --- | --- | --- | --- | --- |
| `vector<T>` | `<vector>` | 否 | 允许 | O(1) 下标 | 尾插 O(1) 均摊，查 O(n) | 万能动态数组、存数据、排序 |
| `string` | `<string>` | 否 | 允许 | O(1) | 同上 | 字符串处理 |
| `deque<T>` | `<deque>` | 否 | 允许 | O(1) | 首尾插删 O(1) | 双端队列、单调队列底层 |
| `array<T,N>` | `<array>` | 否 | 允许 | O(1) | 定长，栈上 | 长度固定的小数组 |
| `stack<T>` | `<stack>` | — | 允许 | 不可 | push/pop/top O(1) | 括号匹配、单调栈、表达式 |
| `queue<T>` | `<queue>` | — | 允许 | 不可 | push/pop/front O(1) | BFS、先进先出 |
| `priority_queue<T>` | `<queue>` | 堆 | 允许 | 不可 | push/pop O(log n) | 大/小根堆、Dijkstra、合并果子 |
| `set<T>` | `<set>` | 升序 | 去重 | 不可 | 增删查 O(log n) | 去重、维护有序集合 |
| `multiset<T>` | `<set>` | 升序 | 允许 | 不可 | 增删查 O(log n) | 可重复的有序集合 |
| `map<K,V>` | `<map>` | 按 key 升序 | key 唯一 | 不可 | 增删查 O(log n) | 计数、映射、坐标压缩 |
| `multimap<K,V>` | `<map>` | 按 key 升序 | key 重复 | 不可 | 增删查 O(log n) | 一个 key 多个值 |
| `unordered_set<T>` | `<unordered_set>` | 否 | 去重 | 不可 | 平均 O(1)，最坏 O(n) | 快速去重、判存在 |
| `unordered_map<K,V>` | `<unordered_map>` | 否 | key 唯一 | 不可 | 平均 O(1)，最坏 O(n) | 快速计数、哈希映射 |
| `bitset<N>` | `<bitset>` | — | — | O(1) | 整块位运算 | 布尔数组、筛素数、状态压缩 |
| `pair<T1,T2>` | `<utility>` | 字典序 | — | — | — | 二元组、排序键 |

复杂度里的 `n` 是当前元素个数。

---

## 1. 顺序容器

### 1.1 vector —— 动态数组

**作用**：长度自动增长的数组，下标访问和普通数组一样快，是竞赛里用得最多的容器。

**头文件**：`<vector>`（万能头已含）。

**声明**：

```cpp
vector<int> a;                 // 空
vector<int> a(n);              // n 个 0
vector<int> a(n, 5);           // n 个 5
vector<int> a = {1, 2, 3};     // 列表初始化
vector<int> b(a);              // 拷贝
vector<vector<int>> g(n, vector<int>(m));  // n 行 m 列二维，全 0
```

**常用成员（签名 / 复杂度）**：

| 写法 | 作用 | 复杂度 |
| --- | --- | --- |
| `a.push_back(x)` | 末尾追加 | O(1) 均摊 |
| `a.pop_back()` | 删除末尾 | O(1) |
| `a[i]` | 按下标访问（不查越界） | O(1) |
| `a.at(i)` | 按下标访问（越界抛异常） | O(1) |
| `a.front()` / `a.back()` | 首/尾元素 | O(1) |
| `a.size()` | 元素个数（返回无符号） | O(1) |
| `a.empty()` | 是否为空 | O(1) |
| `a.clear()` | 清空 | O(n) |
| `a.resize(n)` | 改长度，新增补 0 | O(n) |
| `a.resize(n, v)` | 改长度，新增补 v | O(n) |
| `a.reserve(n)` | 预留容量，不改 size | O(n) |
| `a.insert(it, x)` | 在迭代器处插入 | O(n) |
| `a.erase(it)` / `a.erase(l, r)` | 删一个 / 删区间 | O(n) |

**遍历**：

```cpp
for (int i = 0; i < (int)a.size(); i++) cout << a[i];   // 下标
for (int x : a) cout << x;                              // 范围 for
for (auto it = a.begin(); it != a.end(); it++) cout << *it;
```

**坑点**：

- `size()` 返回 `size_t`（无符号），做减法或和负数比较前先 `(int)a.size()`，否则 `a.size() - 1` 在空容器下会爆成超大正数。
- `reserve` 只预留容量、不改长度；要改长度用 `resize`。
- 频繁 `push_back` 会自动扩容，均摊 O(1)；已知长度时直接构造 `vector<int> a(n)` 比逐个 push 快。
- 中间插入/删除是 O(n)，别拿 vector 当链表用。

### 1.2 string —— 字符串

**作用**：自带长度、可拼接、可切片的字符数组，比 char 数组省心。

**头文件**：`<string>`。

**声明**：

```cpp
string s;
string s = "abc";
string s(n, 'a');        // n 个 'a'
string s2(s, pos, len); // 从 s 的 pos 开始取 len 个字符
```

**常用成员（签名 / 复杂度）**：

| 写法 | 作用 | 复杂度 |
| --- | --- | --- |
| `s[i]` | 取第 i 个字符 | O(1) |
| `s.size()` / `s.length()` | 长度 | O(1) |
| `s += t` / `s + t` | 拼接 | O(长度) |
| `s.substr(pos, len)` | 从 pos 取 len 个；省略 len 取到末尾 | O(len) |
| `s.find(t)` | 找子串，返回首位置；找不到返回 `string::npos` | O(nm) |
| `s.rfind(t)` | 从右找 | O(nm) |
| `s.insert(pos, t)` | 在 pos 插入 | O(n) |
| `s.erase(pos, len)` | 从 pos 删 len 个 | O(n) |
| `s.replace(pos, len, t)` | 替换 | O(n) |
| `s.push_back(c)` / `s.pop_back()` | 尾加/尾删字符 | O(1) |
| `s.back()` / `s.front()` | 首尾字符 | O(1) |
| `s.c_str()` | 转 const char*（printf 用） | O(1) |
| `getline(cin, s)` | 读一整行（含空格） | O(n) |

**坑点**：

- `cin >> s` 遇到空格/换行就停；读整行用 `getline`，且前面用过 `cin >>` 时要先吃掉残留换行。
- `find` 找不到返回 `string::npos`（一个很大的无符号数），判断要写 `if (s.find(t) == string::npos)`，不要直接 `if (!s.find(t))`。
- `substr` 第二个参数是长度不是结束下标。
- 字符大小写转换用 `<cctype>` 的 `toupper(c)` / `tolower(c)`，别自己写 `c - 'a' + 'A'`（也对，但函数更稳）。

### 1.3 deque —— 双端队列

**作用**：头尾都能 O(1) 增删，还能按下标随机访问，是 stack/queue 的默认底层。

**头文件**：`<deque>`。

```cpp
deque<int> d;
d.push_back(1);   // 尾加
d.push_front(2);  // 头加
d.pop_back();     // 尾删
d.pop_front();    // 头删
d.front(); d.back();
d[i];             // O(1) 随机访问
```

**坑点**：中间插入删除仍是 O(n)；迭代器随机访问能力不如 vector，存普通数据优先 vector。单调队列、滑动窗口最大值用 deque。

### 1.4 array —— 定长数组

**作用**：长度在编译期写死的数组，在栈上分配，比 vector 轻，支持 STL 算法。

```cpp
array<int, 5> a = {1, 2, 3, 4, 5};
a.fill(0);        // 全部填 0
a[i]; a.size();   // size 是编译期常量
sort(a.begin(), a.end());
```

**坑点**：长度必须是编译期常量（`array<int, n>` 的 n 不能是运行时变量）；长度不定就用 vector。

### 1.5 list —— 双向链表（简要）

竞赛几乎不用：`push_front/push_back` O(1)，但迭代器只能 `++/--`，不能 `+i`、不能随机访问，查找 O(n)。需要链表时优先用 vector 或 deque，知道有它即可。

---

## 2. 容器适配器

### 2.1 stack —— 栈（后进先出 LIFO）

**作用**：只在一头进出，括号匹配、单调栈、表达式求值、撤销操作。

**头文件**：`<stack>`。

```cpp
stack<int> st;
st.push(1);    // 入栈
st.pop();      // 出栈（删栈顶，无返回值）
st.top();      // 看栈顶
st.empty();    // 判空
st.size();
```

**复杂度**：push / pop / top 全 O(1)。

**坑点**：

- `pop()` 只删不取，要先 `top()` 再 `pop()`。
- 没有迭代器，不能遍历、不能按下标访问。
- 用之前先 `empty()` 判断，空栈取 `top()` 是未定义行为。

### 2.2 queue —— 队列（先进先出 FIFO）

**作用**：BFS 层序遍历、任务排队。

**头文件**：`<queue>`。

```cpp
queue<int> q;
q.push(1);    // 队尾入
q.pop();      // 队头出（无返回值）
q.front();    // 队头
q.back();     // 队尾
q.empty(); q.size();
```

**复杂度**：全 O(1)。

**坑点**：同样 `pop()` 无返回值；不能遍历；空队列取 front/back 未定义。

### 2.3 priority_queue —— 优先队列（堆）

**作用**：每次取出最大（或最小）的元素，O(log n) 插入、删除。Dijkstra、合并果子、Top-K、任务调度。

**头文件**：`<queue>`。

**声明（三种）**：

```cpp
// 1. 默认大根堆：top() 是最大值（底层 less<int>）
priority_queue<int> pq;

// 2. 小根堆：top() 是最小值（三个模板参数都要写）
priority_queue<int, vector<int>, greater<int>> pq;

// 3. 自定义比较器（见第 9 章）
priority_queue<T, vector<T>, Cmp> pq;
```

**常用成员**：

| 写法 | 作用 | 复杂度 |
| --- | --- | --- |
| `pq.push(x)` | 入堆 | O(log n) |
| `pq.pop()` | 删堆顶 | O(log n) |
| `pq.top()` | 看堆顶 | O(1) |
| `pq.empty()` / `pq.size()` | 判空 / 大小 | O(1) |

**坑点（高频）**：

- **默认是大根堆**！想要最小值必须写 `greater<int>`，别和 sort 默认升序搞混。
- 只能看堆顶 `top()`，其他元素读不到、改不了，也不能 `pq[i]` 访问。
- `pop()` 无返回值。
- 小根堆简写别名（可放万能模板里）：
  ```cpp
  template <class T>
  using MinHeap = priority_queue<T, vector<T>, greater<T>>;
  MinHeap<int> pq;
  ```
- `pair` 进堆：先比 first，first 相同比 second，大根堆默认。
- Top-K：求前 k 大用小根堆只留 k 个，超出就 pop 最小的。

---

## 3. 关联容器（红黑树 / 哈希表）

### 3.1 set / multiset —— 有序集合

**作用**：自动排序、去重（set）或允许重复（multiset），增删查都是 O(log n)。

**头文件**：`<set>`。

```cpp
set<int> s;
s.insert(3);                 // 插入，已存在则忽略
s.erase(3);                  // 删 3（set 里只有一个）
s.count(3);                  // 存在返回 1，否则 0（O(log n)）
s.find(3);                   // 返回迭代器，找不到是 s.end()
s.lower_bound(3);            // 第一个 >= 3 的迭代器
s.upper_bound(3);            // 第一个 > 3 的迭代器
s.begin();                   // 最小元素
s.rbegin();                  // 最大元素（反向迭代器）
s.empty(); s.size();

multiset<int> ms;            // 允许重复，接口同上
```

**复杂度**：insert / erase / find / count / lower_bound 全 O(log n)。

**坑点（高频）**：

- **multiset 的 `erase(x)` 会删掉所有等于 x 的元素**！只想删一个要写 `ms.erase(ms.find(x))`。
- set 的迭代器是只读的，不能改 `*it`；要改值先 erase 再 insert。
- set 没有下标，迭代器不能相减求位置（`it - s.begin()` 非法）。
- **在 set/map 上要用成员函数 `s.lower_bound(x)`，不要用全局 `lower_bound(s.begin(), s.end(), x)`**：全局版本在红黑树上是 O(n)，成员版本才是 O(log n)。
- `count` 在 set 上等价于"是否存在"；在 multiset 上返回重复个数。

### 3.2 map / multimap —— 有序键值对

**作用**：key 有序的字典，计数、映射、坐标压缩、离散化。

**头文件**：`<map>`。

```cpp
map<string, int> mp;
mp["apple"] = 3;             // 赋值（不存在会自动建一个）
mp["apple"]++;               // 计数：mp[s]++
mp.find("apple");            // 找 key，找不到是 mp.end()
mp.erase("apple");           // 删 key
mp.count("apple");           // 是否存在
for (auto &[k, v] : mp)      // C++17 结构化绑定遍历
    cout << k << " " << v;
// 老写法：
for (auto it = mp.begin(); it != mp.end(); it++)
    cout << it->first << " " << it->second;
```

**复杂度**：`[]` / find / insert / erase 全 O(log n)。

**坑点（高频）**：

- **`mp[key]` 若 key 不存在会自动插入一个零值（0 / 空串）**，光查询就用 `mp.find(key) != mp.end()`，别用 `mp[key]` 探存在，否则 map 里会堆一堆无用零值。
- map 按 key 升序遍历；multimap 一个 key 可存多个值，没有 `[]`。
- 遍历取键值：`it->first` 是 key，`it->second` 是 value。

### 3.3 unordered_set / unordered_map —— 哈希表

**作用**：平均 O(1) 的去重 / 计数，不要求有序时比 map 快。

**头文件**：`<unordered_set>` / `<unordered_map>`。

```cpp
unordered_map<int, int> cnt;
cnt[x]++;                    // 计数
cnt.count(x);                // 是否存在
cnt.find(x);
unordered_set<int> vis;      // 判重
```

**复杂度**：平均 O(1)，最坏 O(n)。

**坑点（高频）**：

- **最坏 O(n) 可能被针对性数据卡（哈希碰撞 hack，Codeforces 常见）**。比赛被卡 TLE 时换回 `map`/`set` 往往就过；或加自定义随机哈希。
- 无序，不能用 lower_bound，也不能指望遍历有序。
- 自定义类型做 key 需要自己写哈希，竞赛一般用基本类型。

---

## 4. bitset —— 位集

**作用**：固定 N 位的布尔数组，整块位运算，省空间、跑得快，常用于筛素数、状态压缩、集合交并。

**头文件**：`<bitset>`。

```cpp
bitset<100> b;          // 100 位，全 0；N 必须是编译期常量
b.set(3);               // 第 3 位置 1
b.reset(3);            // 第 3 位清 0
b.flip(3);             // 翻转第 3 位
b.test(3);             // 读第 3 位（越界抛异常）
b[3];                  // 读/写第 3 位（不查边界）
b.count();             // 1 的个数
b.any();               // 是否有 1
b.none();              // 是否全 0
b.all();               // 是否全 1
b.to_string();         // 转字符串（左端是高位）
b.to_ullong();         // 转 unsigned long long
bitset<100> c;
b & c; b | c; b ^ c;   // 整块与/或/异或（位数必须相同）
b << 2; b >> 2;        // 移位，越界位丢弃
```

**坑点**：

- N 写在模板里，必须是编译期常量，不能是运行时 n。
- `[]` 不查越界，`test` 查；`to_string` 最左边是最高位，第 0 位在最右。
- 位数超过 `unsigned long long` 时不能用 `to_ullong`。

---

## 5. pair / tuple

### 5.1 pair —— 二元组

**作用**：把两个值绑一起，排序、做 map 的键、传坐标。

**头文件**：`<utility>`（万能头已含）。

```cpp
pair<int, int> p;
p = {1, 2};
p = make_pair(1, 2);
p.first; p.second;

vector<pair<int, int>> v;
v.push_back({3, 1});
sort(v.begin(), v.end());   // 先按 first 升序，相同再按 second
```

**坑点**：默认字典序比较；想按第二关键字排序要写自定义比较器。

### 5.2 tuple —— 多元组（简要）

```cpp
tuple<int, int, string> t = {1, 2, "abc"};
get<0>(t); get<1>(t);       // 按下标取，下标写死
```

竞赛里三元以上的组合一般直接用结构体，tuple 知道有即可。

---

## 6. 迭代器与范围 for

- `begin()` 指向第一个，`end()` 指向最后一个的后面，所有 STL 算法区间都是左闭右开 `[begin, end)`。
- 范围 for：`for (int x : a)` 只读；要改写 `for (int &x : a)`。
- 反向遍历：`for (auto it = s.rbegin(); it != s.rend(); it++)`。
- 迭代器类型用 `auto` 省事：`auto it = a.begin();`。

---

## 7. 常用算法（`<algorithm>` / `<numeric>`）

> 全部作用在左闭右开区间 `[begin, end)` 上。

### 7.1 排序类

| 函数 | 作用 | 复杂度 |
| --- | --- | --- |
| `sort(begin, end[, cmp])` | 排序，默认升序 | O(n log n) |
| `stable_sort(begin, end[, cmp])` | 稳定排序（相等元素保持原序） | O(n log n) |
| `partial_sort(begin, begin+k, end)` | 只把前 k 小排好 | O(n log k) |
| `nth_element(begin, begin+k, end)` | 让 `a[k]` 落在第 k+1 小的位置，左右分区 | 平均 O(n) |

```cpp
sort(a.begin(), a.end());                 // 升序
sort(a.begin(), a.end(), greater<int>()); // 降序
sort(a.begin(), a.end(), [](int x, int y) { return x > y; }); // lambda 降序

// 第 k 小：nth_element 后 a[k-1] 就是第 k 小，平均 O(n)
nth_element(a.begin(), a.begin() + k, a.end());
```

### 7.2 二分查找（必须先有序）

| 函数 | 作用 | 复杂度 |
| --- | --- | --- |
| `lower_bound(begin, end, x)` | 第一个 `>= x` 的迭代器 | O(log n) |
| `upper_bound(begin, end, x)` | 第一个 `> x` 的迭代器 | O(log n) |
| `binary_search(begin, end, x)` | 是否存在，返回 bool | O(log n) |
| `equal_range(begin, end, x)` | 返回 `{lower, upper}` 一对迭代器 | O(log n) |

```cpp
sort(a.begin(), a.end());
auto it = lower_bound(a.begin(), a.end(), x);
if (it != a.end() && *it == x) {
    int pos = it - a.begin();   // 下标
}
int cnt = upper_bound(a.begin(), a.end(), x) - lower_bound(a.begin(), a.end(), x); // x 出现次数
```

**坑点**：

- 区间必须先 sort，否则结果无意义。
- 返回的是迭代器，减 `begin()` 才得到下标；找不到返回 `end()`。
- set/map 上用成员版本 `s.lower_bound(x)`（见 3.1）。

### 7.3 其他高频算法

| 函数 | 作用 | 复杂度 |
| --- | --- | --- |
| `unique(begin, end)` | 去相邻重复，返回逻辑尾迭代器 | O(n) |
| `reverse(begin, end)` | 反转 | O(n) |
| `find(begin, end, x)` | 找第一个 x，返回迭代器 | O(n) |
| `count(begin, end, x)` | 数 x 出现次数 | O(n) |
| `accumulate(begin, end, 0)` | 求和，初始值类型决定结果类型 | O(n) |
| `fill(begin, end, v)` | 全部填 v | O(n) |
| `max_element` / `min_element` | 最大/最小元素迭代器 | O(n) |
| `max(a, b)` / `min(a, b)` | 两值比较 | O(1) |
| `swap(a, b)` | 交换 | O(1) |
| `next_permutation(begin, end)` | 下一个字典序排列，返回 bool | O(n) |
| `prev_permutation(begin, end)` | 上一个字典序排列 | O(n) |

```cpp
// 去重固定三步：先 sort，再 unique，最后 erase
sort(a.begin(), a.end());
a.erase(unique(a.begin(), a.end()), a.end());

// 求和：初始值写 0LL 防溢出
ll sum = accumulate(a.begin(), a.end(), 0LL);

// 全排列：必须先 sort 成最小字典序，循环直到返回 false
sort(a.begin(), a.end());
do { /* 用 a */ } while (next_permutation(a.begin(), a.end()));
```

**坑点**：

- `unique` 只去相邻重复，必须先 sort；它不缩短容器，要配 `erase`。
- `accumulate` 第三个参数是初始值，写 `0` 按 int 算会溢出，求和写 `0LL`。
- `next_permutation` 从当前排列往后走，初始要 sort，否则漏排列。

---

## 8. 比较器与仿函数

### 8.1 内置比较器

```cpp
sort(a.begin(), a.end(), less<int>());     // 升序（默认）
sort(a.begin(), a.end(), greater<int>());  // 降序
priority_queue<int, vector<int>, greater<int>> pq;  // 小根堆
```

### 8.2 结构体排序（三种写法）

```cpp
struct P {
    int x, y;
};

// 写法一：lambda（最常用）
sort(v.begin(), v.end(), [](const P &a, const P &b) {
    if (a.x != b.x) return a.x < b.x;   // 先按 x 升序
    return a.y > b.y;                    // x 相同按 y 降序
});

// 写法二：重载 operator<（sort 默认用它）
struct P {
    int x, y;
    bool operator<(const P &o) const {
        if (x != o.x) return x < o.x;
        return y > o.y;
    }
};
sort(v.begin(), v.end());

// 写法三：仿函数
struct Cmp {
    bool operator()(const P &a, const P &b) const {
        return a.x < b.x;
    }
};
sort(v.begin(), v.end(), Cmp());
```

### 8.3 priority_queue 自定义比较器

堆的比较方向和 sort 相反：仿函数返回 `true` 表示 a 排在 b 下面（a 沉底），堆顶是"最不满足"的那个。

```cpp
struct Node {
    int val;
};
struct Cmp {
    bool operator()(const Node &a, const Node &b) const {
        return a.val > b.val;   // 小根堆：值小的在顶
    }
};
priority_queue<Node, vector<Node>, Cmp> pq;
```

**坑点**：sort 的 cmp 和堆的 cmp 写反方向是最常见 bug，写完拿样例验一下堆顶是不是预期元素。

---

## 9. 常用库函数速查（数学 / 整数工具）

> 这一章是除容器算法外，做题随手要抄的标准库函数。

### 9.1 数学函数（`<cmath>`）

| 函数 | 作用 | 返回 | 坑点 |
| --- | --- | --- | --- |
| `pow(a, b)` | a 的 b 次方 | `double` | **浮点有精度误差，整数次方别用它** |
| `sqrt(x)` | 平方根 | `double` | 整数开方用 `(ll)sqrtl(x)` 或二分 |
| `abs(x)` | 整数绝对值（int） | int | long long 用 `llabs` |
| `labs(x)` | long 绝对值 | long | — |
| `llabs(x)` | long long 绝对值 | long long | 大负数取绝对值用它 |
| `fabs(x)` | 浮点绝对值 | double | 浮点用 |
| `ceil(x)` | 向上取整 | `double` | 转整数要 `(ll)ceil(x)` |
| `floor(x)` | 向下取整 | `double` | — |
| `round(x)` | 四舍五入 | `double` | — |
| `fmod(a, b)` | 浮点取余 a % b | double | 整数取余直接 `%` |
| `log(x)` | 自然对数 ln | double | `log2(x)` 以 2 为底，`log10(x)` 以 10 为底 |
| `exp(x)` | e 的 x 次方 | double | — |
| `sin/cos/tan(x)` | 三角函数，参数是弧度 | double | 角度要先 `* PI / 180` |
| `max(a,b)` / `min(a,b)` | 两值比较 | 同类型 | 在 `<algorithm>` |
| `swap(a,b)` | 交换 | — | 在 `<algorithm>`，O(1) |

**整数次方的正确做法**：

```cpp
// 小次方：直接循环乘，结果精确
ll pow_ll(ll a, int b) {
    ll r = 1;
    while (b--) r *= a;
    return r;
}
// 大次方取模：快速幂（见第 04 讲），别用 pow
// 实在要用 pow 取整：(ll)round(pow(a, b))，大指数仍可能错
```

**开方取整**：

```cpp
ll x = 1000000000;
ll r = (ll)sqrtl(x);          // 先取整，再微调防误差
while ((r + 1) * (r + 1) <= x) r++;
while (r * r > x) r--;
```

### 9.2 最大公约数 / 最小公倍数

| 写法 | 头文件 | 说明 |
| --- | --- | --- |
| `__gcd(a, b)` | `<algorithm>` | GNU 扩展，非负，竞赛最常用 |
| `gcd(a, b)` | `<numeric>` | C++17 标准，`std::gcd` |
| `lcm(a, b)` | `<numeric>` | C++17 标准，`std::lcm` |

```cpp
int g = __gcd(24, 36);        // 12
ll g2 = gcd(24LL, 36LL);      // C++17
ll l = lcm(4LL, 6LL);         // 12
// 自己写更保险（负数先取绝对值）：
ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
```

**坑点**：`__gcd` 只在 GNU 环境可用（竞赛 GCC 没问题）；C++17 的 `gcd/lcm` 在 `<numeric>`，别找错头文件；`lcm` 结果可能溢出，先除后乘：`(a / g) * b`。

### 9.3 数字 ↔ 字符串（`<string>` / `<cstdlib>`）

| 函数 | 作用 |
| --- | --- |
| `to_string(x)` | 数字转字符串，int/ll/double 都行 |
| `stoi(s)` | 字符串转 int（越界抛异常） |
| `stol(s)` | 转 long |
| `stoll(s)` | 转 long long |
| `atoi(s.c_str())` | char* 转 int，失败返回 0 |

```cpp
string s = to_string(12345);      // "12345"
int x = stoi("123");              // 123
ll y = stoll("99999999999");
```

**坑点**：`stoi/stoll` 遇到非法字符或溢出会抛异常，竞赛输入保证合法时放心用；要防错用 `atoi`。

### 9.4 随机数（竞赛一般不用，简要）

```cpp
srand(time(0));        // 设种子，主函数开头一次
int x = rand() % 100;  // 0~99
```

竞赛评测要求结果确定，一般不用随机；随机化哈希、随机化快排才偶尔用。正式比赛别用 `rand()` 做答案。

### 9.5 初始化与 memset

```cpp
int a[N];
memset(a, 0, sizeof(a));    // 按字节填，只能可靠填 0 和 -1
memset(a, 0x3f, sizeof(a)); // 0x3f3f3f3f 当 INF 用
fill(a, a + N, 0);          // 按值填，任意值都行，O(n)
```

**坑点**：`memset` 按字节写，填 1 会变成 0x01010101 不是 1；要填任意值用 `fill`。

### 9.6 头文件速查

| 头文件 | 内容 |
| --- | --- |
| `<cmath>` | pow、sqrt、abs/fabs、ceil/floor/round、log、sin/cos/tan |
| `<algorithm>` | sort、lower_bound、max/min、swap、`__gcd`、fill、reverse |
| `<numeric>` | C++17 `gcd`、`lcm`、`accumulate`、`iota` |
| `<cstdlib>` | `abs/labs/llabs`、`atoi`、`rand/srand` |
| `<string>` | string、`to_string`、`stoi/stoll` |

---

## 10. 竞赛常用技巧速查

1. **去重**：`sort` → `unique` → `erase`；只要去重不排序直接 `set`。
2. **计数**：`map<int,int> cnt; cnt[x]++;`，数据范围小用数组。
3. **大/小根堆**：默认大根堆；小根堆 `greater<int>`。
4. **第 k 小**：`nth_element` 平均 O(n)；求 Top-K 用堆。
5. **有序集合查前驱后继**：`lower_bound` / `upper_bound`，set 用成员函数。
6. **pair 排序**：默认先 first 后 second，多关键字写 lambda。
7. **防溢出**：求和用 `ll`，`accumulate` 初始值 `0LL`，乘法先取模。
8. **离散化**：`sort` + `unique` + `lower_bound` 把大坐标压成 1~m。

## 11. 坑点总表

| 坑 | 正确做法 |
| --- | --- |
| `size()` 无符号，减法爆 | 先 `(int)a.size()` |
| priority_queue 默认大根堆 | 小根堆写 `greater<int>` |
| multiset.erase(x) 删全部 | 删一个 `erase(find(x))` |
| `mp[key]` 查询会建零值 | 用 `find` 判断存在 |
| set 上全局 lower_bound 是 O(n) | 用成员 `s.lower_bound(x)` |
| unordered_map 被卡哈希 | 换回 map 或自定义哈希 |
| pow 整数次方精度错 | 循环乘 / 快速幂 |
| long long 取绝对值 | 用 `llabs` |
| ceil/floor 返回 double | 取整再强转 |
| `__gcd` 在 `<algorithm>`，C++17 gcd/lcm 在 `<numeric>` | 按头文件用 |
| unique 不 erase 不缩短 | sort → unique → erase |
| accumulate 初始值写 0 溢出 | 写 `0LL` |
| memset 填非 0 出错 | 填任意值用 fill |
| next_permutation 漏排列 | 先 sort 再循环 |

---

配套可运行示例：

- [01-vector与string模板.cpp](01-vector与string模板.cpp)
- [02-stack_queue_deque模板.cpp](02-stack_queue_deque模板.cpp)
- [03-priority_queue模板.cpp](03-priority_queue模板.cpp)
- [04-set_map模板.cpp](04-set_map模板.cpp)
- [05-常用算法模板.cpp](05-常用算法模板.cpp)
- [06-bitset模板.cpp](06-bitset模板.cpp)
- [07-pair_tuple_array模板.cpp](07-pair_tuple_array模板.cpp)
- [08-常用库函数速查模板.cpp](08-常用库函数速查模板.cpp)
