//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
把向量 (x,y) 除以 gcd，归一化为最简方向（保留方向、去掉缩放）。同方向的向量归一到同一 {x/G,y/G}，可作 key。
读入一个多边形的 n 个顶点。
补上首尾（A.push_back(A[0])）形成闭合。
对每条边 A[i]-A[i-1] 求单位方向，存入 B。返回的 B 就是"该多边形的一条水平扫描行"
n 个多边形，每个的多边形其"方向元素列表"放在 A[i]。
询问 (x,y)：貌似是"多边形 x 到多边形 y"区间内不同方向元素数。按右端点 y 分组到 B[y]。
mp[方向]：记录该方向最近一次出现在哪一行。
当第 i 行再次遇到某方向时，把上一次出现的位置到 i-1 这段的贡献 -1（撤销旧的），再在当前位置（第 i 行）更新。
upd(1,i,i, ask(1,i-1)+A[i].size())：让第 i 行的值 = 当前位置所有出现过的、且是"最后一次出现"的方向的个数（= 前 i-1 行的累计 + 本行新增方向去重后的个数）。
回答询问：ask(1,i)-ask(1,L-1) = "只统计最近一次出现在 [L,i] 内且 ≤i" 的方向数。
本质就是：区间 [L,R] 内不同元素个数 = 统计"最后一次出现位置落在 [L,R]"的元素个数。用线段树维护"每个位置（作为某元素的最后出现处）是 0 还是 1"，区间和就是答案
维护区间和（sum）与懒标记 f，支持"区间加"和"单点查询"。
注意 ask 只做单点查询；upd 支持区间加减。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
using namespace std;

constexpr int N = 1e5+10;

struct sgt {
    int l, r, sum, f;
#define l(x) tr[x].l
#define r(x) tr[x].r
#define sum(x) tr[x].sum
#define f(x) tr[x].f
} tr[N<<2];

void build(int p, int l, int r) {
    l(p) = l, r(p) = r;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(p<<1, l, mid); build(p<<1|1, mid+1, r);
}

void push_down(int x) {
    sum(x<<1) += f(x)*(r(x<<1)-l(x<<1)+1);
    sum(x<<1|1) += f(x)*(r(x<<1|1)-l(x<<1|1)+1);
    f(x<<1) += f(x); f(x<<1|1) += f(x); f(x) = 0;
}
void upd(int p, int l, int r, int val) {
    if (l > r) return;
    if (l <= l(p) && r >= r(p)) {
        sum(p) += (r(p)-l(p)+1)*val; f(p) += val;
        return;
    }
    if (f(p) != 0) push_down(p);
    int mid = (l(p)+r(p))>>1;
    if (l <= mid) upd(p<<1, l, r, val);
    if (r > mid) upd(p<<1|1, l, r, val);
}
int ask(int p, int x) {
    if (x == 0) return 0;
    if (l(p) == r(p)) return sum(p);
    if (f(p) != 0) push_down(p);
    int mid = (l(p)+r(p))>>1;
    if (x <= mid) return ask(p<<1, x);
    return ask(p<<1|1, x);
}

array<int,2> ha(int x, int y) {
    int G = __gcd(abs(x),abs(y));
    return {x/G,y/G};
}
vector<array<int,2>> in() {
    int n; cin >> n;
    vector<array<int,2>> A(n), B;
    for (auto &i : A) cin >> i[0] >> i[1];
    A.push_back(A[0]);
    rep(i,n) B.push_back(ha(A[i][0]-A[i-1][0],A[i][1]-A[i-1][1]));
    return B;
}

int main() {
    fast;
    int n, x, y; cin >> n;
    vector<vector<array<int,2>>> A(n+10);
    map<array<int,2>,int> mp;
    rep(i,n) A[i] = in();
    vector<vector<array<int,2>>> B(n+10);
    int q; cin >> q;
    vector<int> ans(q+10);
    rep(i,q) cin >> x >> y, B[y].push_back({x,i});
    build(1,1,n+10);
    rep(i,n) {
        for (int j = 0; j < A[i].size(); ++j) {
            if (mp[A[i][j]] != 0) upd(1,mp[A[i][j]],i-1,-1);
            mp[A[i][j]] = i;
        }
        upd(1,i,i,ask(1,i-1)+A[i].size());
        for (auto &j : B[i])
            ans[j[1]] = ask(1,i)-ask(1,j[0]-1);
    }
    rep(i,q) cout << ans[i] << '\n';
    return 0;
}