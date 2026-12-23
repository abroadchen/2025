//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 1e4+5, M = 5001;
struct sl {
    int x, l, r;
    bool operator<(const sl &o) const {
        return x != o.x ? x < o.x : l < o.l;
    }
} D[N];
struct hl { int h, l, r; } h1[N], h2[N];
bool cmp(hl &a, hl &b) { return a.l != b.l ? a.l < b.l : a.r < b.r; }
bool cmp2(hl &a, hl &b) { return a.r != b.r ? a.r < b.r : a.l < b.l; }

int m;
struct BIT {
    int t[N];
    void init() { memset(t,0,sizeof(t)); }
    void add(int x, int v) { while (x <= m) t[x] += v, x += x&-x; }
    int ask(int x) {
        int res = 0;
        while (x) res += t[x], x -= x&-x;
        return res;
    }
} T;

inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n, a, b, c, d, cnt, tot;
ll ans;
int main() {
    fast;
    n = rd();
    rep(i,n) {
        a = rd()+M, b = rd()+M, c = rd()+M, d = rd()+M;
        m = max(m,max(b,d));
        if (a == c) {
            if (b > d) swap(b,d);
            D[++cnt] = {a,b,d};
        } else {
            if (a > c) swap(a,c);
            h1[++tot] = {b,a,c}; h2[tot] = h1[tot];
        }
    }
    sort(D+1,D+cnt+1); sort(h1+1,h1+tot+1,cmp);
    sort(h2+1,h2+tot+1,cmp2);
    rep(i,cnt) {
        int l = 1, r = 1;
        while (l <= tot && h1[l].l <= D[i].x) T.add(h1[l].h,1), l++;
        while (r <= tot && h2[r].r < D[i].x) T.add(h2[r].h,-1), r++;
        for (int j = i+1; j <= cnt; j++) {
            while (r <= tot && h2[r].r < D[j].x) {
                if (h2[r].l <= D[i].x) T.add(h2[r].h,-1);
                r++;
            }
            if (D[i].x == D[j].x) continue;
            int L = max(D[i].l,D[j].l), R = min(D[i].r,D[j].r);
            if (L >= R) continue;
            int p = T.ask(R)-T.ask(L-1)-1;
            if (p <= 0) continue;
            ans += 1ll*p*(p+1)/2;
        }
        while (r <= tot) {
            if (h2[r].l <= D[i].x) T.add(h2[r].h,-1);
            r++;
        }
    }
    cout << ans << '\n';
    return 0;
}