//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
g[u]：u 的子节点列表（邻接表）。
k：整个树的叶子节点总数。
dp[u] 表示"以 u 为根的子树中，要保证 u 最终结果非零（即 u 拿到"赢"）所需的最少叶子数"。
f[u]：节点类型标记（0/1）
若 u 是叶子（无子节点）：叶子计数 k++，dp[u]=1（一个叶子即可满足），返回
若 u 是 max 节点（f[u]=1），先把 dp 初始化为极大值，后面取子节点 dp 的最小值
递归子树后合并：
max 节点（f[u]=1）：为了保守，需要保证所有子路径都"赢"，所以取所有子 dp 的最小值作为所需最少叶子（最弱的一支决定上限）。
sum / min 节点（f[u]=0）：所有子节点的 dp 相加

读入节点数 n
读入每个节点的类型标记 f[i]（0 或 1）
从第 2 个节点起，读入每个节点的父节点 a，建边：g[a] 新增子节点 i。树的根为 1
从根 dfs，得到叶子数 k 和 dp[1]。最终答案 k - dp[1] + 1：表示要保证根节点"赢"时，至少让 dp[1] 个叶子达到某种条件，则剩下 k - dp[1] + 1 个叶子是可"输"的数量上限 +1，即答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 3e5+5, inf = 0x3f3f3f3f;

vector<int> g[N];
int k, dp[N], f[N];
void dfs(int u) {
    if (!g[u].size()) { ++k; dp[u] = 1; return; }
    if (f[u]) dp[u] = inf;
    for (int i = 0, len = g[u].size(); i < len; ++i) {
        int v = g[u][i]; dfs(v);
        if (f[u]) dp[u] = min(dp[u], dp[v]);
        else dp[u] += dp[v];
    }
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int main() {
    fast;
    int n = rd();
    for (int i = 1; i <= n; ++i) f[i] = rd();
    for (int i = 2, a; i <= n; ++i) { a = rd(); g[a].push_back(i); }
    dfs(1);
    cout << k-dp[1]+1 << '\n';
    return 0;
}