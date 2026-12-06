//
// Created by Psy.C on 2026/12/6.
//

/**
真正学会的起点..
SGT（普通线段树）‍：维护每个数值 x 最近出现的位置，用于"找当前所有出现位置 ≥ z 且值 < x 的最小下标"。
可持久化线段树（主席树）‍：用于支持"版本回退 + 区间懒标记"的求和，rt[x][t] 里存的是"数值 x 在时间 t 的版本树"。
单调栈 / 双向链表思想：add 里用 al/ar（待处理区间）配合循环逐个弹出，累计贡献
数组大小为 4 倍，存树节点区间内的最小值（即"区间内各值最近出现位置的最小值"）
父节点 = 左右孩子最小值
x 为要更新的值域下标，y 为它新的最近位置。
递归到叶子（值域位置 x），把它置为 y。
递归后用 push_up 更新祖先最小值。
作用：值 x 这次出现在当前时刻，把它的"最近位置"更新为当前时刻。因为每个值只保留最晚一次出现，所以是单点覆盖
在值域 [l,r] 里找第一个"最近位置 < x"的值。
若整段最小值都不小于 x，说明这段所有值的最近位置都 ≥ x，没有满足条件者 → -1。
否则叶子即答案（该值的下标）。
优先往左子树找（找最小的），左子树没有再找右子树。
用途：配合 add 里的单调弹出，找"当前值域里最近位置 < 某阈值 z 的那个数"，直到把该数对应区间切分完

cnt：动态分配的节点总数（每个版本更新最多新建一条链，所以开 N<<6 足够）。ls/rs 是每个主席树节点的左右孩子下标
创建一棵全 0 的初始化树（初始版本）。这是 rt[x][0] 等版本的基础根
s0/s1：该节点区间内已下发到子树的实际累加值（两部分）。
t0/t1：该节点上挂着的懒标记（还没有下发给子树的部分）。
之所以是 0/1 两套，是为了支持 query 时带参数 k 的双系数累计（见下文），可理解为同时维护两类贡献
每次更新新建一个节点 u，先完整拷贝旧节点 rt 的全部字段（可持久化的关键：旧版本不被破坏）。
若区间完全覆盖 [L,R]：只把懒标记 t0/t1 叠加，不真正往叶子传递（惰性），返回 u。
否则（部分覆盖）：把本次更新在当前节点覆盖到的部分长度 min(r,R)-max(l,L)+1 直接累加进 s0/s1（这一步把"已确定贡献"提前算好），然后递归更新左右孩子。
返回新根 u。
效果：这是"区间加 + 可持久化"，支持对区间 [L,R] 加上一对系数 (x,y)，并能回退到任意历史版本
完全覆盖时：返回该节点"已下发求和 s + 懒标记×区间长度"，并按系数 k 组合：(s1+t1*len)*k + (s0+t0*len)。
否则：当下节点上挂的懒标记也要算（用 min(r,R)-max(l,L)+1，只算与查询重叠的部分），并继续下钻到子树累加剩余部分（递归时懒标记在 res 初值里已计入，孩子查询只算出孩子自身的部分）。
最终返回 [L,R] 内两种系数加权和的综合值。
它是「主席树版本上的区间和查询」，query 的 k 是外部传入的参数，用于把 s1 那套按比例放大
对每个数值 x，维护一个 map<时间, 树根>。(--rt[x].end())->second 取该数值最近一次更新的树根。用 map 是为了支持 upper_bound（时间分界）
对每个数值 x，al[x]/ar[x] 记录"当前还欠着的、需要处理的位置区间 [al[x], ar[x]]"。
当 al[x]==0 表示此刻数值 x 没有待处理区间。
这是"每个值出现的所有区间段"的维护手段，配合单调弹出逐个切分贡献
取出数值 x 当前最新的版本根 u。
在区间 [l,r] 上叠加系数 (x=1-t, y=1)，新建版本根存到 rt[x][t]（时间 t）。
1-t 是"上一时刻"，这样能构造出某种回退差值（配合 query 的 k）。
用 al/ar 记录"数值 x 累积待处理的范围"：首次则直接设 [l,r]，否则取并集（最小l，最大r）。
作用：这是"区间加的增量点"——每次新出现一个值，就把"该值处于某些位置区间"的贡献以可持久化方式记入历史
建一棵初始空主席树，并让所有数值 x 的时间 0 版本都指向它（rt[x][0]=t）。这样每个数值都有起点版本
n+1：x 和 k 的值域是 [0,n]（数值可以等于 0）。
%i+1：l,r 的范围是 [1,i]（因为当前只处理了前 i 个数）。
解密后才能得到真正的 x,l,r,k，这是强制在线防暴力的加密。注意：由于解密用 ans（上一次答案），且 ans 会变化，这是题面的强制在线要求
把数值 x 的最近出现位置更新为当前时刻 i，用点更新。状态 a[x]=i 也记录一份（供后续查找用）
如果数值 x 之前还有欠着未处理的区间 [al[x], ar[x]]，那么这次出现会把旧区间切开：
从 z=ar[x] 开始，用 SGT::find(1,0,n,z) 找到"目前最近位置 < z 的最小的那个值 y"。
对 y 调用 add(y, max(al[x], a[y]+1), z, i)：把 [max(al[x],a[y]+1), z] 这段范围内 y 的贡献以版本 i 记录（a[y]+1 是 y 上次出现位置 +1，保证新段不与旧的重复）。
然后 z = max(al[x], a[y]+1)-1，把区间缩小，继续循环，直到覆盖掉整个 [al[x],ar[x]]。
最后：对整个 [al[x],ar[x]] 再做一个"清理"操作：叠加系数 (x=i-1, y=-1)（即减去某些贡献，使该段复位），并把 al[x]/ar[x] 清零。
作用：用一个"栈式切分"来保证"每个数值在某个位置区间只被有效计入一次"，从而在后续区间查询中实现去重/计贡献
若 x != 0，给数值 0 在位置 [i,i] 累加（并在版本 i 记录）；若 x == 0，则给数值 1 加。换句话说：每出现一个非 0 值，就同步给值 0 的该位置加 1（用于计数补零之类）
取数值 k 的版本中，"时间 ≤ r 的最新一个版本"的树根：(--rt[k].upper_bound(r))->second（upper_bound(r) 找到第一个时间 >r 的，-- 后退到 ≤ r 的最新版本）。
在该版本树上查询区间 [l,r] 的加权和，参数 k=r。
结果赋给 ans 并输出（同时用于下一轮解密）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
#define mid ((l+r)>>1)
using namespace std;

constexpr int N = 2e5+5;

int n;
namespace SGT {
    int a[N<<2];
    void push_up(int x) { a[x] = min(a[x<<1], a[x<<1|1]); }
    void upd(int rt, int l, int r, int x, int y) {
        if (l == r) { a[rt] = y; return; }
        x <= mid ? upd(rt<<1,l,mid,x,y) : upd(rt<<1|1,mid+1,r,x,y);
        push_up(rt);
    }
    int find(int rt, int l, int r, int x) {
        if (a[rt] >= x) return -1;
        if (l == r) return l;
        if (a[rt<<1] < x) return find(rt<<1,l,mid,x);
        return find(rt<<1|1,mid+1,r,x);
    }
}

int cnt, ls[N<<6], rs[N<<6];
int build(int l, int r) {
    int rt = ++cnt;
    if (l == r) return rt;
    ls[rt] = build(l,mid); rs[rt] = build(mid+1,r);
    return rt;
}

ll s0[N<<6], s1[N<<6], t0[N<<6], t1[N<<6];
int update(int rt, int l, int r, int L, int R, ll x, ll y) {
    int u = ++cnt; ls[u] = ls[rt]; rs[u] = rs[rt];
    s0[u] = s0[rt]; s1[u] = s1[rt]; t0[u] = t0[rt]; t1[u] = t1[rt];
    if (L <= l && r <= R) { t0[u] += x; t1[u] += y; return u; }
    s0[u] += x*(min(r,R)-max(l,L)+1);
    s1[u] += y*(min(r,R)-max(l,L)+1);
    if (L <= mid) ls[u] = update(ls[u],l,mid,L,R,x,y);
    if (R > mid) rs[u] = update(rs[u],mid+1,r,L,R,x,y);
    return u;
}
ll query(int rt, int l, int r, int L, int R, ll k) {
    if (L <= l && r <= R) return (s1[rt]+t1[rt]*(r-l+1))*k+s0[rt]+t0[rt]*(r-l+1);
    ll res = (t1[rt]*k+t0[rt])*(min(r,R)-max(l,L)+1);
    if (L <= mid) res += query(ls[rt],l,mid,L,R,k);
    if (R > mid) res += query(rs[rt],mid+1,r,L,R,k);
    return res;
}

map<int,int> rt[N];
int al[N], ar[N];
void add(int x, int l, int r, int t) {
    int u = (--rt[x].end())->second;
    rt[x][t] = update(u,1,n,l,r,1-t,1);
    if (!al[x]) { al[x] = l; ar[x] = r; }
    else { al[x] = min(al[x], l); ar[x] = max(ar[x], r); }
}

int a[N];
void solve() {
    cin >> n;
    int t = build(1,n);
    for (int i = 0; i <= n; ++i) rt[i][0] = t;
    ll ans = 0;
    for (int i = 1, x, l, r, k; i <= n; ++i) {
        cin >> x >> l >> r >> k;
        x = (x+ans)%(n+1); l = (l+ans)%i+1; r = (r+ans)%i+1; k = (k+ans)%(n+1);
        if (l > r) swap(l,r);
        SGT::upd(1,0,n,x,i); a[x] = i;
        if (al[x]) {
            int z = ar[x];
            while (z >= al[x]) {
                int y = SGT::find(1,0,n,z);
                add(y,max(al[x],a[y]+1),z,i);
                z = max(al[x],a[y]+1)-1;
            }
            int u = (--rt[x].end())->second;
            rt[x][i] = update(u,1,n,al[x],ar[x],i-1,-1);
            al[x] = ar[x] = 0;
        }
        add(x ? 0 : 1, i, i, i);
        cout << (ans=query((--rt[k].upper_bound(r))->second,1,n,l,r,r)) << '\n';
    }
}

int main() {
    fast;
    solve();
    return 0;
}