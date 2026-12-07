//
// Created by Psy.C on 2026/12/6.
//

/**
真正学会的起点..
N=75：点数上限 75（小图）。
K=18：状压位数上限，1<<18 种状态。
v1[N]：第一次 DFS 的访问标记。
n：点数。
e[N][N]：邻接矩阵，e[u][v] 存边权；0 表示无边。
a：一种边权值（后面区分两种边权用）
从点 u 出发，在只保留权值为 a 的边的子图上做 DFS，统计连通块大小。
sz 初始 1（自己），对每个 e[u][v]==a 且未访问的邻居递归累加。
返回连通块大小
v2[]：第二次 DFS 的访问标记。
id[u]：点 u 所属连通块编号。
sz[cnt]：第 cnt 个连通块的大小。
dfs2：在 a 边子图上给连通块打标记，把块内所有点赋 id = cnt，并统计大小 sz[cnt]++

读入点数 n、边数 m、两种边权 a、b。
读入 m 条无向边 (u,v,w)，写进邻接矩阵 e[u][v]=e[v][u]=w
第一次遍历所有点：若未访问，dfs 算其 a 边连通块大小。
若大小 ≥ 4：用 dfs2 给整块编号为 cnt，cnt++。
这部分把大块（≥4）‍先编号（编号 0..dim-1）
dim = cnt：记录"大块"的数量（从 0 编号到 cnt-1）。
清空 v1（准备第二次分类）
再遍历：未被（第一步）编号的块，若大小 < 4，也 dfs2 编号。
所以 cnt 现在 = 大块数 + 小块数 = 总连通块数。dim = 大块数（即 ≥4 的块数）
dp[u][S] 表示：到达点 u，且已进入过的大块集合为 S 的最短距离。0x3f 即 INF（约 1e9）。
起点是点 1，初始状态 S=0，距离 0。
入队元组 (0, 1, 0)（Dijkstra：距离、点、状态）
弹出堆顶（距离最小，注意存的是 -dp，下面解释）。
若状态 (u,S) 已出队过则跳过（防重复）。
否则标记该状态已访问
关于负号：入队时 q.emplace(-dp..., ...) 存负距离，且用大顶堆（默认 priority_queue<tuple<...>> 是最大堆），这样 -dp 最小（即 dp 最大）在堆顶…… 等等，这只在距离都非负时能正确模拟小顶堆。后面验证
遍历所有邻点 v；若无边（e[u][v]==0）跳过。
Sn = S：复制当前状压。
若边权 == b（特殊边）‍，需要额外约束检查：
id[u] == id[v]：u、v 在同一个 a 连通块内——但用 b 边连？说明它们同块却走了特殊边（不合理/作废路径），continue 剪枝。或者题目约定"同块禁止用 b 边"。
id[v] < dim && (S>>id[v]&1)：id[v] < dim 表示 v 属于一个大块（≥4）‍；若状态 S 中已经进入过该大块（S>>id[v] & 1 为真），则不能再次进入（大块不能重复访问），continue。
if (id[u] < dim) Sn |= 1<<id[u];：u 属于大块且我们正离开它穿过 b 边——把 u 所属大块标进状态 S（记为已进入）。
松弛：若经 u 到 v 的新距离更短，更新 dp[v][Sn] 并入队（存负距离）。
这就是带"禁止重复进入大块"约束的状态压缩 Dijkstra：dp[u][S]，S 记录"进入过哪些大块（≥4 的 a 连通块）"
对每个点 i，在所有可能状态 S ∈ [0, 1<<dim) 中取最小 dp，即"从 1 出发到 i，不管经过了哪些大块，最短距离"。*min_element 求数组 dp[i][0..(1<<dim)-1] 的最小值。
逐个输出，" \n"[i==n]：i<n 时输出空格，i==n 时输出换行（三目/下标技巧）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 75, K = 18;

int v1[N], n, e[N][N], a;
int dfs(int u) {
    v1[u] = 1;
    int sz = 1;
    rep(v,n) if (e[u][v] == a && !v1[v]) sz += dfs(v);
    return sz;
}

int v2[N], id[N], sz[N];
void dfs2(int u, int cnt) {
    v2[u] = 1; id[u] = cnt; ++sz[cnt];
    rep(v,n) if (e[u][v] == a && !v2[v]) dfs2(v,cnt);
}

int m, b, cnt, dim, dp[N][1<<K], vis[N][1<<K];
priority_queue<tuple<int,int,int>> q;
int main() {
    fast;
    cin >> n >> m >> a >> b;
    rep(i,m) {
        int u, v, w; cin >> u >> v >> w;
        e[u][v] = e[v][u] = w;
    }
    rep(i,n) if (!v1[i]) if (dfs(i) >= 4) dfs2(i,cnt++);
    dim = cnt; memset(v1,0,sizeof v1);
    rep(i,n) if (!v1[i]) if (dfs(i) < 4) dfs2(i,cnt++);
    memset(dp,0x3f,sizeof dp); dp[1][0] = 0; q.emplace(0,1,0);
    while (!q.empty()) {
        auto [_,u,S] = q.top(); q.pop();
        if (vis[u][S]) continue;
        vis[u][S] = 1;
        rep(v,n) {
            if (!e[u][v]) continue;
            int Sn = S;
            if (e[u][v] == b) {
                if (id[u] == id[v] || id[v] < dim && (S>>id[v]&1)) continue;
                if (id[u] < dim) Sn |= 1<<id[u];
            }
            if (dp[v][Sn] > dp[u][S] + e[u][v]) {
                dp[v][Sn] = dp[u][S] + e[u][v];
                q.emplace(-dp[v][Sn],v,Sn);
            }
        }
    }
    rep(i,n) cout << *min_element(dp[i],dp[i]+(1<<dim)) << " \n"[i==n];
    return 0;
}