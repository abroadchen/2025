//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
快速幂：O(log b) 求 a^b mod mod
快速做 x = (x+y) % mod：一次加法后若不超界只减一次 mod
邻接表，v[i] 存节点 i 的所有儿子
若 now 是叶子（无儿子），dp[now]=g[now]=1，直接返回。
先递归处理所有儿子。
mul = 对所有儿子 to，累乘 (dp[to]+g[to])。
s = 对所有儿子 to，累乘 g[to]
初始都设为 mul。
dp[now] = mul - s（模意义下，加 mod-s）
对每个儿子 to，把 - s * g[to]^{-1} * dp[to] 累加到 g[now]。
ksm(g[to], mod-2) 是 g[to] 的模逆元（因为 mod 是素数），即 g[to]^{-1}。
s * g[to]^{-1} * dp[to] = (∏_{其他儿子} g) * dp[to]（去掉 to 自己的 g 再乘上 dp[to]）
读入 n，随后 n-1 行读入每个节点 i 的父亲 u，构建树。
从根 dfs(1)，输出 g[1]（对 998244353 取模）

mul = ∏ (dp[to]+g[to]) 是所有儿子情况的总积。
s = ∏ g[to] 是所有儿子都取"g 状态"时的积。
dp[now] = mul - s：减法原理——总方案数减去"所有儿子都选某个固定状态"的方案（即至少一个儿子取另一状态）。
g[now] 在 mul 基础上再减去"某个儿子取 dp 态、其余取 g 态"的组合，用逆元把"去掉该儿子的 g"算出来再乘上该儿子的 dp
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+10, mod = 998244353;

inline int ksm(int a, int b) {
    int num = 1;
    while (b) {
        if (b&1) num = 1ll*num*a%mod;
        a = 1ll*a*a%mod;
        b >>= 1;
    }
    return num;
}
inline void add(int &x, int y) {
    x += y;
    if (x >= mod) x -= mod;
}

vector<int> v[N];
int dp[N], g[N];
void dfs(int now) {
    if (v[now].empty()) return dp[now] = g[now] = 1, void();
    int mul = 1, s = 1;
    for (int to : v[now])
        dfs(to), mul = 1ll*mul*(dp[to]+g[to])%mod, s = 1ll*s*g[to]%mod;
    dp[now] = g[now] = mul; add(dp[now], mod-s);
    for (int to : v[now])
        add(g[now],mod-1ll*s*ksm(g[to],mod-2)%mod*dp[to]%mod);
}

int main() {
    fast;
    int n; cin >> n;
    for (int i = 2, u; i <= n; i++) { cin >> u; v[u].push_back(i); }
    dfs(1);
    cout << g[1];
    return 0;
}