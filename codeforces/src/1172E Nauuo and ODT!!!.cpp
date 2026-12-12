//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
_p[u] 是点 u 的 DFS 序(映射后的下标);
在 BIT 的 _p[u] 位置 +x(通常 x=+1 或 −1),沿 BIT 向上累加;
if(u) 防 u=0;
作用:记录"某颜色是否覆盖点 u"——覆盖则在该位置 +1,撤掉则 −1
点 u 子树在 DFS 序上占据区间 [ _p[u], _p[u]+sz[u]-1 ](子树所有节点 DFS 序连续);
BIT 前缀和:区间计数 = query(右端点) − query(左端点−1);
所以返回子树区间内被染色的点数;
该值用于后面算"平方贡献",因为同色点对贡献往往 ∝ 点数。
标准轻重链剖分第一遍:
sz[u] = 子树节点数;
fa[u] = 父亲;
遍历孩子,累加 sz,并记录重儿子 son[u](子树最大的儿子)
_p[u]=++cnt 赋予 DFS 序,vv[cnt]=u 反查。
重儿子与当前点同链(tp 不变);轻儿子新开一条链(tp[v]=v)。
g[u]:目前不属于 u 的重儿子的"所有轻儿子子树大小平方和"。它是后面增量维护的关键基数
st[tp[u]](即 #define S st[tp[u]]):当前链上已被染成当前颜色的点的 DFS 序集合(STL set);
col[u]:点 u 是否被染成当前颜色
从点 u 出发,沿重链向上跳,找"当前颜色在该链上占据的最浅(最先)位置",然后以某个点为根,统计它子树内同色点数的平方并返回。逻辑:
若 u 未染,返回 0;
当链顶上方没有更早的染色点时,沿 fa 继续向上跳到链顶的父亲(col[fa[tp[u]]] 判断;若父亲已染就上去,否则就地停在链顶);
用 S 里 _p[u] 之前的最近点,vv 还原成节点,得到新的根 u;
qry(u) 求该根子树内同色点总数,其平方作为贡献
点 u 的总贡献 ≈ 自己轻儿子平方和 + 父亲侧链贡献 + 重儿子侧链贡献。这是一个"把各类贡献拆解"的公式。(其中 chk(fa[u])/chk(son[u]) 在越界时各自返回 0。)
now = -chk2(q):先扣掉改变前 q 的贡献;
x:某种"要新增的同色点数量"分母估算(BIT 与 h);
把该点加入对应颜色 BIT(upd(q,x))、从 set 移除、标记 col[q]=1;
沿链更新 h/g/z(记录"链上增减量"),
最后 return now + chk(q):加回新的贡献。
关键:这个函数用增量(差分)更新贡献,而不是每次全量重算
与 _01 镜像:把点从颜色中减去(upd(q,-x)),更新 set/col,沿链反向修改 h/g/z,最后用 chk2 加回新贡献。
_01 与 _10 正好是对称的"染 / 删"操作,配合 chk/chk2 实现增量答案维护。
建树、第一次 DFS(求 sz/fa/son)与第二次 DFS(剖分 DFS 序、链顶);
离线把所有颜色修改拆成"第 t 时刻在颜色 x 上 加点(+1)/删点(−1)"事件(node{t,p,o},o 表示加或删);
初始化所有"相关"状态;
对每个颜色,按时间依次应用 _10/_01,把增量答案累加到 ans[t] 对应时刻;
输出 ans 前缀和(因为答案是在时间轴上累积的)。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); i++)
#define ll long long
using namespace std;

constexpr int N = 4e5+5;

struct node { int t, p, o; };

int _p[N], n, c[N];
void upd(int u, int x) { if (u) for (int i = _p[u]; i <= n; i += i&-i) c[i] += x; }

int sz[N];
int qry(int u) {
    int s = 0;
    if (!u) return 0;
    for (int i = _p[u]+sz[u]-1; i; i -= i&-i) s += c[i];//前缀 [1, _p[u]+sz[u]-1]
    for (int i = _p[u]-1; i; i -= i&-i) s -= c[i];//减去前缀 [1, _p[u]-1]
    return s;
}

