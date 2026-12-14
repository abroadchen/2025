//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
树以 1 为根 DFS，得到每个结点子树的 DFS 区间 [pre[x], dfn[x]]。
每个 DFS 位置 i 对应 c_i = 该点权值 a 的树上前缀和，d_i = 该点权值 b 的树上前缀和（后取绝对值）。
操作：tp=1 对 x 的整棵子树内某个权值加 y → 对区间 [pre[x], dfn[x]] 每个 c_i += y。
询问：对子树区间 max |c_i| * d_i。
由于子树区间加 + 区间最大值，用分块：整块打 inc 标记，散块暴力修改；块内查询利用 |c_i + inc|·d_i，因 d_i 非负，拆成 c+d 与 -c-d 两棵树（凸包）取 max
pre[x] 子树起点，dfn[x] 子树终点。
a[x] += a[fa] 使 a[i] 变成从根到该点的前缀和（而非点权），这样"子树区间加法某数"等同于对路径加权值——这是按题面"子树上所有点"被映射为区间的标准手法
块大小 m≈√n，bo[o] 管理第 o 块的 [l,r]。
c[i]=a[ver[i]]：第 i 个时间戳的 a 前缀和；d[i]=|b|

w:栈顶; t:查询指针; h:凸包下标栈; inc:块懒标记; num:排序后下标

chk：二维向量叉积，判断三点方向，用于构建下凸壳（保留使路线保持逆时针/凸的拐点）。
add(i)：新点 (x[i],y[i]) 入凸包；while 循环把破坏凸性的栈顶弹出（叉积 ≥0 说明三点共线或凹陷，弹掉）。叉积符号决定保留的是上凸还是下凸壳。
qry()：因为块内按 d 排序、点构成凸包，用指针 t 单调右移求 max(x·inc + y)——这是斜率 = -inc 的直线切凸包求最大截距，即凸包上的线性函数最大点（下凸壳 + 单调 inc 增时用双指针优化）。
build()：块内每个元素生成点 (x=d_i, y=c_i·d_i)，插入凸包。注意块内是"按 d 排序后依次 add"，保证凸包构建有序。
init()：把块内下标拷入 num，按 d 升序排序后 build()
bloo 结构体与此完全对称，只是
即处理 c+inc<0 的一侧（绝对值取负后取反），用来求 max |c+inc|·d 的另一半
散块直接改 c[i] 并 build() 重建凸包（因为点 y 依赖 c）。
整块只改 inc 标记，查询时凸包点不变、斜率 -inc 变，走 qry()
散块直接算 abs(c_i+inc)·d_i 枚举即可。
整块：bo.o.qry() 得 max{ (c+inc)d }（正向 max），boo.o.qry() 得 max{ -(c+inc)d } = -min{(c+inc)d}；两者取 max 即 max |c+inc|·d
read(tp); read(x) 在 tp==2 时 read(y) 被跳过（因为先读了 x 后，tp==1 分支才读 y）——逻辑正确。
*/

#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; ++i)
#define ll long long
using namespace std;

constexpr int N = 2e5+5, M = 505;
constexpr ll INF = 1e18;
struct node { int x, y; };

int n, m, c[N], d[N];
int cmp(const int &q, const int &w) { return d[q] < d[w]; }
struct blo {
    int w, t, h[M], inc, l, r, num[M];
    ll x[M], y[M];
    ll chk(ll x1, ll y1, ll x2, ll y2) { return x1*y2-x2*y1; }
    void add(int i) {
        for (; w-1 >= t && chk(x[h[w]]-x[h[w-1]],y[h[w]]-y[h[w-1]],
            x[i]-x[h[w]],y[i]-y[h[w]]) >= 0; w--) {}
        h[++w] = i;
    }
    ll qry() {
        for (; w-1 >= t && x[h[t]]*inc+y[h[t]] <= x[h[t+1]]*inc+y[h[t+1]]; t++) {}
        return x[h[t]]*inc+y[h[t]];
    }
    void build() {
        t = 1; w = 0;
        assert(r <= n); assert(r-l <= m);
        rep(i,0,r-l) x[i] = d[num[i]], y[i] = 1ll*c[num[i]]*d[num[i]], add(i);
    }
    void init() {
        assert(r <= n); assert(r-l <= m); assert(m < M);
        rep(i,l,r) num[i-l] = i;
        sort(num,num+r-l+1,cmp);
        build();
    }
} bo[M];

