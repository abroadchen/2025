//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
int mx[N][M];                 // mx[x][j]: 子树 x 中第 j 个字符的最优计数值
int dep[N], fa[N];            // 深度、父节点
int b[N], bc[N][M], to[N];    // b: 所属"链顶"; bc: 链内字符计数; to: 链归属的父
vector<int> e[N], eg[N];      // e: 原树边; eg: 压缩后的"链"树
bool tag;                     // 存在深度不相同叶子 → 无解
mx[x][j]:以 x 为根的子森林中字符 j 的最优计数值(压缩后)。
d:所有叶子应到达的统一深度
记录 dep(用 1 索引 fa[1]=0)。
若当前子树是"链"(从分支点 u 到 x 路径上每个节点度=2),把整条链压缩成一个"超节点",bc[x] 统计链上各字符出现次数,链顶记为 x。
这样把原树压成只有分叉点组成的压缩树 eg。
同时检测叶子深度是否一致(tag)
后序遍历压缩树。
mx[x][j] = 从 x 出发、向下选一条最优链,字符 j 能取到的最大数量(取 max)。
get(x) = Σ mx[x][j]:x 子树里"某条叶子路径"总共覆盖的字符总数。
约束:get(x) ≤ d - dep[x](这条路径长度有限)——若超过说明必有无解 flg[x]=1
每次把节点 a 的字符改为 bb,先撤销旧字符的链计数、加上新字符。
然后只重算受影响路径上各分支点的 mx(从 a 所在链顶沿 to 上溯到根),每次取两个孩子中字符计数的 max。
同步维护 flg(是否超长度约束)与 cnt(无解分支点计数)。
这是使多轮更新 O(链长度 × 26) 的懒更新关键。
若原本就深度不一致(tag)或有任何分支点超长(cnt>0)→ 无解 "Fou"。
否则可行 "Shi",并计算一个最优赋权和:
剩余可分配的"灵活位数" res = d - get(1) - 1。
每个字符 j 贡献 (j+1) * (mx[1][j] + res) 的权值(因为可以把多余的 res 位都堆给字符权值,贪心全给最大权字符…… 此处代码把 res 均分语义化简)
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
#define ll long long
using namespace std;

constexpr int N = 15e4+5, M = 26;

int mx[N][M];
inline int get(int x) {
    int res = 0;
    rep(i,M) res += mx[x][i];
    return res;
}

int dep[N], fa[N], d = -1, b[N], bc[N][M], to[N];
vector<int> e[N], eg[N];
bool tag;
char c[N];
void build(int x, int u) {
    dep[x] = dep[fa[x]] + 1;
    if (e[x].empty()) {//叶子
        if (d == -1) d = dep[x];
        else if (d != dep[x]) tag = 1;//深度不同 → 无解
    }
    if (x != u && e[x].size() != 1) {//分支点:形成一条"链"
        for (int i = x; i != u; i = fa[i]) {
            b[i] = x;//链顶
            if (c[i] != '?') bc[x][c[i]-'a']++;
        }
        eg[u].emplace_back(x), to[x] = u;//链接回父分支点
    }
    for (int y : e[x]) build(y,e[x].size()==2 ? x : u);
}

bool flg[N];
int cnt;
void dfs(int x) {
    for (int y : eg[x]) {
        dfs(y);
        rep(j,M) {
            int v = mx[y][j] + bc[y][j];
            mx[x][j] = max(mx[x][j],v);
        }
    }
    if (get(x) > d-dep[x]) flg[x] = 1, cnt++;
}

int n, q, a;
char bb;
int main() {
    fast;
    cin >> n >> q;
    for (int i = 2; i <= n; i++) cin >> fa[i] >> c[i], e[fa[i]].emplace_back(i);
    build(1, 1);
    if (!tag) dfs(1);
    while (q--) {
        cin >> a >> bb;
        int x = b[a];//a 所在的链顶
        if (c[a] != '?') bc[x][c[a]-'a']--;
        c[a] = bb;
        if (c[a] != '?') bc[x][c[a]-'a']++;
        for (; x != 1; x = to[x]) {//沿链结构向上更新受影响分支点
            int f = to[x], y = 0;
            for (int i : eg[f]) if (i != x) y = i;//找"另一个孩子"
            rep(i,M) {
                int l = mx[x][i]+bc[x][i], r = mx[y][i]+bc[y][i];
                mx[f][i] = max(l,r);
            }
            if (get(f) > d-dep[f]) { if (!flg[f]) flg[f] = 1, cnt++; }
            else if (flg[f]) flg[f] = 0, cnt--;
        }
        if (tag || cnt) cout << "Fou\n";
        else {
            int res = d-get(1)-1;
            ll ans = 0;
            rep(i,M) ans += 1ll*(i+1)*(mx[1][i]+res);
            cout << "Shi " << ans << '\n';
        }
    }
    return 0;
}