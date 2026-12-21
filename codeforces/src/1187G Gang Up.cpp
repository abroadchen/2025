//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=(j), i##_end_=(k); i<=i##_end_; ++i)
using namespace std;

constexpr int N = 5e4+1e2, M = 5e6+1e4, inf = 0x3f3f3f3f;
struct node { int nxt, to, w, c; } e[M<<1];

int cnt, head[N];
void Add(int x, int y, int w, int c) {
    e[++cnt] = {head[x],y,w,c}; head[x] = cnt;
}
void add(int x, int y, int w, int c) { Add(x,y,w,c), Add(y,x,0,-c); }

int dis[N], lim[N], s, t = N-1, pre[N];
bool vis[N];
bool spfa() {
    rep(i,0,N-1) dis[i] = inf, lim[i] = vis[i] = 0;
    queue<int> q; q.push(s); vis[s] = 1, dis[s] = 0, lim[s] = inf;
    while(!q.empty()) {
        int now = q.front(); q.pop(); vis[now] = 0;
        for (int i = head[now]; ~i; i = e[i].nxt) {
            int to = e[i].to, w = e[i].w, c = e[i].c;
            if (dis[to] > dis[now]+c && w) {
                dis[to] = dis[now]+c; pre[to] = i; lim[to] = min(lim[now],w);
                if (!vis[to]) { q.push(to); vis[to] = 1; }
            }
        }
    }
    return lim[t] > 0;
}
void EK(int &flow, int &cost) {
    flow = cost = 0;
    while (spfa()) {
        flow += lim[t]; cost += lim[t]*dis[t];
        for (int i = t; i != s; i = e[pre[i]^1].to)
            e[pre[i]].w -= lim[t]; e[pre[i]^1].w += lim[t];
    }
}
int n;
int has(int now, int t) { return t*n+now; }

int m, k, c, d;
int main() {
    fast;
    memset(head,-1,sizeof(head));
    cin >> n >> m >> k >> c >> d;
    rep(i,1,k) { int x; cin >> x; add(s,has(x,0),1,0); }
    rep(i,1,m) {
        int u, v; cin >> u >> v;
        rep(j,0,120) rep(x,1,k) {
            add(has(u,j),has(v,j+1),1,d*(x*2-1));
            add(has(v,j),has(u,j+1),1,d*(x*2-1));
        }
    }
    rep(i,1,n) rep(j,1,120) add(has(i,j-1),has(i,j),inf,0);
    rep(j,0,120) add(has(1,j),t,inf,c*j);
    int flow, cost; EK(flow,cost);
    cout << cost;
    return 0;
}