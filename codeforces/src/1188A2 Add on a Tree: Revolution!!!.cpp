//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
cnt[x][y]：操作 (x,y) 上累计的权（输出用）。
a[i]：点 i 在所有操作中被累加的权（用容斥调整）。
关键含义：一个操作在 (x,y) 上加 z，那么 x 和 y 作为端点各得 a 增加 z。
d[u]==1（叶子）：sum[u]=fw（父边权），yz[u] 收集自身叶子，a[u]=fw。
非叶子：遍历孩子，记录子树的边权和 sum[u] += w，并收集所有子孙叶子 yz[u]，取前两个叶子 x、y。
容斥修正：为了让 u 的父边权 fw 恰好等于 u 子树内所有边权之和，需要加一个操作在叶 x、y 上，权为 (fw - sum[u])/2。
若 fw - sum[u] 为奇数，或 sum[u]≠fw 却凑不出第二个叶子 y，则无解输出 NO。
这样逐点上推，用"两个叶子路径权"补偿边权差。
核心思想：把每条边权 fw 看作"子树内全部边权之和"，用一个额外叶子间路径操作补足差值，最终所有中间边权由这些路径操作拼出
DFS 从根 rt 开始（rt 取第一个度数 ≠1 的点）。根的特殊性需额外修正：把"除第二棵子树外的所有叶子"与"第二棵子树的一个叶子"建立负操作，抵消多余的计数。
后面还有两段类似的容斥（对 a[i] 的二次修正、以及根度数 >2 时的再调整），最终让每个 a[i] 归零，操作数量 ans 由 cnt 非零项统计

1. for (auto i : yz[v]) yz[u].push_back(i);
把孩子 v 子树中的所有叶子逐个追加到父结点 u 的叶子列表 yz[u] 末尾。作用是汇总 u 整棵子树包含哪些叶子（用于后续根的容斥）。
2. if (!x) x = yz[u].back();
x 初始为 0（表示"还没取到第一个叶子"）。当处理完第一个孩子 v 后，yz[u] 刚被追加，其最后一个元素 yz[u].back() 就是当前刚合并进来的、u 子树里的第一个可用叶子。因为 x 还是 0，所以把它赋给 x。
3. else if (!y) y = yz[u].back();
到第二个孩子（或后续）时 x 已非 0，此时若 y 仍为 0，则把刚追加的最后一个叶子赋给 y
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 1010;

int cnt[N][N], a[N];
void add(int x, int y, int z) {
    if (x > y) swap(x, y);
    cnt[x][y] += z; a[x] += z; a[y] += z;
}

int d[N], sum[N];
vector<int> yz[N];
vector<ii> e[N];
void dfs(int u, int fa, int fw=0) {
    if (d[u] == 1) { sum[u] = fw; yz[u].push_back(u); a[u] = fw; }
    int x = 0, y = 0;
    for (auto [v,w] : e[u]) if (v != fa) {
        dfs(v,u,w);
        for (auto i : yz[v]) yz[u].push_back(i);
        if (!x) x = yz[u].back();
        else if (!y) y = yz[u].back();
        sum[u] += w;
    }
    if ((fw-sum[u])%2 != 0 || (sum[u] != fw && !y)) { cout << "NO\n"; exit(0); }
    add(x,y,(fw-sum[u])/2);
}

int main() {
    fast;
    int n; cin >> n;
    int x, y, z;
    rep(i,n-1) {
        cin >> x >> y >> z;
        e[x].emplace_back(y, z); e[y].emplace_back(x, z);
        d[x]++, d[y]++;
    }
    //只有一条边时直接输出该边作为一次操作
    if (n == 2) { cout << "YES\n1\n1 2 " << e[1][0].second; return 0; }
    int rt = 1;
    rep(i,n) if (d[i] != 1) { rt = i; break; }
    dfs(rt,0);
    int to = yz[e[rt][1].first][0];
    for (int i = 0; i < e[rt].size(); i++) if (i != 1)
        for (auto j : yz[e[rt][i].first]) add(j,to,-a[j]);
    to = yz[rt][0];//根 的第一棵子树或根自身收集的第一个叶子
    for (auto i : yz[e[rt][1].first]) add(i,to,-a[i]);
    if (a[to] && e[rt].size() < 3) { cout << "NO"; return 0; }
    if (e[rt].size() > 2) {//根的分支数 > 2，即根度数 ≥ 3
        //根的第 2 棵子树里取一个叶子 根的第 3 棵子树里取一个叶子
        x = yz[e[rt][1].first][0], y = yz[e[rt][2].first][0];
        add(to,x,-a[to]/2); add(to,y,-a[to]); add(x,y,-a[x]);
    }
    int ans = 0;
    rep(i,n) rep(j,n) if (cnt[i][j]) ans++;
    cout << "YES\n" << ans << '\n';
    rep(i,n) rep(j,n) if (cnt[i][j]) cout << i << ' ' << j << ' ' << -cnt[i][j] << '\n';
    return 0;
}