//
// Created by Psy.C on 2026/12/20.
//

/**
真正学会的起点..
状态 f[t][j][s] = 使用集合 s（二进制第 i-1 位表示第 i 个项目是否已被选）、最后选的项目类别为 j、总耗时为 t 的方案数。

第一维 t：当前累计时长（≤ T ≤ 300）
第二维 j：最后选择的类别 ∈ {0,1,2}（代码用 1..3，但有一维 4 留余）
第三维 s：已选子集掩码（n 位）
对每个项目 i，只选它一个、以它的类别 g[i] 结尾、耗时 t[i] 的方案数为 1（mask 只含第 i-1 位）
从状态 (i, j, s) 出发，加入一个未选中且类别不与 j 相同的项目 k。
新状态：时长 i+t[k]，最后类别 g[k]，掩码 s | (1<<(k-1))。
方案数累加（取模）。
关键约束：g[k] != j 保证"相邻不同类别"
把所有总时长恰为 T 的方案数相加（无论以哪个类别结尾、哪个子集）→ 取模输出。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
using namespace std;

constexpr int N = 1<<15, mod = 1e9+7;
int n, T, t[20], g[20], f[300][4][N+5], ans;
int main() {
    fast;
    cin >> n >> T;
    rep(i,n) cin >> t[i] >> g[i], f[t[i]][g[i]][1<<(i-1)] = 1;
    rep(i,T) rep(j,3) for (int s = 0; s < 1<<n; s++)
        rep(k,n) if ((s&(1<<(k-1))) == 0 && g[k] != j)
            f[i+t[k]][g[k]][s|(1<<(k-1))] = (f[i+t[k]][g[k]][s|(1<<(k-1))]+f[i][j][s])%mod;
    rep(j,3) for (int s = 0; s < 1<<n; s++) ans = (ans+f[T][j][s])%mod;
    cout << ans;
    return 0;
}