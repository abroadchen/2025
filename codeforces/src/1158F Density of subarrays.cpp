//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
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
int fac[N], ifac[N];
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