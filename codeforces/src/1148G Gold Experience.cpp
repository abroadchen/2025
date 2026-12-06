//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
N：结点/数值上限。
M：筛法范围（数值上限）。
K = 670000：质数个数上限。
B = K/100 = 6700：大质因子组的数量上限（只有出现次数 >100 的质因子才会进 occ 数组）
pr：质数表；ct：质数计数；vis：合数标记；mp[i]：i 的最小质因子；id[i]：质数 i 在 pr 中的下标
未标记 → 是质数，入表 pr，记录最小质因子 mp=自身，id=编号。
内层循环：对每个已得质数 pr[j] 与 i 相乘得合数，标记 vis=1 并记最小质因子 mp[合数]=pr[j]。
if (i%pr[j]==0) break：线性筛核心，保证每个合数只被其最小质因子筛一次，复杂度 O(n)
find：路径压缩查找。!f[x] 为根。
merge：按把 x 的根挂到 y 的根，并累加连通块大小 sz
存无向图边（每条无向边 add 两次），用于 DFS 收集连通块结点
从连通块根节点出发，沿树边收集全部结点到 vc

筛出质数。
bs：全 1（长度 n 的位集，用作"全集"用于取反）。occ：大质因子组的位集。us：未访问标记
对每个 a[i]，不断取最小质因子 p：
vec[id[p]]：质因子 p 出现的位置列表（第 i 个位置）。
pf[i]：a[i] 的所有不同质因子列表。
除尽该质因子 p 后继续。
目的：把每个位置 i 归到它的质因子组里
只对出现超过 100 次的质因子建 bitset occ（取反后 1 表示"不含该质因子的位置"，方便后续求"与某个已知含该质因子点相连之外所有点"的差集）。
小质因子组（≤100）不建 occ，因直接遍历 vec 即可。这就是"根号分治/阈值优化"
从每个未访问点做 BFS。
对当前 x 的每个质因子 p："与 x 共质因子的所有位置"里去掉这两类：小质因子直接遍历清零；大质因子用 bitset 取 &occ，一次性清掉整组。交集 ca = us ∩ 这些不被 p 连接的…。
等一下——注意 ca 初值 = us，然后对每个质因子排除掉"含 x 质因子 p 的点"。这里语义是 ca 存"可能与 x 构成新连通关系的候选点"（即不含共同大质因子外剩余）。实际它是在求与 x 相连（共享质因子）但尚未访问的所有点：对每个 p，保留下 losable，最终 ca 里是共享至少一个质因子 y。

细节：取反的 occ 表示"不含该质因子的位置"，ca &= occ 是"砍掉含该质因子的"——但这里应为 "ca 只保留 = us 中不含 x 质因子 p 的"，配上 us 交集用于候选 y。语义上：ca 就是与 x 共质因子、且未访问的点集合。找到后逐一 BFS 并入并查集相连同。
体会：位集使"找所有与 x 相连的未访问点"从 O(n) 降到 O(n/64)。
若连通块数 ≥ k：直接输出前 k 个根（数量足够）。
否则：把 siz>1 的块按大小降序排序（greater<>()），并尝试用前 i+1 个大块凑够 k 个点：
约束 (i+1)*2 <= k：每块至少取 2 个点，前 i+1 块至少能出 2(i+1) 个。
k <= sum：前 i+1 块总点数够用。
贪心每块先取 2，再用剩余额度 nd 尽量填满大块，最后 DFS 每块取对应个数的点输出。
若都不满足则程序结束（不输出）

rp
只把"出现次数 > 100"的大质因子组给一个紧凑的新编号 tot。因为大质因子的数量远小于质数总数（约 6700 vs 67 万，见常量 B = K/100），如果直接用原始质数下标 id[p] 去索引 occ 数组，会浪费内存；于是用 rp[i] 把这个"稀疏的大质数下标"压缩成"连续的 1..tot 编号"，再用它访问 occ[rp[...]] 和 rp[id[p]]。
rp[id[p]] 把质数下标 id[p] 翻译成它在 occ/pos 里的连续编号
id[p]	质数 p → 在质数表 pr 中的下标
vec[id[p]]	此质因子出现的所有数组位置
pos[tot]	大组编号 tot → 原始质数下标
rp[i]	原始质数下标 i → 压缩后的"大组编号"（正向逆映射，用于访问 occ）‍
occ[tot]	大组 tot 的取值 bitset（取反后 1 表示"不含该质因子的位置"）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 1e5+5, M = 1e7+5, K = 6.7e5, B = K/100;

