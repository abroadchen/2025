//
// Created by Psy.C on 2026/12/8.
//

/**
真正学会的起点..
ans += b*n - a：每组的 b 加 n 次，减去 a。ans 初始 = b1*n + b2*n + ... + bn*n - (a1+a2+...+an) = n*Σb - Σa。
然后对差值 c[i] = a[i]-b[i] 排序，再 ans += c[i]*(n-i+1)，即乘上从大到小的权重（i 越小权重越大）
*/
#include <bits/stdc++.h>
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define int long long
using namespace std;

constexpr int N = 1e5+5;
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
int n, a, b, ans, c[N];
signed main() {
    n = rd();
    rep(i,n) a = rd(), b = rd(), ans += b*n-a, c[i] = a-b;
    sort(c+1, c+n+1);
    rep(i,n) ans += c[i]*(n-i+1);
    write(ans), putchar('\n');
    return 0;
}