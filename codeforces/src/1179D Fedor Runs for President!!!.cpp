//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
dp[x] 表示：在 x 的子树里，选一条"链/路径"的最优方案（把某条路径上的边从子树中"扣除"后，剩余子树的某种代价最小化）。每次转移：从子树 v 的路径延伸上来，覆盖 sz[x]-sz[v] 个节点（x 自己 + 其他分支），其平方是拓展的代价。这实际是 "最小化去掉一条路径后剩余部分的平方和" 类问题。
关键在 chkmin(ans, con[top].second + V[i].second + 2*con[top].first*V[i].first + sqr(n))。这里 V[i] = (sz, dp - 2n*sz + sz²)，把交叉项 2 * sz_a * sz_b 提取出来后，对给定 Key = -2*sz_b，需要找使 sz_a * Key + dp_a 相关项 最小的 a——这是经典的斜率最值查询。
维护的凸包 con 中元素是 (sz_a, dp_a - 2n·sz_a + sz_a²)，K 函数算两点的斜率。当新点的 -2*sz 变大时，队头不再最优就弹出——这就是斜率单调 + 队头弹出的单调队列凸包优化
遍历所有儿子，先递归算它们的 sz 和 dp。
V 里每个元素 (v轴的坐标 sz_v, 纵坐标 dp_v - 2n·sz_v + sz_v²)
dp[x] 初值把整棵子树当一条链；再尝试从每个儿子延伸路径，取最小。
-2*V[i].first 是查询斜率，K(con[top],con[top-1]) 是凸包上两点间斜率。斜率优化保证：当查询斜率单调变化时，用单调队列队头弹出 + 队尾插入（维护凸包）可在 O(1) 摊还完成每次查询
(sqr(n) - ans)/2 + n(n-1)/2 —— 用 ans（最优两路径合并代价）反推出最终要求的某种计数。这一行正是把"最优代价"转换成题面所问结果的关键，
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
#define ii pair<int, ll>
using namespace std;

template<typename T, typename S>
void chkmin(T &x, S y) { if (y < x) x = y; }

constexpr int N = 5e5+5;
struct node { int t, nxt; } e[N<<1];
int head[N], cnt;
void add(int f, int t) {
    e[++cnt] = {t,head[f]}; head[f] = cnt;
    e[++cnt] = {f,head[t]}; head[t] = cnt;
}
#define sqr(x) (1ll*(x)*(x))
inline double K(ii a, ii b) { return 1.0*(b.second-a.second)/(b.first-a.first); }

int sz[N], n;
ll dp[N], ans = 1e18;
void dfs(int x, int fa) {
    vector<ii> V; sz[x] = 1;
    for (int i = head[x]; i; i = e[i].nxt) if (e[i].t != fa) {
        dfs(e[i].t,x);
        V.emplace_back(sz[e[i].t],dp[e[i].t]-2ll*n*sz[e[i].t]+sqr(sz[e[i].t]));
        sz[x] += sz[e[i].t];
    }
    dp[x] = sqr(sz[x]);
    for (int i = head[x]; i; i = e[i].nxt) if (e[i].t != fa)
        chkmin(dp[x],dp[e[i].t]+sqr(sz[x]-sz[e[i].t]));
    if (V.empty()) return;//叶子，没有合并可做
    ranges::sort(V);//按 sz 排序（斜率优化的横坐标需单调递增）
    vector<ii> con; con.push_back(V[0]);//凸包容器，初始一个点
    int top = 0;
    for (int i = 1; i <= V.size()-1; ++i) {
        // ① 队头弹出：当前要插入的点作为"查询横坐标 -2*sz_i"，
        //    若"队头"不再是极小值（斜率条件不满足），就弹出队头
        while (top && K(con[top],con[top-1]) > -2*V[i].first) --top, con.pop_back();
        chkmin(ans,con[top].second+V[i].second+2ll*con[top].first*V[i].first+sqr(n));
        if (V[i].first == V[i-1].first) continue;//横坐标相同，不能加入凸包（斜率非法），跳过
        // ② 维护下凸包：若新点使队尾斜率不满足"凸性"，弹出队尾
        while (top && K(con[top],con[top-1]) >= K(con[top-1],V[i])) --top, con.pop_back();
        con.push_back(V[i]); ++top;//新点入队
    }
}

template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}
template<typename T,typename... Args>
void read(T& t,Args&... args) {
    read(t); read(args...);
}

int main() {
    fast;
    read(n);
    int x, y;
    for (int i = 1; i <= n-1; ++i) read(x, y), add(x,y);
    dfs(1,0); chkmin(ans,dp[1]);//整棵树只从根一条链的情况
    ll res = (sqr(n)-ans)/2+1ll*n*(n-1)/2;
    cout << res;
    return 0;
}