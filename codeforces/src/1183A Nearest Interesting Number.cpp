//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
每次取 x 的个位 x%10 累加到 s，然后 x /= 10 去掉个位。
反复执行直到 x 为 0，返回各位数字之和。例如 sum(123) = 1+2+3 = 6
数位和是 4 的倍数
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int sum(int x) {
    int s = 0;
    while (x > 0) s += x%10, x /= 10;
    return s;
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
int main() {
    fast;
    int a = rd();
    for (int i = a; ; i++)
        if (sum(i)%4 == 0) { cout << i << '\n'; return 0; }
}