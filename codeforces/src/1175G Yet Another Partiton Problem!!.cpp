//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
李超线段树 X	维护「直线集合」求某 x 处的最小值（配合斜率/截距线段插入）
线段树 Y	维护「区间赋值类 dp」的查询（用于把结果写回 dp 表）
笛卡尔树 ls/rs	由 a[] 用单调栈建出的笛卡尔树（大根堆 + BST），用于划分子问题
dp[m][i]	把前 i 个位置分成 m 段（每段代价=段内 max × 段长类）的最优 DP
solve(k,u,l,r)	在笛卡尔树子树区间上做「合并子线段树 + 转移」的分治
这本质是 "把数组切成 m 段，段价值依赖段内最大值" 的斜率优化 DP，用 CDQ/线段树分治 + 李超树 把原本 O(n²) 的转移压到近 O(n log² n)
直线 y = k*x + b（这里是 k=-(u-1), b=dp[k][u-1] 之类）。李超树在节点上存"当前区间里最优的直线"，qry 在沿路径的各个节点取 min。
这是可合并李超树（类似线段树合并），为了在 CDQ 分治求解时把子区间的直线集合合并给父节点。
·：初值 {inf,inf} 表示"无直线"
solve 递归过程是在笛卡尔树区间 [l,r]（以 u 为最大值）内，把所有可能切分点转移进李超树再查询最优值
单调递减栈建大根笛卡尔树：每个节点 u 是其区间最大值，左子树在下标左边、右子树在下标右边；
利用笛卡尔树把"区间最大值类"转移天然地分治：以最大值为段尾的分割。
子树里所有可能的"上一段结束位置"生成直线 {k=-(u-1), b=dp[k][u-1]}；
对当前段尾（下标 u、价值依赖 a[u]）查询最优；
结果通过 Y 写回 dp[k+1][*]。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define ll long long
#define mid ((l+r)>>1)
using namespace std;
template <typename T>
void chkmax(T &a, const T &b) { if (b > a) a = b; }

constexpr int N = 2e4+10, M = N*20, inf = 1e9+10;
struct node {
    ll k, b;
    ll operator[](ll x) const { return k*x+b; }
};
struct tree {
    int cnt, ls[M], rs[M];
    node s[M];
    int init() {
        int u = ++cnt; ls[u] = rs[u] = 0, s[u] = {inf,inf};
        return u;
    }
    void upd(int &p, int l, int r, int L, int R, node x) {
        if (x.k == inf) return;
        if (!p) p = init();
        if (L <= l && r <= R) {
            if (x[mid] < s[p][mid]) swap(s[p],x);
            if (l == r) return;
            if (x[l] < s[p][l]) upd(ls[p],l,mid,L,R,x);
            if (x[r] < s[p][r]) upd(rs[p],mid+1,r,L,R,x);
            return;
        }
        if (L <= mid) upd(ls[p],l,mid,L,R,x);
        if (R > mid) upd(rs[p],mid+1,r,L,R,x);
    }
    ll qry(int p, int l, int r, int x) {
        if (!p) return inf;
        if (l == r) return s[p][x];
        return min(s[p][x],x<=mid?qry(ls[p],l,mid,x):qry(rs[p],mid+1,r,x));
    }
    int uni(int x, int y, int l, int r) {
        if (!x || !y) return x|y;
        upd(x,l,r,l,r,s[y]);
        ls[x] = uni(ls[x],ls[y],l,mid), rs[x] = uni(rs[x],rs[y],mid+1,r);
        return x;
    }
} X, Y;

int ls[N], rs[N], rt[N], dp[110][N], a[N], Rt, n;
void solve(int k, int u, int l, int r) {
    if (l > r) return;
    solve(k,ls[u],l,u-1), solve(k,rs[u],u+1,r);
    rt[u] = rt[ls[u]];//合并左子树的直线集合
    //插入"从切点 u-1 转移"的直线
    if (u > 1) X.upd(rt[u],1,N-10,1,N-10,{-(u-1),dp[k][u-1]});
    int res = X.qry(rt[u],1,N-10,a[u]);//查询以 a[u] 为段尾最大值的最优
    Y.upd(Rt,1,n,u,r,{a[u],res});//把这个转移写进线段树 Y
    rt[u] = X.uni(rt[u],rt[rs[u]],1,N-10);//合并右子树直线
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int m, st[N], top, mp[N];
int main() {
    fast;
    X.s[0] = Y.s[0] = {inf,inf};
    n = rd(), m = rd();
    rep(i,n) {
        a[i] = rd();
        while (top && a[st[top]] < a[i]) ls[i] = st[top--];
        if (top) rs[st[top]] = i;
        st[++top] = i;
    }
    rep(i,n) mp[ls[i]] = mp[rs[i]] = 1;
    int rt = 0;
    rep(i,n) if (!mp[i]) rt = i;
    int mx = 0;
    rep(i,n) chkmax(mx,a[i]), dp[1][i] = mx*i;
    rep(i,m-1) {
        X.cnt = 0, Y.cnt = 0;
        solve(i,rt,1,n);
        rep(j,n) dp[i+1][j] = Y.qry(1,1,n,j);
    }
    cout << dp[m][n] << '\n';
    return 0;
}