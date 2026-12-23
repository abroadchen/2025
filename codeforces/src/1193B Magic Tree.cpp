//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
树上有 m 个事件/任务点，每个事件关联到一个节点，且带 (位置 pos, 价值 w)。
每个节点要统计以它为根的子树内，某种 DP 值 ans[x] = tr[rt[x]].mx。
用动态开点线段树 + 线段树合并把子树信息自底向上合并。
当一边为空时，给另一边的整棵树打上懒惰标记 lz（整体加 w 或 h）。这其实是把"子树合并"转化为对另一棵子树整体做区间加。
当两边叶子相同时，公式 max(tr[y].mx,h) + max(tr[x].mx,w) —— 说明每个位置上的值不是简单相加，而是两个状态取 max 再相加的组合
ask(rt, 1, fst, 1, k) 查询区间 [1, fst] 内的最大值。
upd(rt, fst, snd + 查询结果) → 在位置 fst 处写入 snd + 该位置之前最大值
后序遍历子树：先递归处理儿子。
合并：把每个儿子的线段树合并进当前节点 rt[x]，参数 (w=0,h=0)（来自父辈的偏移从初始为 0）。
处理本节点自身的事件：对每个 (fst 位置, snd 价值)，先 ask 前缀 [1,fst] 的最大值，再 upd 写入 snd + 前缀最大值 —— "选择这个事件的最优前置状态并累加"。
ans[x] = 整棵子树的线段树最大值
rt[x]：节点 x 对应线段树的根节点编号（动态开点）。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
#define ii pair<int,int>
using namespace std;

constexpr int N = 1e5+5, M = 7e6+5;

struct sgt { int mx, ls, rs, lz; } tr[M];
void push_up(int x) { tr[x].mx = max(tr[tr[x].ls].mx, tr[tr[x].rs].mx); }
void push_down(int x) {
    if (tr[x].ls) { tr[tr[x].ls].mx += tr[x].lz; tr[tr[x].ls].lz += tr[x].lz; }
    if (tr[x].rs) { tr[tr[x].rs].mx += tr[x].lz; tr[tr[x].rs].lz += tr[x].lz; }
    tr[x].lz = 0;
}

int tot;
void upd(int x, int y, int z, int l, int r) {
    int mid = (l+r)>>1;
    if (y <= mid) { if (!tr[x].ls) tr[x].ls = ++tot; }
    else { if (!tr[x].rs) tr[x].rs = ++tot; }
    push_down(x);
    if (l == r) { tr[x].mx = z; return; }
    if (y <= mid) upd(tr[x].ls, y, z, l, mid);
    else upd(tr[x].rs, y, z, mid+1, r);
    push_up(x);
}

int merge(int x, int y, int l, int r, int w, int h) {
    push_down(x), push_down(y);
    int mid = (l+r)>>1;
    if (x == 0 && y == 0) return 0;
    if (x == 0) { tr[y].mx += w; tr[y].lz = w; return y; }
    if (y == 0) { tr[x].mx += h; tr[x].lz = h; return x; }
    if (l == r) {
        tr[x].mx = max(tr[y].mx,h)+max(tr[x].mx,w);
        return x;
    }
    int xx = tr[tr[x].ls].mx, yy = tr[tr[y].ls].mx;
    tr[x].ls = merge(tr[x].ls,tr[y].ls,l,mid,w,h);
    tr[x].rs = merge(tr[x].rs,tr[y].rs,mid+1,r,
        max(w,xx),max(h,yy));
    push_up(x);
    return x;
}
int ask(int x, int L, int R, int l, int r) {
    int mid = (l+r)>>1;
    push_down(x);
    int ans = 0;
    if (l > R || r < L || x == 0 || L > R) return 0;
    if (l >= L && r <= R) return tr[x].mx;
    ans = max(ask(tr[x].ls,L,R,l,mid),ans);
    ans = max(ask(tr[x].rs,L,R,mid+1,r),ans);
    return ans;
}

vector<int> ve[N];
int rt[N], k, ans[N];
vector<ii> w[N];
void dfs(int x) {
    for (int i : ve[x]) {
        dfs(i);
        if (rt[x] == 0) rt[x] = rt[i];
        else rt[x] = merge(rt[i],rt[x],1,k,0,0);
    }
    if (!rt[x]) rt[x] = ++tot;
    for (auto [fst, snd] : w[x])
        upd(rt[x],fst,snd+ask(rt[x],1,fst,1,k),1,k);
    ans[x] = tr[rt[x]].mx;
}

int n, m;
void solve() {
    cin >> n >> m >> k;
    for (int i = 2, a; i <= n; ++i) { cin >> a; ve[a].push_back(i); }
    for (int i = 1, a, b, c; i <= m; ++i) { cin >> a >> b >> c; w[a].emplace_back(b,c); }
    dfs(1);
    cout << ans[1] << '\n';
}

signed main() {
    fast;
    solve();
    return 0;
}