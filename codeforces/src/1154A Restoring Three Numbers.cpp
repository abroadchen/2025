//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
设三个原数为 a≤b≤c，四个和值为：
a+b, a+c, b+c, a+b+c。
三个两两和中最大的是 b+c，而 a+b+c 最大，故排序后 x[4]=a+b+c。于是：
x[4]-x[1]...... 依次得到 c、b、a（顺序取决于排序位置）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int x[5];
inline void solve() {
    x[1] = rd(), x[2] = rd(), x[3] = rd(), x[4] = rd();
    sort(x+1,x+5);
    cout << x[4]-x[1] << ' ' << x[4]-x[2] << ' ' << x[4]-x[3] << '\n';
}

int main() {
    fast;
    solve();
    return 0;
}