//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
外层 i 取 1..n/2（前半行），内层 j 取 1..m（所有列）。
对每个 (i,j)，同时输出两个点：
(i, j) —— 靠左上；
(n-i+1, m-j+1) —— 关于网格中心的对称点（行对称 i ↔ n-i+1，列对称 j ↔ m-j+1）。
效果：把前 n/2 行的每一个格子与后 n/2 行的中心对称格子成对输出，总共 n/2 × m 对，即 n×m 个点全部覆盖（当 n 为偶数时恰好覆盖整个网格的一半对）
当总行数 n 为奇数时，中间那行 x = n/2+1 不能与"上下配对"，只能在这一行内部做左右对称：
内层 i 取 1..m/2，对每个 i 输出中间行的关于水平中线对称的两点：(x, i) 与 (x, m-i+1)。
这覆盖中间行的左右对称对，共 m/2 对
当列数 m 也是奇数时，中间行 x 的正中心格子 (x, m/2+1) 没有对称伙伴（它就是网格正中心），单独输出一次
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

int n, m;
int main() {
    fast;
    cin >> n >> m;
    rep(i,n/2) rep(j,m) cout << i << ' ' << j << '\n' << n-i+1 << ' ' << m-j+1 << '\n';
    if (n%2 == 1) {
        int x = n/2+1;
        rep(i,m/2) cout << x << ' ' << i << '\n' << x << ' ' << m-i+1 << '\n';
        if (m%2 == 1) cout << x << ' ' << m/2+1 << '\n';
    }
    return 0;
}