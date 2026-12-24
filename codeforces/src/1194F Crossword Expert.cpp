//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
a[i] 是前缀和。T 是总预算上限。若某步 a[i] > T 直接 break（后面都不可行）
组合数前缀和满足 2·F(n-1,k) = F(n,k) + C(n-1,k)，即 F(n,k) = 2·F(n-1,k) - C(n-1,k)。
这里 sum 表示 第 i 行的组合数前缀和 F(i, cur) = Σ_{j=0}^{cur} C(i, j)。当从行的 i-1 递推到 i（cur 不变）时：

F(i, cur) = 2·F(i-1, cur) - C(i-1, cur)
正是 sum = 2*sum - C(i-1, cur)。✅

两个 while 调整上下界 cur：

cur < lim：往右扩，sum += C(i, cur+1)。
cur > lim：往左缩，sum -= C(i, cur)。
这保证 sum 始终 = Σ_{j=0}^{lim} C(i, j)，即第 i 行的组合数前缀和
ksm(inv2, i)=2^{-i}，把组合数前缀和"归一化"成概率/方案带权形式。f[i] 是"到第 i 步的带权方案数/概率"
f[i] - f[i+1] = "恰好停在 i 这个长度/步数"的概率增量，加权 i 求和 = 期望值
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 2e5+5, mod = 1e9+7;

int fac[N], inv[N];
int C(int n, int m) { return fac[n]*inv[m]%mod*inv[n-m]%mod; }
int ksm(int x, int p) {
    int res = 1;
    for (; p; p >>= 1) {
        if (p&1) res=res*x%mod;
        x=x*x%mod;
    }
    return res;
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}
int min(const int &x, const int &y) { return x < y ? x : y; }

int a[N], f[N];
signed main() {
    fast;
    int n = rd(), inv2 = ksm(2,mod-2);
    int T = rd(), ans = 0;
    fac[0] = inv[0] = 1ll;
    rep(i,n) inv[i] = ksm(fac[i]=fac[i-1]*1ll*i%mod,mod-2);
    rep(i,n) a[i] = a[i-1]+rd();
    f[0] = 1;
    int cur = 0, sum = 1;
    rep(i,n) {
        if (a[i] > T) break;
        int lim = min(T-a[i],i);
        sum = (sum+sum-C(i-1,cur))%mod;
        while (cur < lim) { sum = (sum+C(i,cur+1))%mod; ++cur; }
        while (cur > lim) { sum = (sum-C(i,cur))%mod; --cur; }
        f[i] = sum*ksm(inv2,i)%mod;
    }
    for (int i = 0; i <= n; ++i) ans = (ans+(f[i]-f[i+1])*i%mod)%mod;
    cout << (ans%mod+mod)%mod << '\n';
    return 0;
}