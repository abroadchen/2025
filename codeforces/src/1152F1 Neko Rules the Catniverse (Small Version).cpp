//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
n, k, m：三个输入参数。
f[N][15][20]：DP 表。维度：i 位置（最大 N），j（第二维 15 表示 k 最大 15 左右），l（第三维 20 ≈ 1<<m，m 较小）。注意代码里第三维实际用 1<<m 访问（m ≤ -4 时能用 20 覆盖）。
ans：最终答案
读入 n、k、m；边界 f[0][0][0] = 1（空集方案数为 1）。
三层循环：遍历位置 i、已选数 j（0..k）、掩码状态 l（0..2^m-1）
转移一（选入一个特殊元素）
若还没选满 k 个（j != k），则可以把当前位置选作"特殊元素"。
新状态：j+1，掩码左移一位并在最低位补 1（(l<<1|1)），截断到 (1<<m)-1（只保留低 m 位）。
方案数乘上因子 (1 + __builtin_popcount(l))，即"1 加上当前掩码 l 中 1 的个数"。这一步表明方案数会随当前窗口里已有特殊元素的个数成比例增加（可能表示每个已选元素提供一次分支系数）。
取模
转移二（不选，保持普通元素）
当前位置不作为特殊元素：j 不变，掩码左移一位并在最低位补 0（l<<1），截断到 m 位。
方案数直接累加 f[i-1][j][l]
对所有可能的最终掩码状态 i（0..2^m-1），把 f[n][k][i] 累加到 ans，取模
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
#define int long long
using namespace std;

constexpr int N = 1e5+5, mod = 1e9+7;
int n, k, m, f[N][15][20], ans;
signed main() {
    fast;
    cin >> n >> k >> m; f[0][0][0] = 1;
    for (int i = 1; i <= n; i++) rep(j,k+1) rep(l,1<<m) {
        if (j != k) f[i][j+1][(l<<1|1)&(1<<m)-1] = (f[i][j+1][(l<<1|1)&(1<<m)-1]+
            f[i-1][j][l]*(1+__builtin_popcount(l)))%mod;
        f[i][j][(l<<1)&(1<<m)-1] = (f[i][j][(l<<1)&(1<<m)-1]+f[i-1][j][l])%mod;
    }
    rep(i,1<<m) ans = (ans+f[n][k][i])%mod;
    cout << ans;
    return 0;
}