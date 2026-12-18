//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
用链式前向星（邻接表）存边，head[x] 存 x 的第一条边，nxt 指下一条。用于二分图的边
读入 m 条无向边（距离 1），用 Floyd 求所有点对最短距离 dis[x][y]（即两点间最少跳数/数量级距离）
对每对舰船 i、基地 j：若
距离可达：dis[位置i][位置j] ≤ f[i]（在舰船航程内）；
打得过：基地防御 c[j] ≤ 舰船攻击力 a[i]；
则从舰船 i 连一条边到基地 j（i 能打 j）。这样构建一张二分图（左部舰船、右部基地）
经典匈牙利算法递归求二分图最大匹配——每个舰船尽量匹配一个它能打的基地。mc[v] 记基地 v 当前匹配的舰船
对每个舰船跑一次 dfs，累加成功匹配数 ans = 最多能有多少个舰船匹配到基地
s 个舰船，若每条用某方案（如自行返航/自爆）‍成本 h → 总成本 s*h；
ans 个匹配成功的舰船，若用另一种方案（低空飞行 / 匹配战斗）‍成本 k → 总成本 ans*k。
取两者较小值输出。这里是"用匹配但每个要花 k" vs "全都不匹配每个花 h"的决策
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 2e6+5, M = 2005, inf = 0x3f3f3f3f;

int ver[N], head[N], nxt[N], cnt;
void add(int x, int y) { ver[cnt] = y; nxt[cnt] = head[x]; head[x] = cnt++; }

int dis[M][M];
void init(int n) { rep(k,n) rep(i,n) rep(j,n) dis[i][j] = min(dis[i][j],dis[i][k]+dis[k][j]); }

int vis[N], mc[N];
int dfs(int x) {
    for (int i = head[x]; ~i; i = nxt[i]) {
        int v = ver[i];
        if (!vis[v]) {
            vis[v] = 1;
            if (!mc[v] || dfs(mc[v])) { mc[v] = x; return 1; }
        }
    }
    return 0;
}

int n, m, s, b, k, h, xs[N], a[N], f[N], xb[N], c[N];
int main() {
    fast;
    cin >> n >> m; memset(dis,inf,sizeof dis);
    rep(i,m) { int x, y; cin >> x >> y; dis[x][y] = dis[y][x] = 1; }
    rep(i,n) dis[i][i] = 0; init(n);
    memset(head,-1,sizeof head);
    cin >> s >> b >> k >> h;
    rep(i,s) cin >> xs[i] >> a[i] >> f[i];
    rep(i,b) cin >> xb[i] >> c[i];
    rep(i,s) rep(j,b) if (dis[xs[i]][xb[j]] <= f[i] && c[j] <= a[i]) add(i,j);
    ll ans = 0;
    rep(i,s) {
        memset(vis,0,sizeof vis);
        if (dfs(i)) ans++;
    }
    ll a1 = (ll)s*h, a2 = ans*k;
    cout << min(a1,a2) << '\n';
    return 0;
}