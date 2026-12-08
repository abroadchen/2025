//
// Created by Psy.C on 2026/12/7.
//

/**
真正学会的起点..
遍历 i=1..60（二进制位数 1..60）。
若位数 i 为奇数（i&1）：把该位数的计数基数 (1<<(i-1)) 累进入 s1。
若位数 i 为偶数：累进 s2。
这是"某一位长度下能表示的数字个数"的分组前缀和。1<<(i-1) 是该位数区间第一个数 / 该位数区间大小相关信息
求 x 的二进制位数：找到最大的 now 使 (1<<now)-1 < x，即最小的 L 满足 2^L - 1 ≥ x。now = L 是 x 的二进制位数。实际上这是找 x 的位数 L
L = x 的二进制位数。
re = 从本轮起点 2^L 到 x 的个数（x - 2^L + 1）。
t = L>>1 = L 整除 2。
num = s2[t] = 偶数位长度的累计基数。
t1 = num*2
计算奇、偶位长度分组的某种平方和（前m项的平方和，用等差数列/平方和公式）‍。
x1：偶数位部分累积的平方和。
x2：奇数位部分累积的平方和
若 L 为奇数，追加当前奇数位区间内 re 个数的平方和项 (首项+末项)*项数/2 形式的等差数列求和。
若 L 为偶数，类似地追加偶数位区间的部分。
ret 返回 [0,x] 的累计贡献（取模）
读入区间 [l, r]。
用前缀和差 solve(r) - solve(l-1) 求区间贡献（+mod 防负数）。
输出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define int long long
using namespace std;

constexpr int N = 105, mod = 1e9+7;

int s1[N], s2[N];
void init() {
    int c1 = 0, c2 = 0;
    rep(i,60) {
        if (i&1) { c1++; s1[c1] = s1[c1-1] + (1ll<<(i-1)); }
        else { c2++; s2[c2] = s2[c2-1] + (1ll<<(i-1)); }
    }
}
int solve(int x) {
    int now = 0, ret = 0;
    for (int p = 1ll<<60; p >= 1; p >>= 1)
        if (now+p <= 60 && (1ll<<(now+p))-1 < x) now += p;
    int L = now, re = x - (1ll<<L) + 1, t = L>>1, num = s2[t], t1 = num<<1;
    int x1 = (2+t1)/2%mod*(num%mod)%mod, k = L - t; num = s1[k];
    int t2 = num*2-1, x2 = (1+t2)/2%mod*(num%mod)%mod;
    if (L&1) (ret=(x1+x2)%mod+(t1+2+t1+re*2)/2%mod*(re%mod)%mod)%=mod;
    else (ret=(x1+x2)%mod+(t2+2+t2+re*2)/2%mod*(re%mod)%mod)%=mod;
    return ret;
}

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int l, r;
signed main() {
    fast;
    init(); l = rd(), r = rd();
    cout << (solve(r)-solve(l-1)+mod)%mod << '\n';
    return 0;
}