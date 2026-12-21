//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
a[i-1] 在 [l[i-1], r[i-1]]，长度 len1 = r[i-1]-l[i-1]+1。
a[i] 在 [l[i], r[i]]，长度 len2。
两者相等当且仅当同时取到交区间 [L,R] 里的同一整数：概率 = 交长度 / (len1*len2)。
故不同的概率 = 1 - 交长度/(len1·len2)
若相邻对互不重叠（三对不相交），总期望就是各对概率之和 Σ f(i)
但相邻对 (i-1,i) 与 (i,i+1) 重叠，不能简单相加（会重复/少计）。代码用两个循环叠加修正
p 初始为 1，减去"a[i-2]==a[i-1]"和"a[i-1]==a[i]"的概率，再加回"三者全相等"（因为重复减），得到三对同时成立的联合概率。
这个 p 配合前面的 s*f(i) 一起修正重叠计数。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 1e6+10, mod = 1e9+7;

int ksm(int a, int b) {
    int z = 1;
    while (b) {
        if (b&1) z=1ll*z*a%mod;
        a=1ll*a*a%mod; b>>=1;
    }
    return z;
}
int inv(int x) { return ksm(x,mod-2); }

int l[N], r[N];
int f(int i) {
    if (i == 1) return 1;
    int L = max(l[i-1],l[i]), R = min(r[i-1],r[i]);
    return (1-1ll*max(0ll,R-L+1)*inv(r[i-1]-l[i-1]+1)%mod*inv(r[i]-l[i]+1)%mod+mod)%mod;
}

int n, ans, s;
signed main() {
    fast;
    cin >> n;
    rep(i,n) cin >> l[i];
    rep(i,n) cin >> r[i];
    rep(i,n) ans = (ans+f(i))%mod;
    for (int i = 3; i <= n; i++) {
        s = (s+f(i-2))%mod;
        ans = (ans+2ll*s*f(i))%mod;
    }
    if (n >= 2) ans = (ans+2ll*f(2))%mod;
    for (int i = 3; i <= n; i++) {
        int p = 1, L = max(l[i-1],l[i]), R = min(r[i-1],r[i]);
        p = (p-1ll*max(0ll,R-L+1)*inv(r[i-1]-l[i-1]+1)%mod*inv(r[i]-l[i]+1)%mod+mod)%mod;
        L = max(l[i-2],l[i-1]), R = min(r[i-2],r[i-1]);
        p = (p-1ll*max(0ll,R-L+1)*inv(r[i-2]-l[i-2]+1)%mod*inv(r[i-1]-l[i-1]+1)%mod+mod)%mod;
        L = max({l[i-2],l[i-1],l[i]}), R = min({r[i-2],r[i-1],r[i]});
        p = (p+1ll*max(0ll,R-L+1)*inv(r[i-2]-l[i-2]+1)%mod*inv(r[i-1]-l[i-1]+1)%mod*inv(r[i]-l[i]+1)%mod+mod)%mod;
        ans = (ans+2ll*p)%mod;
    }
    cout << ans << '\n';
    return 0;
}