int cmp2(const int &q, const int &w) { return -d[q] < -d[w]; }
struct bloo {
    int w, t, h[M],inc, l, r, num[M];
    ll x[M], y[M];
    ll chk(ll x1, ll y1, ll x2, ll y2) { return x1*y2-x2*y1; }
    void add(int i) {
        for (; w-1 >= t && chk(x[h[w]]-x[h[w-1]],y[h[w]]-y[h[w-1]],
            x[i]-x[h[w]],y[i]-y[h[w]]) >= 0; w--) {}
        h[++w] = i;
    }
    ll qry() {
        for (; w-1 >= t && x[h[t]]*inc+y[h[t]] <= x[h[t+1]]*inc+y[h[t+1]]; t++) {}
        return x[h[t]]*inc+y[h[t]];
    }
    void build() {
        t = 1, w = 0;
        assert(r <= n); assert(r-l <= m);
        rep(i,0,r-l) x[i] = -d[num[i]], y[i] = -1ll*c[num[i]]*d[num[i]], add(i);
    }
    void init() {
        assert(r <= n); assert(r-l <= m); assert(m < M);
        rep(i,l,r) num[i-l] = i;
        sort(num,num+r-l+1,cmp2);
        build();
    }
} boo[M];

int nxt[N<<1], v[N<<1], head[N], cnt;
void add(int x, int y) { nxt[++cnt] = head[x]; head[x] = cnt; v[cnt] = y; }

int pre[N], ver[N], tim, a[N], b[N], dfn[N];
void dfs(int x, int fa) {
    pre[x] = ++tim; ver[tim] = x; a[x] += a[fa]; b[x] += b[fa];
    for (int i = head[x]; i; i = nxt[i])
        if (v[i] != fa) dfs(v[i],x);
    dfn[x] = tim;
}

int bm;
void init() {
    m = sqrt(n);
    rep(i,1,n) c[i] = a[ver[i]], d[i] = b[ver[i]];
    bo[0].l = 1; bo[0].r = m-1; bm = n/m;
    for (int i = m; i <= n; i += m) bo[i/m].l = i, bo[i/m].r = i+m-1;
    bo[bm].r = n;
    rep(o,0,bm) {
        boo[o].l = bo[o].l, boo[o].r = bo[o].r;
        bo[o].init(), boo[o].init();
    }
}

void chkmax(ll &x, ll y) { if (y > x) x = y; }
void inc(int l, int r, int v) {
    if (l/m == r/m) {
        rep(i,l,r) c[i] += v;
        bo[l/m].build(), boo[l/m].build();
        return;
    }
    rep(i,l,bo[l/m].r) c[i] += v; bo[l/m].build(), boo[l/m].build();
    rep(i,bo[r/m].l,r) c[i] += v; bo[r/m].build(), boo[r/m].build();
    rep(i,l/m+1,r/m-1) bo[i].inc += v, boo[i].inc += v;
}
ll qry(int l, int r) {
    ll ans = -INF;
    if (l/m == r/m) {
        rep(i,l,r) chkmax(ans,1ll*abs(c[i]+bo[l/m].inc)*d[i]);
        return ans;
    }
    rep(i,l,bo[l/m].r) chkmax(ans,1ll*abs(c[i]+bo[l/m].inc)*d[i]);
    rep(i,bo[r/m].l,r) chkmax(ans,1ll*abs(c[i]+bo[r/m].inc)*d[i]);
    rep(i,l/m+1,r/m-1) chkmax(ans,bo[i].qry()), chkmax(ans,boo[i].qry());
    return ans;
}

template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}

int q;
int main() {
    fast;
    read(n); read(q);
    int x, tp, y;
    rep(i,2,n) { read(x); add(x,i); add(i,x); }
    rep(i,1,n) read(a[i]);
    rep(i,1,n) read(b[i]);
    dfs(1,0);
    rep(i,1,n) b[i] = abs(b[i]);
    init();
    while (q--) {
        read(tp); read(x);
        if (tp == 1) {
            read(y); inc(pre[x],dfn[x],y);
        } else cout << qry(pre[x],dfn[x]) << '\n';
    }
    return 0;
}