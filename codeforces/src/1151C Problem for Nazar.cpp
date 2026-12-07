//
// Created by Psy.C on 2026/12/7.
//

/**
真正学会的起点..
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