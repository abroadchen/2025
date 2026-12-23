//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
区间结构 {l,r} 存"可覆盖角度区间"。
cmp 按左端点 l 排序；dist 求欧氏距离
f[u][k] = 从区间 u 开始跳 2^k 步能到达的区间编号。
ksm(u, x) = 从 u 按二进制分解跳 x 步到达的最终区间。这是"倍增"的查询函数（名字虽叫 ksm，实际为 binary lifting）
① 生成区间

每个点 i：ang = atan2(y,x)（此点的极角），delta = acos(d/dist)（半径 d 对应的半覆盖角，由几何 cos(delta)=d/dist 得出）。
s[i].l = ang-delta, s[i].r = ang+delta：该点能覆盖的角度区间。
若左端为负，整体 +2π 归一化到 [0,2π)。
再把每个区间复制一份 +2π，存到 [n+1..2n]。
② 区间倍增构建

排序（按 l）。
f[x+1][0]=x+1：哨兵（越界指向自己）。
倒序用双指针 cur：对每个 i，cur 指向"左端 ≤ s[i].r 的最右区间"，于是 f[i][0] = cur+1 —— 即从区间 i 开始一步能跳到的最远后续区间（覆盖链的下一个）。
再倍增填满 f[j][k]。
③ 判断

对每个起点 i（前 n 个），ksm(i,m) = 从该点开始跳 m 步到达的区间编号。
若 ksm(i,m) >= i+n（跳到超过它 +2π 的那份，即越过整圈），说明 m 步能覆盖一整圈 → 该半径可行，返回 1。
r 初始为所有点到原点距离的最小值（半径不可能超过最近点距离）。
若最近点就在原点（r<eps），直接输出 0。
二分 40 次（精度约 1e-9 量级），check 判断半径可行性，l/r 缩小边界。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define db double
#define pi acos(-1)
#define eps 1e-6
using namespace std;

constexpr int N = 1e5+10, M = 19;

struct node { db l, r; } s[N<<1];
bool cmp(node a, node b) { return a.l < b.l; }
db dist(db x, db y) { return sqrt(x*x+y*y); }

int f[N<<1][M];
int ksm(int u, int x) {
    int now = 0;
    while (x) {
        if (x&1) u = f[u][now];
        now++; x>>=1;
    }
    return u;
}

int n, m;
db x[N], y[N];
bool check(db d) {
    rep(i,n) {
        db ang = atan2(y[i],x[i]), delta = acos(d/dist(x[i],y[i]));
        s[i].l = ang - delta, s[i].r = ang + delta;
        if (s[i].l < 0) { s[i].l += 2*pi; s[i].r += 2*pi; }
        s[i+n].l = s[i].l + 2*pi; s[i+n].r = s[i].r + 2*pi;
    }
    int x = n*2;
    sort(s+1,s+x+1,cmp); f[x+1][0] = x+1;
    int cur = x;
    for (int i = x; i >= 1; i--) {
        while (s[cur].l > s[i].r) cur--;
        f[i][0] = cur+1;
    }
    rep(i,M-1) rep(j,x+1) f[j][i] = f[f[j][i-1]][i-1];
    rep(i,n) if (ksm(i,m) >= i+n) return 1;
    return 0;
}

int main() {
    fast;
    cin >> n >> m;
    db l = 0, r = 1e9;
    rep(i,n) { cin >> x[i] >> y[i]; r = min(r,dist(x[i],y[i])); }
    if (r < eps) { printf("%.10lf\n",0.0); return 0; }
    int q = 40;
    while (q--) {
        db mid = (l+r)/2;
        if (check(mid)) l = mid; else r = mid;
    }
    printf("%.10lf\n",l);
    return 0;
}