int vis[M], pr[K+5], ct, mp[M], id[M];
void sieve(int n) {
    for (int i = 2; i <= n; i++) {
        if (!vis[i]) pr[++ct] = i, mp[i] = i, id[i] = ct;
        for (int j = 1; j <= ct && pr[j]*i <= n; j++) {
            vis[pr[j]*i] = 1; mp[pr[j]*i] = pr[j];
            if (i%pr[j] == 0) break;
        }
    }
}

int f[N];
int find(int x) { return !f[x] ? x : f[x] = find(f[x]); }
int sz[N];
void merge(int x, int y) { x = find(x), y = find(y); f[x] = y; sz[y] += sz[x]; }

int to[N<<1], nxt[N<<1], head[N], cnt;
void add(int u, int v) { to[++cnt] = v; nxt[cnt] = head[u]; head[u] = cnt; }

vector<int> vc;
void dfs(int x, int f) {
    vc.push_back(x);
    for (int i = head[x]; i; i = nxt[i])
        if (to[i] != f) dfs(to[i], x);
}

int n, k, a[N], pos[K+5], tot, rp[K+5];
bitset<N> bs, occ[B+5], us;
vector<int> vec[K+5], pf[N];
int main() {
    fast;
    cin >> n >> k; sieve(M-5);
    rep(i,n) bs[i] = 1;
    rep(i,n) cin >> a[i];
    rep(i,n) {
        int t = a[i];
        while (t^1) {
            int p = mp[t]; vec[id[p]].push_back(i); pf[i].push_back(p);
            while (t%p == 0) t/=p;
        }
    }
    rep(i,ct) if (vec[i].size() > 100) {
        pos[++tot] = i; rp[i] = tot;
        for (int x : vec[i]) occ[tot][x] = 1;
        occ[tot] ^= bs;
    }
    rep(i,n) sz[i] = 1; us = bs;
    rep(i,n) if (us[i]) {
        queue<int> q; q.push(i); us[i] = 0;
        while (!q.empty()) {
            int x = q.front(); q.pop();
            bitset<N> ca = us;
            for (int p : pf[x]) {
                if (vec[id[p]].size() <= 100)//小质因子：直接清零
                    for (int y : vec[id[p]]) ca[y] = 0;
                else ca &= occ[rp[id[p]]];//大质因子：位集一次清零
            }
            for (int y = ca._Find_first(); y != ca.size(); y = ca._Find_next(y))
                us[y] = 0, merge(x,y), add(x,y),add(y,x), q.push(y);
        }
    }
    vector<int> ans;
    rep(i,n) if (find(i) == i) ans.push_back(i);//收集所有连通块根
    if (ans.size() >= k) {//连通块数够 k，直接用前 k 个根
        for (int i = 0; i < k; i++) cout << ans[i] << ' ';
        cout << '\n';
    } else {
        vector<ii> cp;
        rep(i,n) if (find(i) == i && sz[i] > 1) cp.emplace_back(sz[i],i);
        ranges::sort(cp, greater<>());//选 >1 大小的块，按大小降序
        int sum = 0;
        for (int i = 0; i < cp.size(); i++) {
            sum += cp[i].first;
            if ((i+1)*2 <= k && k <= sum) {//用前 i+1 个块能否凑够 k 点
                vector<int> v, res;
                int nd = k - (i+1)*2;
                for (int j = 0; j <= i; j++) v.push_back(2);//每块先取 2 个
                for (int j = 0; j <= i; j++) if (nd) {//把剩余 nd 摊到各块
                    if (nd >= cp[j].first-2) v[j] = cp[j].first, nd -= cp[j].first-2;
                    else v[j] += nd, nd = 0;
                }
                for (int j = 0; j <= i; j++) {//从每块 DFS 取 v[j] 个点
                    vc.clear(); dfs(cp[j].second,0);
                    for (int k = 0; k < v[j]; k++) res.push_back(vc[k]);
                }
                for (int x : res)  cout << x << ' ';
                cout << '\n';
                return 0;
            }
        }
    }
    return 0;
}