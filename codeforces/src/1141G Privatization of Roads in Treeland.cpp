//
// Created by Psy.C on 2026/11/30.
//

/**
真正学会的起点..
N = 1e6	点数上限
cmp	降序比较器（用于度数排序）
v[u]	邻接表，存 (邻居, 边id)
ans	最少所需颜色数
f[edge_id]	该条边最终染的颜色编号
in[u]	点 u 的度数
dfs	染色构造函数
当 n == k 时，直接输出 1（只用 1 种颜色），并给每条边染颜色 1。
为什么？若 n==k，要求"删除单色后最多 k 个连通块"。删掉颜色 1 的所有边会把树拆成 n 个单独点 = n 个连通块，而 n==k 恰好满足
读入 n-1 条边（双向邻接），同时统计每个点度数 in[]。
sort(in+1, in+n+1, cmp)：按度数降序排序
度数按降序排好后，in[k+1] 就是第 k+1 大的度数。
这就是颜色数的下界（也是正确答案）。
直观解释：如果要通过删去"单一颜色"的所有边，使连通块 ≤ k 个，那么任何删掉后还能保持的点……更严格的说法是——一棵树中，第 k+1 大的度必须用不同颜色来"切"，因为颜色数必须 ≥ 该度数才能保证无论删哪色，最大那个高权点子图都不会过度分裂。这是这类题的标准结论
dfs(x, fa, res)	从 x 出发，res 是"父边颜色"用的起点避让值
int cnt = 0	给当前点 x 的每个子边分配颜色，从 1 开始
for(auto i : v[x])	遍历 x 的邻居
if (i.first == fa) continue	跳过父节点
if (cnt < ans) cnt++	在颜色数上限 ans 内递增颜色
if (cnt == res && cnt < ans) cnt++	避开父边的颜色 res，若撞到则再 +1（确保与父边不同色）
f[i.second] = cnt	给这条边赋颜色 cnt
dfs(i.first, x, cnt)	递归到子节点，并把当前边颜色作为其"父色"传入
输出最少颜色数 ans。
从节点 1 开始 DFS 染色。
输出每条边（边编号 1..n-1）对应的颜色 f[i]。

这样当 n==k 时会继续执行后续代码，可能出错（此时 n-1 条边仍需读入，但颜色已输出，逻辑混乱）。正确写法应在分支末尾加 return 0;。
sort(in+1, in+n+1, cmp) 副作用：in[] 被排序后，度数数组顺序被打乱，但这里仅用于取 in[k+1]，之后不再用原始度数，所以无碍。
N=1e6 开 vector v[N]：内存较大（每个点是 pair），当 n 接近 1e6 时可能 MLE，需注意空间
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define ii pair<int, int>
using namespace std;

constexpr int N = 1e6;
bool cmp(int x, int y) { return x > y; }

vector<ii> v[N];
int ans, f[N];
void dfs(int x, int fa, int res) {
    int cnt = 0;
    for (auto [fst, snd] : v[x]) {
        if (fst == fa) continue;
        if (cnt < ans) cnt++;
        if (cnt == res && cnt < ans) cnt++;
        f[snd] = cnt;
        dfs(fst,x,cnt);
    }
}

int n, k, x, y, in[N];
int main() {
    fast;
    cin >> n >> k;
    if (n == k) {
        cout << "1\n";
        rep(i,n-1) cout << "1 ";
    }
    rep(i,n-1) {
        cin >> x >> y;
        v[x].emplace_back(y,i); v[y].emplace_back(x,i); in[x]++, in[y]++;
    }
    sort(in+1,in+n+1,cmp);
    ans = in[k+1];
    cout << ans << '\n';
    dfs(1,0,0);
    rep(i,n-1) cout << f[i] << ' ';
    return 0;
}