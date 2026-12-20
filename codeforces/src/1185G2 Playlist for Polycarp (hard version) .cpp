//
// Created by Psy.C on 2026/12/20.
//

/**
真正学会的起点..
有 n 个"物品"，每个属于 3 类之一（g[c] 区分），且每个物品有自己的耗时 x。
s[c] 记录第 c 类的所有物品耗时（注意是 s[c] += x，把耗时作为字符/整数累加进 string，方便后续 accumulate 求和——这里 string 实际被当"耗时的长度桶"用，n≤50 所以用 string 存可以）。
目标：从所有物品中选若干个，使总耗时恰为 t，并把它排成一个序列，要求相邻的两个物品类别不同。统计这样的排列方案数，对 1e9+7 取模。
三类物品 → 颜色分别为 1,2,3；na,nb,nc 分别是每类物品数量
f[c][i][j] = 第 c 类中选出 j 个物品、耗时总和 i 的方案数（01 背包做组合选择）。这是三层独立的"类内选择背包"。
给定三类各选出的数量（i,j,k），求把它们排列成"相邻不同色"的序列的方案数，p[i][j][k][last] 表示前 i+j+k 个排好、最后一个属于类 last(0/1/2) 的方案数
p 通过自底向上增量 DP（从空序开始逐个在末尾追加）求出所有合法排列的结构计数（不含同一类内部物品的排列，仅记录"哪类在前/相邻异色"）。
q[i][j][k]：真正的排列方案数 = 结构方案数 × 每类内部物品的排列数。因为每类 i/j/k 个物品是互异的，内部可全排列 fac[i]·fac[j]·fac[k]。
注意 i+j+k==0 时（空序列）特殊初始化三个单元素序列。
这里 p[..] 存的是只分颜色顺序、不区分同类内个体的"结构数"，乘上阶乘就是含个体的完整排列数。相邻异色由转移条件（不能追加与末类相同者）保证
g[sum][j][l] = 第1类选 j 个总耗时 + 第2类选 l 个，两部分总耗时 sum、且各自的选择方案数乘积累加。即"前两类合并后，选出 j+l 个、总耗时 sum 的方案数"的中间卷积。
（这里 na,nb 分别是两类的物品总数作上限。
总耗时条件：第3类取 i，则前两类耗时 = t-i（由 g[t-i][k][l] 提供）。
三类各取 num = (j 个第3类, k 个第1类, l 个第2类)。
排列方式数 = q[j][k][l]（三类数量给定下的相邻异色排列数）。
总方案 = Σ (前两类组合方案) × (第三类选择方案) × (排列方案)，取模。ans 即答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i = j; i <= k; i++)
#define ll long long
using namespace std;

constexpr int N = 59, mod = 1e9+7;
ll fac[N], p[N][N][N][3], q[N][N][N], g[N*N][N][N], ans;
int n, t, na, nb, nc, f[5][N*N][N];
string s[5];
int main() {
    fast;
    fac[0] = 1;
    rep(i,1,N-1) fac[i] = fac[i-1]*i%mod;
    cin >> n >> t;
    for (int i = 1, x, c; i <= n; i++) { cin >> x >> c; s[c] += x; }
    sort(s+1,s+4,[](const auto& x, const auto& y) { return size(x) < size(y); });
    na = size(s[1]), nb = size(s[2]), nc = size(s[3]);
    rep(c,1,3) {
        f[c][0][0] = 1;
        for (auto x : s[c])//遍历该类每个物品的耗时
            for (int i = t; i-x >= 0; i--)//01背包：耗时维，倒序
                for (int j = size(s[c]); j > 0; j--)
                    (f[c][i][j] += f[c][i-x][j-1])%=mod;
    }
    p[0][0][0][0] = 1;//空序列，最后类别为 0（占位）
    rep(i,0,N-2) rep(j,0,N-2) rep(k,0,N-2) {
        //  // q = 该三元组下所有合法排列的方案数（无 last 约束）：
        //   三类各自的排列去重（除以/乘阶乘组合）→ 乘各内部排列
        q[i][j][k] = (p[i][j][k][0]+p[i][j][k][1]+p[i][j][k][2])%mod*fac[i]%mod*fac[j]%mod*fac[k]%mod;
        if (i+j+k == 0) { p[1][0][0][0]++; p[0][1][0][1]++; p[0][0][1][2]++; continue; }
        //// 转移：在末尾追加一个属于类0/1/2的物品（要求≠当前末类）
        (p[i+1][j][k][0] += p[i][j][k][1]+p[i][j][k][2])%=mod;//// 追加类0
        (p[i][j+1][k][1] += p[i][j][k][0]+p[i][j][k][2])%=mod;//// 追加类1
        (p[i][j][k+1][2] += p[i][j][k][0]+p[i][j][k][1])%=mod;//// 追加类2
    }
    int sa = accumulate(s[1].begin(), s[1].end(), 0);//第1类总耗时
    int sb = accumulate(s[2].begin(), s[2].end(), 0);//第2类总耗时
    int sc = accumulate(s[3].begin(), s[3].end(), 0);//第3类总耗时
    rep(i,0,sa) rep(j,0,na) {
        if (!f[1][i][j]) continue;
        rep(k,0,sb) rep(l,0,nb) {
            if (!f[2][k][l]) continue;
            (g[i+k][j][l] += (ll)f[1][i][j]*f[2][k][l]%mod)%=mod;
        }
    }
    rep(i,0,sc) rep(j,0,nc) {//i: 第3类取的总耗时；j: 第3类取的个数
        if (!f[3][i][j]) continue;
        int cur = f[3][i][j];//第3类选 j 个耗时 i 的方案数
        rep(k,0,na) rep(l,0,nb) {//k,l: 前两类(1,2)各取的个数
            if (!g[t-i][k][l]) continue;//前两类耗时 t-i
            (ans += g[t-i][k][l]*cur%mod*q[j][k][l]) %= mod;//q: 三类数量(j,k,l)的合法排列数
        }
    }
    cout << ans;
    return 0;
}