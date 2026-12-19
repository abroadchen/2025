//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
fa[v][i]：v 向上跳 2^i 步的祖先。
mx[v][i]：v 向上跳 2^i 步路径上最大边权。
ans[i]：以 i 为原编号的边的答案（-1 表示在 MST 中，非 -1 表示替换值）
存所有边，id 保留它在输入中的原始编号
标准 Kruskal。被选入 MST 的边 ans[id] = -1。
MST 存进 G（无向加权邻接表）
从点 1 出发 DFS，计算每个点的 dep、fa[v][0]、mx[v][0]（父边权）。
标准的倍增查询表：fa 和 mx 都用二进制拆分预处理。mx 统计的是"向上跳 2^i 步经过路径的最大边权"
只处理非 MST 的边（ans != -1）。
求 u、v 在 MST 上的 LCA w。
ask(u, dep[u]-dep[w])：求 u 到 LCA 路径上最大边权（详见下）。
答案 = u→LCA 与 v→LCA 两段最大边权的较大者。

把较深的 v 向上抬到与 u 同深度（用二进制 (dep差)&(1<<i) 判定跳几步）。
同深后若相等，u 就是 LCA。
否则从高位往低位一起跳，只要 fa[u][i] != fa[v][i] 就跳，最终它们的父节点 fa[u][0] 就是 LCA
st 是"向上需要跳的步数"（这里 = 深度差）。
对 st 的每个二进制位：跳 2^i 步，同时用 mx[u][i] 更新最大值。
返回这段跳升路径上的最大边权。
按原始边序输出每条非 MST 边的替换值。MST 边（-1）不输出

fa[v][0]  // v 的父节点
fa[v][1]  // v 向上2^1步 = 父亲的父亲
fa[v][2]  // v 向上2^2步
按 fa[节点][层] 访问：遍历某个节点时，连续读它的一整行（节点 j 的 19 层），定位稳定、高度局部、缓存命中好。
按 fa[层][节点] 访问：若定义成 fa[19][N]，那按"节点"查询时是跨行的（每读一层跳一大段内存），缓存局部性差
这时外层循环是 i（层），内层是 j（节点）‍，这正好是按列写（一层层填），但又保持 fa[节点][层] 的布局——原因是递推 fa[j][i] 依赖 fa[.][i-1]，必须先算完上一层 i-1 的所有节点，才能算第 i 层，所以层数 i 必须放外层。这正是把"节点"放第二维（少的那维）做不到的顺序，因此把节点放第一维、层数放第二维
(dep[v]-dep[u]) & (1<<i) 表示：判断步数 dep[v]-dep[u] 的二进制第 i 位是否为 1
dep[v]-dep[u] 是 v 需要向上爬的总步数。倍增法把"这一大段步数"拆成若干个 2^i 的跳。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ii pair<int,int>
using namespace std;

constexpr int N = 1e6+3;
struct node { int id, u, v, w; } a[N];
bool cmp(node x, node y) { return x.w < y.w; }

int pre[N];
int find(int x) { return x == pre[x] ? x : pre[x] = find(pre[x]); }

vector<ii> G[N];
int dep[N], fa[N][19], mx[N][19];
void dfs(int u, int p) {
    for (int i = 0; i < G[u].size(); i++) {
        int v = G[u][i].first;
        if (p == v) continue;
        dep[v] = dep[u] + 1; fa[v][0] = u; mx[v][0] = G[u][i].second;
        dfs(v,u);
    }
}
int lca(int u, int v) {
    if (dep[u] > dep[v]) swap(u,v);
    for (int i = 0; i < 18; i++)
        if ((dep[v]-dep[u])&(1<<i)) v = fa[v][i];
    if (u == v) return u;
    for (int i = 17; i >= 0; i--)
        if (fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
    return fa[u][0];
}
int ask(int u, int st) {
    int ret = 0;
    for (int i = 0; i < 18; i++)
        if (st&(1<<i)) ret = max(ret,mx[u][i]), u = fa[u][i];
    return ret;
}

int n, m, ans[N];
int main() {
    fast;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        a[i].id = i;
        cin >> a[i].u >> a[i].v >> a[i].w;
    }
    for (int i = 1; i <= n; i++) pre[i] = i;
    sort(a,a+m,cmp);
    for (int i = 0; i < m; i++) {
        int u = find(a[i].u), v = find(a[i].v);
        if (u != v) {
            pre[u] = v; ans[a[i].id] = -1;
            G[a[i].u].emplace_back(a[i].v,a[i].w);
            G[a[i].v].emplace_back(a[i].u,a[i].w);
        }
    }
    dep[1] = 1; dfs(1,0);
    for (int i = 1; i < 18; i++) for (int j = 1; j <= n; j++) {
        fa[j][i] = fa[fa[j][i-1]][i-1];
        mx[j][i] = max(mx[j][i-1],mx[fa[j][i-1]][i-1]);
    }
    for (int i = 0; i < m; i++) if (ans[a[i].id] != -1) {
        int u = a[i].u, v = a[i].v, w = lca(u,v);
        ans[a[i].id] = max(ask(u,dep[u]-dep[w]), ask(v,dep[v]-dep[w]));
    }
    for (int i = 0; i < m; i++)
        if (ans[i] != -1) cout << ans[i] << ' ';
    return 0;
}