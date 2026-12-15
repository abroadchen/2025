//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define mid ((l+r)>>1)
#define int long long
using namespace std;

constexpr int N = 5e5+5;

struct node {
    int id, w;
    friend bool operator<(const node &x, const node &y) { return x.w < y.w; }
} a[N];

int cnt, ls[N<<5], rs[N<<5], sum[N<<5];
struct HJT {
    void upd(int &p, int l, int r, int x, int val) {
        ++cnt;
        ls[cnt] = ls[p], rs[cnt] = rs[p], sum[cnt] = sum[p]+val;
        p = cnt;
        if (l == r) return;
        if (x <= mid) upd(ls[p],l,mid,x,val);
        else upd(rs[p],mid+1,r,x,val);
    }
    int qry(int lst, int z, int l, int r, int x) {
        if (l == r) return l;
        if (x <= sum[ls[z]]-sum[ls[lst]]) return qry(ls[lst],ls[z],l,mid,x);
        return qry(rs[lst],rs[z],mid+1,r,x-sum[ls[z]]+sum[ls[lst]]);
    }
} tr;

int n, m, q, rt[N], p[N], c[N];
signed main() {
    fast;
    cin >> n >> m >> q;
    rep(i,n) { int t; cin >> t; ++a[t].w; }
    rep(i,m) a[i].id = i;
    sort(a+1,a+m+1);
    rep(i,m) rt[i] = rt[i-1], tr.upd(rt[i],1,m,a[i].id,1);
    rep(i,m) p[i] = p[i-1] + a[i].w;
    rep(i,m) c[i] = a[i].w*i - p[i];
    rep(i,q) {
        int k; cin >> k; k -= n;
        int x = lower_bound(c+1,c+m+1,k)-c-1; k -= c[x], k %= x;
        if (!k) k = x;
        cout << tr.qry(rt[0],rt[x],1,m,k) << '\n';
    }
    return 0;
}