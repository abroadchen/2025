//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
a[1]：最小值（排序后第一个）。
a[n/2+1]：排序后第 n/2+1 个元素（即中位位置靠上的那个，因为数组从 1 开始）。
判断 a[1] == a[n/2+1]：

相等 → Bob 获胜。
不等 → Alice 获胜
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 55;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int a[N];
int main() {
    fast;
    int n = rd();
    for (int i = 1; i <= n; i++) a[i] = rd();
    sort(a+1,a+n+1);
    if (a[1] == a[n/2+1]) cout << "Bob\n";
    else cout << "Alice\n";
    return 0;
}