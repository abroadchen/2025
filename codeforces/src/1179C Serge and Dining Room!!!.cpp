//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
t[p]：节点 p 对应的区间最大值（用于"第一个 >0 的点"查询）。
tag[p]：懒加法标记。
mid 宏：(l+r)>>1，二分界。
N=1e6，值域开到 1e6，初始对整个值域 [1, N-10] 减 inf
add：对某节点整体加 d（并打/更新懒标记）。
push_down：把孩子也加上父亲的懒标记后清空。
标准的区间加 + 上推最大值
递归：优先看右孩子（向右找最先合法），若右子树最大值 >0 就进去找；否则看左孩子。优先右是"找第一个 >0、尽量靠右"的逻辑（重要！）
若两边都 ≤0，返回 -1（找不到）
关键一步：把整个值域 [1, N-10] 全部减去 inf=1e9，相当于置成"极小的非法底数"。
对每个 a[i]：如果这个值第一次出现（cnt 为 0），先把单点 [a[i],a[i]] 加 inf（抵消掉初始的 -inf，让该点"活"）。
然后 [1, a[i]] 前缀整体 +1（计数）。
cnt 统计某数值出现次数，用于"是否第一次"。
每个 b[i] 使前缀 [1, b[i]] 整体 -1。
线段树上每个点 x 的 t 值 ≈
t[x] ≈ (1 到 x 内所有 a[i] 的计数) − (1 到 x 内所有 b[i] 的计数)  + inf(若 x 是某个 a 的值)
即"前缀差"。
qry 找的是第一个使前缀差 > 0 的位置（优先靠右找），返回值就是要输出的答案（通常是"目前可行/匹配的上界"之类）。
操作类型 1：把 a[x] 改为 y
撤销旧值对 a[x] 的贡献：前缀 [1,a[x]] 减 1；若旧值计数归零，单点减 inf（让它重新"非法"、不干扰查询）。
加入新值 y 的贡献：前缀 [1,y] 加 1；若 y 是首次出现，单点加 inf 让它"活"。
更新 cnt 与 a[x]。
操作类型 2：把 b[x] 改为 y
注意 b 和 a 不同：b 的"单点 inf"不处理（因为 b 不建立"活的点"，只做前缀计数），所以只需撤销/加入前缀贡献。
用 qry 找到"第一个（靠右）前缀差 >0 的位置"并输出，即本题答案（一个整数坐标/下标）。

a[i]（计数器）：读入时每个 a[i] 执行 [1, a[i]] 前缀 +1，表示这个位置"多占一次配额 / 多一个需求"。首次出现还单点 +inf 作为"锚点"。【上一轮分析】
b[i]（扣减器）：读入时每个 b[i] 执行 [1, b[i]] 前缀 −1，表示"这个位置消耗一次 / 抵消一次配额"
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define int long long
#define mid ((l+r)>>1)
using namespace std;

constexpr int N = 1e6+10, inf = 1e9;

int t[N<<2], tag[N<<2];
void add(int p, int d) { tag[p] += d; t[p] += d; }
void push_down(int p) {
    if (tag[p]) {
        add(p<<1,tag[p]); add(p<<1|1,tag[p]);
        tag[p] = 0;
    }
}
void upd(int p, int l, int r, int L, int R, int d) {
    if (l >= L && r <= R) { add(p,d); return; }
    push_down(p);
    if (mid >= L) upd(p<<1,l,mid,L,R,d);
    if (mid+1 <= R) upd(p<<1|1,mid+1,r,L,R,d);
    t[p] = max(t[p<<1],t[p<<1|1]);
}
int qry(int p, int l, int r) {
    if (l == r) return l;
    push_down(p);
    if (t[p<<1|1] > 0) return qry(p<<1|1,mid+1,r);
    if (t[p<<1] > 0) return qry(p<<1,l,mid);
    return -1;
}

int n, m, a[N], cnt[N], b[N], q;
signed main() {
    fast;
    cin >> n >> m; upd(1,1,N-10,1,N-10,-inf);
    rep(i,n) {
        cin >> a[i];
        if (cnt[a[i]] == 0) upd(1,1,N-10,a[i],a[i],inf);
        cnt[a[i]]++; upd(1,1,N-10,1,a[i],1);//[1, a[i]] 整体 +1
    }
    rep(i,m) { cin >> b[i]; upd(1,1,N-10,1,b[i],-1); }
    cin >> q;
    while (q--) {
        int op, x, y; cin >> op >> x >> y;
        if (op == 1) {
            int t = a[x]; upd(1,1,N-10,1,t,-1); cnt[t]--;//旧 [1,a[x]] 前缀 -1
            if (cnt[t] == 0) upd(1,1,N-10,t,t,-inf);//旧值不再出现: 单点 -inf 变为"非法"
            upd(1,1,N-10,1,y,1);//新 [1,y] 前缀 +1
            if (cnt[y] == 0) upd(1,1,N-10,y,y,inf);//新值首现: 单点 +inf 变为"活"
            cnt[y]++; a[x] = y;
        } else {
            upd(1,1,N-10,1,b[x],1); b[x] = y;//撤销旧 b[x]：前缀 +1
            upd(1,1,N-10,1,b[x],-1);//新 b[x]：前缀 -1
        }
        cout << qry(1,1,N-10) << '\n';
    }
    return 0;
}