//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
qd[i][j]（qu Down，向下连续）
qd[i][j] = 从 (i,j) 开始向下连续相同字符的长度（类似"柱状图"高度）。逐行从下往上递推。
qr[i][j]（qu Right，向右连续）
qr[i][j] = 从 (i,j) 开始向右连续相同字符的长度。逐列从右往左递推。
这两个数组分别记录了"每格向下/向右能延伸多少，才遇到不同的字符"
为每一个列 j 建立一棵线段树 t[j]，其叶子上放的是 qr[该行][j]（即该行在列 j 处向右连续的长度）。树维护的是区间最小值。
为什么要"区间最小值"？因为后面判断"下块至少覆盖多少宽度"时，需要知道一个连续行范围里，每行向右扩展的最小值——只有最小值 ≥ 某个阈值，才能保证整个块在所有行进都连续（否则被不同字符打断）
条件1：h*2 > n → continue
保证结构不超界（上+中+下三段总高应 ≤ n，这里用 h*2>n 粗略剪枝，确保 i + 3h - 1 有讨论意义）。
条件2：qd[i][j] != qd[i+h][j] → 跳过
要求上块高度 = 中块高度（都是 h）。即从 (i,j) 向下 h 行全同字符，且从 (i+h,j) 再向下 h 行也全同字符，并且上块与中块的字符不同（因为 qd 在字符变化处会重新计数为 1，若两块同字符则 qd 会连起来 > h）。这个断言实际上保证了上块与中块的字符互不相同。
条件3：h > qd[i+2h][j] → 跳过
要求下块向下连续长度 ≥ h。因为下块高度是 2h（代码里下块用的范围是 3h，高度约为 2h），需要下块至少能向下延 h（再延长一倍的 h 到 2h）。同时因为 qd[i+2h][j] 在字符变化处会重置，此条件也保证下块与中块字符不同（否则连成一片大于 h）。
三条件合起来保证了上、中、下三块字符各不相同，且高度比 1:1:2。
条件4：ans += t[j].qry(1, i, i+3h-1)
用第 j 列的线段树查询行范围 [i, i+3h-1]（整段三块所在的行）内 qr 的最小值。这个最小值代表"在该连续行范围里，每行向右能保持相同字符的最小宽度"。多少合法的小矩形就是这一个最小值——因为：
只要整个行范围内最"短"的那行能向右延伸 w，那么以 w 为宽的矩形内所有格字符都分别属于对应块且各自同行同字符；
所以合法矩形的数目正好等于这个区间最小值 qry 的返回值。
把每一列每个格子得到的候选数累加到 ans。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1; i<=n; i++)
using namespace std;

constexpr int N = 1010, inf = 1e9+7;
struct node { int l, r, tag; };

int qd[N][N], qr[N][N];
struct sgt {
    node tr[N<<2];
    void build(int p, int q, int l, int r) {
        tr[p].l = l; tr[p].r = r;
        if (l == r) { tr[p].tag = qr[l][q]; return; }
        int mid = (l+r)>>1;
        build(p<<1,q,l,mid); build(p<<1|1,q,mid+1,r);
        tr[p].tag = min(tr[p<<1].tag,tr[p<<1|1].tag);
    }
    int qry(int p, int l, int r) {
        if (l <= tr[p].l && tr[p].r <= r) return tr[p].tag;
        int cnt = inf;
        if (tr[p<<1].r >= l) cnt = min(cnt,qry(p<<1,l,r));
        if (tr[p<<1|1].l <= r) cnt = min(cnt,qry(p<<1|1,l,r));
        return cnt;
    }
} t[N];

int n, m, ans;
char c[N][N];
int main() {
    fast;
    cin >> n >> m;
    rep(i,n) rep(j,m) cin >> c[i][j];
    for (int i = n; i >= 1; i--) rep(j,m) {
        if (c[i][j] == c[i+1][j]) { qd[i][j] = qd[i+1][j]+1; continue; }
        qd[i][j] = 1;
    }
    rep(i,n) for (int j = m; j >= 1; j--) {
        if (c[i][j] == c[i][j+1]) { qr[i][j] = qr[i][j+1]+1; continue; }
        qr[i][j] = 1;
    }
    rep(i,m) t[i].build(1,i,1,n);
    rep(i,n) rep(j,m) {
        if (qd[i][j]*2 > n) continue;
        if (qd[i][j] != qd[i+qd[i][j]][j]) continue;
        if (qd[i][j] > qd[i+qd[i][j]*2][j]) continue;
        ans += t[j].qry(1,i,i+qd[i][j]*3-1);
    }
    cout << ans;
    return 0;
}