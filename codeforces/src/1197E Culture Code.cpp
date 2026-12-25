//
// Created by Psy.C on 2026/12/25.
//

/**
真正学会的起点..
每个元素有两个属性：out（起点/出）、in（终点/入）。按 in 升序排序
在相邻排好序的节点间连一条边，代价是 a[i+1].in - a[i].in（相邻 in 的差值）
find(a[i].out) 在排好序的 a.in 里二分找第一个 in ≥ out 的下标 r。
若找到了，就连一条 i -> r 的边，代价 a[r].in - a[i].out。
由于连边都是从 i 指到更大的节点（i+1 或 find 到的 r≥i），这个图是 DAG，从 0 到 n 依次处理即天然的拓扑序。
dis[] 记录最短路长度，cnt[] 记录最短路的方案数（取模 mod）。
松弛时：更短则重置 cnt；等长则累加 cnt。
统计所有满足 a[i].out > a[n].in（out 超出了最大的 in，即"成功突破/完成"）的节点。
取其中 dis 最小（mn）的那些节点，累加它们的 cnt（方案数）作为答案。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ll long long
using namespace std;

constexpr int N = 2e5+5, mod = 1e9+7;
constexpr ll inf = 1e15, INF = 0x7f7f7f;
struct node {
    int out, in;
    bool operator<(const node &o) const { return in < o.in; }
} a[N];
struct edge { int to, nxt, val; } e[N<<1];

int head[N], tot;
void add(int u, int v, int val) {
    e[++tot] = {v,head[u],val}; head[u] = tot;
}

int n;
int find(int x) {
    int l = 1, r = n;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (a[mid].in >= x) r = mid; else l = mid+1;
    }
    if (a[l].in >= x) return l;
    return -1;
}

ll dis[N], cnt[N];
bool vis[N];
void top() {
    memset(dis,INF, sizeof(dis));
    memset(cnt,0,sizeof(cnt)); memset(vis,0,sizeof(vis));
    cnt[0] = 1ll, dis[0] = 0ll;
    for (int i = 0; i <= n; i++)
        for (int j = head[i]; ~j; j = e[j].nxt) {
            int v = e[j].to;
            if (dis[v] > dis[i] + e[j].val) {
                dis[v] = dis[i] + e[j].val; cnt[v] = cnt[i];
            } else if (dis[v] == dis[i] + e[j].val) {
                (cnt[v] += cnt[i]) %= mod;
            }
        }
}

int main() {
    fast;
    memset(head,-1,sizeof(head));
    cin >> n;
    rep(i,n) cin >> a[i].out >> a[i].in;
    sort(a+1,a+n+1);
    for (int i = 0; i < n; i++) add(i,i+1,a[i+1].in-a[i].in);
    rep(i,n) {
        int r = find(a[i].out);
        if (r == -1) continue;
        add(i,r,a[r].in-a[i].out);
    }
    top();
    ll ans = 0ll, mn = inf;
    rep(i,n) if (a[i].out > a[n].in) mn = min(mn,dis[i]);
    rep(i,n) if (a[i].out > a[n].in && mn == dis[i]) (ans += cnt[i]) %= mod;
    cout << ans << '\n';
    return 0;
}