//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
标准快速幂（模 mod），用于求逆元 ksm(x, mod-2)
读入 n、k、l。
预处理阶乘 fac[]（用来做组合/排列计数）
括号 DP 建表：
f[0][0]=1 起点。
从状态 f[i][j] 转移：
下一位置放左括号 → f[i+1][j+1] += f[i][j]（左括号 +1）。
若 j>0，下一位置放右括号闭合 → 有 j 种选择，f[i+1][j-1] += f[i][j]*j。
n<<1 = 2n 是括号总长度。f[2n][0] 就是总方案数（Catalan 类）
统计贡献：
对每个位置 i、每个未闭合数 j（且 j≥k），累加 f[i][j] × f[2n-i][j] × fac[j]。
含义：前 i 位处于状态 j 的方案数 × 剩余 2n-i 位从状态 j 走完的方案数 × j 的排列数 fac[j]。这是计算"匹配括号对贡献"的标准做法
除以总方案数 f[2n][0]（求逆元），即归一化成期望/概率。
再乘 l 并除以 (2n+1)（另一个归一化系数，通常是固定期望间隔的乘法项）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; i++)
#define ll long long
using namespace std;

constexpr int N = 2005, mod = 998244353;
int ksm(int a, int k) {
    int res = 1;
    while (k) {
        if (k&1) res=res*1ll*a%mod;
        a=a*1ll*a%mod, k>>=1;
    }
    return res;
}

int n, k, l, fac[N];
ll f[N<<1][N], ans;
int main() {
    fast;
    cin >> n >> k >> l; fac[0] = 1;
    rep(i,1,N-5) fac[i] = fac[i-1]*1ll*i%mod;
    f[0][0] = 1;
    rep(i,0,(n<<1)-1) rep(j,0,min(i,n)) {
        (f[i+1][j+1] += f[i][j]) %= mod;
        if (j) (f[i+1][j-1] += f[i][j]*1ll*j%mod)%=mod;
    }
    rep(i,1,n<<1) rep(j,k,min(i,n))
        (ans += f[i][j]*1ll*f[(n<<1)-i][j]%mod*1ll*fac[j]%mod)%=mod;
    (ans *= ksm(f[n<<1][0],mod-2)) %= mod;
    (ans *= l*1ll*ksm((n<<1)+1,mod-2)%mod)%=mod;
    cout << ans << '\n';
    return 0;
}