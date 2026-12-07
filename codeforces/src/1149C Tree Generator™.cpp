//
// Created by Psy.C on 2026/12/6.
//

/**
真正学会的起点..
从根 o=1, l=1, r=n 递归建树。
叶子节点 l==r：只含单个位置 a[l]。
mx = a[l]（唯一前缀和）
mn = a[l]
pl = -a[l]，pr = -a[l]（这里 pl/pr 初值是 -a[l]，对应"单点"时 mx - 2*mn = a[l] - 2*a[l] = -a[l]，与定义一致）。
ans = 0（单点无内部区间，答案为 0）。
非叶子：左右孩子建完后，t[o] = t[lc] + t[rc] — 用上面的合并算子合并
标准线段树区间加：
若当前节点区间 [l,r] 完全被 [L,R] 覆盖：直接整段加 k，打上懒标记，返回。
mx += k, mn += k（前缀和整体 +k）。
pl -= k, pr -= k（依据上面推导）。
lz[o] += k（记懒标记）。
否则下放标记，递归更新左右孩子（L ≤ mid 更新左、mid < R 更新右），最后 t[o] = t[lc]+t[rc] 重新合并
a[i] = a[i-1] + (s[i]=='(' ? 1 : -1)：前缀和。( 记 +1，) 记 -1。a[i] 是前 i 个字符的净括号计数值
建树（区间 [1,n]）。
输出初始答案：max(t[1].ans, t[1].mx)，即根节点的 ans 与最大前缀和取较大者——这就是所求的括号深度最大值（大区间 mx = 最大前缀和，就是通常括号匹配的当前打开深度峰值；ans 是合并中得到的另一种最优值，取 max 兜底）
q 次交换操作：读入两个位置 x, y，若是 x>y 先交换保证 x<y。
交换对前缀和的影响：
若 s[x]=='(' 且 s[y]==')'：要把 ( 换到靠右、) 换到靠左。交换后，区间 [x, y-1] 的每个前缀和都会 -2（因为该区间内原来有"一个 ( 一个 )"，交换后净-2；实际是 (移到右边导致该段内部前缀和整体下降 2）。→ upd(1,1,n, x, y-1, -2)。
反之 s[x]==')' 且 s[y]=='('：交换后区间 [x,y-1] 前缀和整体 +2。→ upd(..., +2)。
若两者同号（都 ( 或都 )），不影响前缀和，不做 upd。
swap(s[x], s[y])：更新字符串里的实际字符（为下次查询准备）。
每次输出 max(t[1].ans, t[1].mx) 作为当前答案（根节点查询，O(1)）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 2e5+10;

struct sgt {
    int mx, mn, pl, pr, ans;
    sgt operator+(sgt o) const {
        sgt ret;
        ret.mx = max(mx, o.mx); ret.mn = min(mn, o.mn);
        ret.pl = max(max(pl,o.pl),mx-2*o.mn);
        ret.pr = max(max(pr,o.pr),o.mx-2*mn);
        ret.ans = max(max(ans,o.ans),max(pl+o.mx,mx+o.pr));
        return ret;
    }
} t[N<<2];

int a[N];
#define lc o<<1
#define rc (o<<1|1)
#define mid ((l+r)>>1)
void build(int o, int l, int r) {
    if (l == r) { t[o] = {a[l],a[l],-a[l],-a[l],0}; return; }
    build(lc,l,mid), build(rc,mid+1,r); t[o] = t[lc] + t[rc];
}

int lz[N<<2];
void push_down(int o) {
    if (!o || !lz[o]) return;
    t[lc].mx += lz[o], t[lc].mn += lz[o]; t[lc].pl -= lz[o], t[lc].pr -= lz[o]; lz[lc] += lz[o];
    t[rc].mx += lz[o], t[rc].mn += lz[o]; t[rc].pl -= lz[o], t[rc].pr -= lz[o]; lz[rc] += lz[o];
    lz[o] = 0;
}
void upd(int o, int l, int r, int L, int R, int k) {
    if (L <= l && r <= R) {
        t[o].mx += k, t[o].mn += k, t[o].pl -= k, t[o].pr -= k; lz[o] += k;
        return;
    }
    push_down(o);
    if (L <= mid) upd(lc,l,mid,L,R,k);
    if (mid < R) upd(rc,mid+1,r,L,R,k);
    t[o] = t[lc] + t[rc];
}

int n, q;
string s;
int main() {
    fast;
    cin >> n >> q >> s; s = ' ' + s; n = 2*n-2;
    for (int i = 1; i <= n; i++) a[i] = a[i-1]+(s[i]=='('?1:-1);
    build(1,1,n);
    cout << max(t[1].ans,t[1].mx) << '\n';
    while (q--) {
        int x, y; cin >> x >> y;
        if (x > y) swap(x,y);
        if (s[x] == '(' && s[y] == ')') upd(1,1,n,x,y-1,-2);
        else if (s[x] == ')' && s[y] == '(') upd(1,1,n,x,y-1,2);
        swap(s[x],s[y]);
        cout << max(t[1].ans,t[1].mx) << '\n';
    }
    return 0;
}