//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+5;
constexpr ll inf = 1e18;
ll n, k, l0, l1, r0, r1, a[N], m0, m1;
set<ll> st0, st1;
char t;
int main() {
    fast;
    cin >> n >> k; l0 = l1 = inf, r0 = r1 = -inf;
    st0.insert(0), st1.insert(0), st0.insert(n+1), st1.insert(n+1);
    rep(i,n) cin >> t, a[i] = t - '0';
    for (ll i = 1; i <= n; i++) {
        if (a[i]) l1 = min(l1,i), r1 = max(r1,i), st1.insert(i);
        else l0 = min(l0,i), r0 = max(r0,i), st0.insert(i);
    }
    m0 = r0-l0+1, m1 = r1-l1+1;
    if (l0 == inf || l1 == inf || min(m0,m1) <= k) cout << "tokitsukaze\n", exit(0);
    for (ll i = 1, l, r, d0, d1, e0, e1; i <= n-k+1; i++) {
        l = i, r = i+k-1; d0 = max(r0,r)-min(l,l0)+1;
        d1 = max(r1,r)-min(l,l1)+1; e0 = m0, e1 = m1;
        if (r0 <= r) e0 += -r0 + *prev(st0.lower_bound(l));
        else if (l <= l0) e0 += l0 - *st0.upper_bound(r);
        if (r1 <= r) e1 += -r1 + *prev(st1.lower_bound(l));
        else if (l <= l1) e1 += l1 - *st1.upper_bound(r);
        if (min(e0,d1) > k || min(e1,d0) > k) cout << "once again\n", exit(0);
    }
    cout << "quailty\n";
    return 0;
}