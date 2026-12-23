//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
建点集合的子集掩码（bitmask，n≤18，所以 q=1<<n）。
用边的信息把"非法子集"标记出来（c[s]=0 表示子集 s 含相邻点对，即不是独立集）。
用子集前缀与（subset AND 前缀）‍传播非法标记。
做子集卷积 / 容斥（梅比乌斯变换），统计某种以点集划分的计数 f[]。
最后答案 = f[全集] * m / 2 mod
N=1<<18 = 262144：点集全集的上界（n≤18）。
mod=998244353：常用 NTT 模数。
inv=(mod+1)/2 = 2 在模 mod 下的逆元，即 (mod+1)/2，用于最后除以 2
add：模加（省一次取模）。
low_bit(x)：取 x 的最低有效 1 位（x & -x），用于遍历子集、统计 popcount。
读入 n（点数）、m（边数），q=2^n。
p[s] = s 的二进制 1 的个数（popcount）‍：p[s] = p[s 去掉最低位] + 1，DP 递推。
初始 c[s]=1（所有子集默认"合法/独立"）
读入 m 条边 (u,v)。把恰好由这两个点构成的子集 c[掩码] 设为 0，表示这两个点相邻 → 含这条边的子集非法（不能同时出现在独立集里）。
子集前缀 AND 传播：如果 s 非法、且 s|k 包含 s，那么 s|k 也非法。这一步把所有包含某条非法边（相邻点对）‍的超集都标记为非法。
效果：c[s]=1 ⟺ s 是图的一个独立集（任意两点都不相邻）
枚举每个子集 s。
遍历 s 的所有非空子集 t（标准枚举：t=(t-1)&s）。
仅当 t 是独立集（c[t]=1）时参与。
若 p[t] 是奇数，则 f[s] += f[s^t]（加上）；偶数则 f[s] -= f[s^t]（mod-f[...]）——这就是容斥的符号因子 (-1)^|t|。
f[s^t]：s 去掉 t 之后的剩余部分。
这本质上是 子集卷积 / 指数生成函数（EGF）‍ 的递推：把独立集 t 作为划分中的一块，对剩余部分 f[s^t] 做容斥累加。符号按 (-1)^{popcount(t)}，表示避免重复计数——典型的子集容斥（inclusion-exclusion on subsets）‍ 或 子集 DP。
实际上这段更像 EGF 的 exp 变换 / "带符号的划分"：把所有点集按"独立块"划分，用容斥避免地把相邻点拆在不同的独立集中
f[q-1]：全集 q-1 = 2^n - 1 的累计值。
乘 m，再乘 inv（÷2）。
输出。
这一步通常意味着：真正要统计的是"边数相关贡献"，一种解释是 ——
f[全集] 统计了把全部 n 个点划分成若干独立集（即原图的补图？或二分划分）的方案数，而每个划分对应 m 条边的某种二分"割"结构，每条边贡献 1，再除以 2（因为是无序二分）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i < n; i++)
using namespace std;

constexpr int N = 1<<18, mod = 998244353, inv = (mod+1)/2;

void add(int &a, int b) { a += b; if (a >= mod) a -= mod; }
int low_bit(int x) { return x & -x; }

int n, m, q, p[N], c[N], f[N];
int main() {
    fast;
    cin >> n >> m; q = 1<<n; p[0] = 0; c[0] = f[0] = 1;
    rep(s,q) c[s] = 1, p[s] = p[s^low_bit(s)]+1;
    for (int i = 1, u, v; i <= m; i++)
        cin >> u >> v,  c[(1<<(u-1))|(1<<(v-1))] = 0;
    for (int k = 1; k < q; k <<= 1)
        for (int s = 0; s < q; s++)
            if (!(s&k)) c[s|k] &= c[s];
    rep(s,q) for (int t = s; t > 0; t = (t-1)&s) {
        if (!c[t]) continue;
        if (p[t]&1) add(f[s], f[s^t]);
        else add(f[s],mod-f[s^t]);
    }
    cout << 1ll*f[q-1]*m%mod*inv%mod << '\n';
    return 0;
}