//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
读入 n、m 和第一个数 lx（作为基准，记录为 ans）。
对剩余每个数 x，计算它与前一个数 lx 的差，并对所有差求 gcd（pr）。
这里 lx 每次更新为 x，即在对相邻差求 gcd。
实际语义：pr = 数组所有相邻差的最大公约数。由数论性质，所有相邻差的 gcd 等于「所有数与任意基准的差」的 gcd，因此可判断整个数组能否平移成公差为 pr 的等差数列
依次读入 m 个候选 p，若 pr % p == 0（pr 能被 p 整除，即所有相邻差都能被 p 整除），则满足条件，输出 YES，并输出 ans（第一个/基准数）和当前下标 i。
遍历完都没有则输出 NO。
逻辑：若能找到 p 整除所有相邻差的 gcd，就可以通过给每个数减 ans、再统一除以 p，使所有数变成 p 的倍数
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define int long long
using namespace std;

int gcd(int x, int y) {
    if (y == 0) return x;
    return gcd(y, x % y);
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int ans;
signed main() {
    fast;
    int n = rd(), m = rd(), lx = rd(), pr = -1, ans = lx;
    for (int i = 2; i <= n; i++) {
        int x = rd();
        if (pr == -1) pr = x - lx;
        else pr = gcd(pr,x-lx);
        lx = x;
    }
    rep(i,m) {
        int p = rd();
        if (pr%p == 0) { cout << "YES\n" << ans << ' ' << i; return 0; }
    }
    cout << "NO";
    return 0;
}