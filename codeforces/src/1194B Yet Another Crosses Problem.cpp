//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
有一行指标 a[i] = 第 i 行有多少个 .
有一列指标 b[j] = 第 j 列有多少个 .
答案 = 选一个格子 (i,j)，最小化 a[i] + b[j]，且若该格子本身是 . 则再减 1（因为它的行列重复计算了）
T 组数据，每组 n 行 m 列的字符网格
a[i]：每行 . 数量（行贡献）。
b[j]：每列 . 数量（列贡献）。
a[i] + b[j]：选第 i 行 + 第 j 列的代价之和。
如果格子 (i,j) 本身是 .（空），那么它同时在行 a 和列 b 里被数了一遍，重复计算，需减 1（-1）。
如果 (i,j) 是 *，则没重复，不减。

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 5e4+1, inf = 5e5+5;
int T, n, m, a[N], b[N];
string s[N];
int main() {
    fast;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        rep(i,n) cin >> s[i];
        rep(i,n) {
            int sum = 0;
            for (int j = 0; j < m; j++)
                if (s[i][j] == '.') sum++;
            a[i] = sum;
        }
        for (int i = 0; i < m; i++) {
            int sum = 0;
            rep(j,n) if (s[j][i] == '.') sum++;
            b[i] = sum;
        }
        int mn = inf;
        rep(i,n) for (int j = 0; j < m; j++)
            mn = min(mn, a[i]+b[j]-(s[i][j]=='*'?0:1));
        cout << mn << '\n';
    }
    return 0;
}