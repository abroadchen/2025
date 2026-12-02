//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
vis[x] 统计数字 x 的出现次数。
第一次出现（vis==1）→ 放入 des（大根堆，用于递减序列）。
第二次出现（vis==2）→ 放入 inc（小根堆，用于递增序列）。
若某个数字出现超过 2 次（vis[x] > 2），置 f = 0，判定失败
若 f == 1（所有数字出现次数 ≤ 2），输出 YES，并：
先输出 inc（小根堆，递增弹出）的大小和元素——即"递增序列"。
再输出 des（大根堆，递减弹出）的大小和元素——即"递减序列"。
否则输出 NO
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+5;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int vis[N];
priority_queue<int, vector<int>, greater<>> inc;
priority_queue<int> des;
int main() {
    fast;
    int n = rd(), f = 1;
    for (int i = 1; i <= n; i++) {
        int x = rd(); vis[x]++;
        if (vis[x] == 1) des.push(x); else inc.push(x);
        if (vis[x] > 2) f = 0;
    }
    if (f) {
        cout << "YES\n";
        cout << inc.size() << '\n';
        while (!inc.empty()) { cout << inc.top() << ' '; inc.pop(); }
        cout << '\n' <<  des.size() << '\n';
        while (!des.empty()) {
            cout << des.top() << ' '; des.pop();
        }
    } else cout << "NO\n";
    return 0;
}