int fa[N], son[N];
vector<int> e[N];
void dfs(int u, int f) {
    sz[u] = 1, fa[u] = f;
    for (int v : e[u]) if (v != f) {
        dfs(v, u);
        sz[u] += sz[v];
        if (sz[v] > sz[son[u]]) son[u] = v;
    }
}

ll pf(int x) { return 1ll*x*x; }
int cnt, vv[N], tp[N];
ll g[N];
void DFS(int u, int f) {
    _p[u] = ++cnt; vv[cnt] = u;
    if (son[u]) tp[son[u]] = tp[u], DFS(son[u],u);//重儿子继承链顶
    for (int v : e[u])
        if (v != f && v != son[u])
            tp[v] = v, DFS(v,u), g[u] += pf(sz[v]);//累加轻儿子子树大小的平方
}

set<int> st[N];
#define S st[tp[u]]
bool col[N];
ll chk(int u) {
    if (!col[u]) return 0;
    while (S.empty() || *S.begin() > _p[u]) {
        if (col[fa[tp[u]]]) u = fa[tp[u]];
        else { u = tp[u]; break; }
    }
    if (!S.empty() && *S.begin() < _p[u])
        u = vv[1+*--S.lower_bound(_p[u])];
    return pf(qry(u));
}
ll chk2(int u) { return g[u]+chk(fa[u])+chk(son[u]); }

int h[N], z[N];
ll _10(int q) {
    ll now = -chk(q);
    int x = qry(son[q])+h[q]+1; upd(q,-x);
    int u = q;
    while (S.empty() || *S.begin() > _p[u]) {
        int t = tp[u];
        h[fa[t]] -= x, g[fa[t]] += pf(z[t]-x)-pf(z[t]), z[t] -= x;
        if (col[fa[t]]) u = fa[t];
        else { u = t; break; }
    }
    if (!S.empty() && *S.begin() < _p[u]) u = vv[1+*--S.lower_bound(_p[u])];
    if (fa[u]) upd(fa[u],x);
    st[tp[q]].insert(_p[q]), col[q] = 0;
    return now+chk2(q);
}
ll _01(int q) {
    ll now = -chk2(q);
    int x = qry(son[q])+h[q]+1; upd(q,x);
    st[tp[q]].erase(_p[q]), col[q] = 1;
    int u = q;
    while (S.empty() || *S.begin() > _p[u]) {
        int t = tp[u];
        h[fa[t]] += x, g[fa[t]] += pf(z[t]+x)-pf(z[t]), z[t] += x;
        if (col[fa[t]]) u = fa[t];
        else { u = t; break; }
    }
    if (!S.empty() && *S.begin() < _p[u]) u = vv[1+*--S.lower_bound(_p[u])];
    if (fa[u]) upd(fa[u],-x);
    return now+chk(q);
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int q, a[N];
vector<node> b[N];
ll ans[N];
int main() {
    fast;
    n = rd(); q = rd();
    rep(i,n) a[i] = rd();//读入点权(颜色)
    for (int i = 2, u, v; i <= n; i++) {//读树边
        u = rd(); v = rd();
        e[u].push_back(v); e[v].push_back(u);
    }
    dfs(1,0); tp[1] = 1; DFS(1,0);//两次剖分
    rep(i,n) b[a[i]].push_back({0,i,1});//初始颜色 → 事件(时间0,加点)
    rep(i,q) {//读每个修改
        int p = rd(), x = rd();
        if (a[p] != x) {
            b[a[p]].push_back({i,p,0});//旧颜色在这个时刻删除点 p
            b[x].push_back({i,p,1});//新颜色在这个时刻添加点 p
            a[p] = x;
        }
    }
    rep(i,n) b[a[i]].push_back({q+1,i,0});//结束时把点移出(收尾)
    //初始化:所有点都视为"当前处理颜色"?
    rep(i,n) upd(i,1), h[i] = sz[i]-sz[son[i]]-1, col[i] = 1;
    rep(i,n) if (tp[i] == i) z[i] = sz[i];
    rep(i,n) for (auto x : b[i])//遍历每个颜色的所有事件
        ans[x.t] -= x.o ? _10(x.p) : _01(x.p);//按事件时刻累加增量
    cout << ans[0] << '\n';
    rep(i,q) ans[i] += ans[i-1], cout << ans[i] << '\n';//前缀和恢复每个时刻答案
    return 0;
}