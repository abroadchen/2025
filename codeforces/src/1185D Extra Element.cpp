//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
a：数值；id：原始输入位置
按数值升序排序（等差数列保证删除后 d>0 也可，这里按升序处理）
参数 x：要删除的下标（已排序数组中的位置）；
把除 x 外的所有数拷入 t；
用前两数算公差 d = t[1]-t[0]；
逐项检查相邻差是否恒等于 d。
若全部相等 → 删除 x 后是等差数列 → 返回 1；否则 0
先排序，一切基于排序后的下标。
只有删掉最小的那个或次小的那个后能成等差数列，才可能是唯一解。
为什么要专门试 1 和 2？因为公差只能由相邻两数确定，如果坏数是第一个或第二个，需要单独验证。若 check(1) 成立 → 坏数是 a[1]；否则试 a[2]
用 a[2]-a[1] 作为标准公差 d（假设前两个是正常元素）。
从 i=3 起，检查 a[i]-a[i-1] 是否仍等于 d。第一次发现不等时，说明这里出现了断裂——坏数要么是 a[i]、要么是 a[i-1]。
分别尝试 check(i) 和 check(i-1)：
若其中任一个成立 → 输出对应原 id；
若都不成立 → 说明不可能通过删一个数恢复等差数列 → 输出 -1。
如果 for 循环完整跑完都没 break（即从第 3 个起全程公差一致），不会进入 if，但此时前方两个 case（check(1)、check(2)）已经先处理了"坏数在前两位"的情况。若 check(1)、check(2) 都没成立且后面也没断裂——这种情况按题目不会出现（若全等差且无坏数，那坏数不存在，需输出 -1，但代码逻辑上会走到 for 结束不返回）。实际题目保证存在裂缝。
（严格说：如果数字本身就是完整等差数列无坏数，那么 check(1)、check(2) 都会是 1，会先命中其中一个而返回，所以不会漏。）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 2e5+5;
struct node { int a, id; } a[N];
bool cmp(node x, node y) { return x.a < y.a; }

int n;
bool check(int x) {
    vector<int> t;
    rep(i,n) if (i != x) t.push_back(a[i].a);
    int d = t[1] - t[0];
    for (int i = 2; i < t.size(); i++)
        if (t[i]-t[i-1] != d) return 0;
    return 1;
}

void solve() {
    cin >> n;
    rep(i,n) { cin >> a[i].a; a[i].id = i; }
    sort(a+1,a+n+1,cmp);
    if (check(1)) { cout << a[1].id << '\n'; return; }
    if (check(2)) { cout << a[2].id << '\n'; return; }
    int d = a[2].a - a[1].a;
    for (int i = 3; i <= n; i++)
        if (a[i].a-a[i-1].a != d) {
            if (check(i)) { cout << a[i].id << '\n'; return; }
            if (check(i-1)) { cout << a[i-1].id << '\n'; return; }
            cout << -1 << '\n';
            return;
        }
}

signed main() {
    fast;
    solve();
    return 0;
}