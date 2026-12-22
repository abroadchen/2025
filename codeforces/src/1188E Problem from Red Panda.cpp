//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
用双指针，把所有 a[j] < s 的数按 a[j] % k 计数，cnt[余数]++。相当于把"已经小于当前 s"的下界约束登记进桶。
累加"余数为 s-1（模 k）"的计数到 w。
w 在这里累计的是某一类会被当前步覆盖的下界需求量
若需求超过当前总量 s，则后续也不可能满足（不增性被破坏），提前终止扫描——这是可行性剪枝
r = 已登记/已消费的最大下标（即已把 a[1..r] 都纳入某些计数），体现"哪些数已被安排"。
stars and bars：把 s-w 个剩余自由量分到 k 组（每组 ≥0），方案数为 C(s-w + k-1, k-1)。
再减去"把同样的量分到已登记的 r 组（也就是受到已登记下界限制组的子集）"的计数 C(s-w+r-1, k-1)，得到恰好到 s 这一步新出现的方案增量。
两项之差即 s 从 0..m 扫描中逐步累积的组合计数差
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 2e6+10, mod = 998244353;

int ksm(int a, int b) {
    int res = 1;
    while (b) {
        if (b&1) res=1ll*res*a%mod;
        a=1ll*a*a%mod; b>>=1;
    }
    return res;
}

int fac[N], ifac[N];
int C(int n, int m) {
    if (n < m) return 0;
    return 1ll*fac[n]*ifac[m]%mod*ifac[n-m]%mod;
}

int k, a[N], m, cnt[N];
ll ans;
int main() {
    fast;
    cin >> k;
    rep(i,k) cin >> a[i], m = max(m,a[i]);
    fac[0] = ifac[0] = 1;
    rep(i,N-1) fac[i] = 1ll*fac[i-1]*i%mod;//阶乘
    ifac[N-1] = ksm(fac[N-1],mod-2);//最大阶乘逆元
    for (int i = N-2; i; i--) ifac[i] = 1ll*ifac[i+1]*(i+1)%mod;//逆推其他阶乘逆元
    int r = 0, w = 0;
    sort(a+1,a+k+1);
    for (int s = 0, j = 1; s <= m; s++) {
        while (j <= k && a[j] < s) cnt[a[j]%k]++, j++;
        w += cnt[(s-1+k)%k];
        if (w > s) break;
        r = j-1;
        (ans+=C(s-w+k-1,k-1)-C(s-w+r-1,k-1))%=mod;
    }
    cout << (ans+mod)%mod << '\n';
    return 0;
}