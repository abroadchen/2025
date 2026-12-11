//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
读入 n（序列长度）和 c。
m = n / c：每个合法子段至少包含 c 个某种元素，所以子段最多能分成 m 段
pw[i] = 2^i      // 2 的幂
ipw[i] = 1/(2^i - 1) mod   // (pw[i]-1) 的逆元
当 c==1 时，答案为：长度 i 的子段数 = 从 n 个位置中任选 i 个连续起点，即 C(n,i)
g[i][j]：从位置 i 开始、到 j 结束这一段，作为"一段"时的某种权重/贡献。
a[i]：序列值。
b[k]：当前段内值 k 的出现次数（临时计数数组）。
c：阈值
遍历所有起点 i，向右扩展段 [i..j]，维护段内每个值出现次数 b[] 和不同值个数 cnt。
关键点是 s（一段的权重）：
当段内恰好出现 c 个不同值（cnt == c）时，重置 s = ∏ₖ (2^{b[k]} - 1)（对段内出现过的类），表示"这一段作为一个候选块的贡献"；
之后每加一个元素，g[i][j] = s 继续乘 (2^{b[a[j]]}-1) 或通过 ipw 修正。
直观理解：g[i][j] 编码了"以 i 开始的一段、恰好累计了 c 类不同值时的组合权重"，本质是在为后续 DP 提供"连续分段的转移权重"
状态 f[i][j]：用了 i 个分段、覆盖到位置 j，的方案数；
转移：从 j 再取一段 [j+1..k]（这一段贡献 g[j+1][k]），跳到 f[i+1][k]。
即把整个序列划分成若干"各含 c 类不同值"的分块，统计划分方式数。m = n/c 是最大分段数上限
对每个分段数 i：ans[i] += Σ_j f[i][j] * pow(2, n-j)（剩余位置每个可自由选 2 种状态……对应某个二值属性，如"可选/不可选"）；
然后做后缀差分 ans[i] -= ans[i+1]，再 ans[0] -= 1——这就是容斥/前缀去重，最终得到每个长度的精确合法计数。
先读 n、c 和序列 a，预处理阶乘、组合数、2 的幂及其逆元。
c==1 走特判 out()，否则走通用 solve() 输出 n+1 个答案。
判断 s 是否为 -1（是否"未初始化"这个哨兵值）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (i=j; i<=k; ++i)
using namespace std;

constexpr int N = 3005, mod = 998244353;
inline int add(int x, int y) { return x + y >= mod ? x + y - mod : x + y; }
inline int mul(int x, int y) { return 1ll*x*y%mod; }
inline int ksm(int x, int y = mod-2) {
    int res = 1;
    while (y) {
        if (y&1) res=1ll*res*x%mod;
        x=1ll*x*x%mod; y>>=1;
    }
    return res;
}
int fac[N], ifac[N];//阶乘 / 逆元阶乘
inline int C(int n, int m) { return 1ll*fac[n]*ifac[m]%mod*ifac[n-m]%mod; }

int n;
void out() {
    cout << "0 ";
    for (int i = 1; i <= n; ++i) cout << C(n,i) << ' ';
}

int g[N][N], a[N], b[N], c, pw[N], ipw[N], f[N][N], m, ans[N];
void solve() {
    int s, cnt, i, j, k;
    rep(i,1,n) {
        s = -1; cnt = 0;
        rep(j,i,n) {
            if (~s) g[i][j] = s = mul(s,ipw[b[a[j]]]);
            if (!b[a[j]]) ++cnt;
            ++b[a[j]];
            if (cnt == c && b[a[j]] == 1) {
                s = 1;
                rep(k,1,c) s = mul(s,pw[b[k]]+mod-1);
                g[i][j] = s;
            }
            if (~s) s = mul(s,pw[b[a[j]]]+mod-1);
        }
        rep(j,i,n) b[a[j]] = 0;
    }
    f[0][0] = 1;
    rep(i,0,m-1) rep(j,0,n-c) if (f[i][j]) rep(k,j+c,n) if (g[j+1][k])
        f[i+1][k] = add(f[i+1][k],mul(f[i][j],g[j+1][k]));
    rep(i,0,m) rep(j,0,n) ans[i] = add(ans[i],mul(f[i][j],pw[n-j]));
    rep(i,0,n) ans[i] = add(ans[i],mod-ans[i+1]);
    ans[0] = add(ans[0],mod-1);
    rep(i,0,n) cout << ans[i] << ' ';
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int main() {
    fast;
    n = rd(), c = rd(); pw[0] = 1; fac[0] = 1; m = n/c; ipw[0] = 1;
    for (int i = 1; i <= n; ++i) {
        a[i] = rd(); pw[i] = add(pw[i-1],pw[i-1]);
        fac[i] = 1ll*fac[i-1]*i%mod;
        ipw[i] = ksm(add(pw[i],mod-1));
    }
    ifac[n] = ksm(fac[n]); ifac[0] = 1;
    for (int i = n-1; i >= 1; --i) ifac[i] = 1ll*ifac[i+1]*(i+1)%mod;
    if (c == 1) out(); else solve();
    return 0;
}