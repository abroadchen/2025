//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
读入 n 和 n 个数存入 a[1..n]，同时维护最小值 mn。
最终输出 2 + (mn ^ a[3])，即 2 + (最小值 异或 第3个数)
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 15, inf = 1e9;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
template<class T>
void write(T x) {
    if (x < 0) { putchar('-'); x = -x; }
    T y = 1;
    int len = 1;
    for (; y <= x/10; y *= 10) ++len;
    for (; len; --len, x %= y, y /= 10) putchar(x/y+48);
}

int a[N];
int main() {
    fast;
    int n = rd(), mn = inf;
    for (int i = 1; i <= n; ++i) {
        a[i] = rd();
        mn = min(mn, a[i]);
    }
    write(2+(mn^a[3]));
    return 0;
}