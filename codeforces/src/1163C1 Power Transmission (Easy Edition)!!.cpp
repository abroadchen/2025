//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
判断 a, b, c 是否共线：
行列式（叉积）为零 ⇔ 三点共线。等价于 (b-a) 与 (c-a) 方向相同。
用坐标差值展开：
(b.y - a.y)*(c.x - a.x) == (b.x - a.x)*(c.y - a.y)
这就是经典"叉积为零"判定（避免除法，整数运算）
布尔矩阵，标记已处理过的共线点对
从未处理的点对 (i,j) 出发，找出所有与之共线的 k，组成一条直线上的所有点 v；
把这条线上所有点对在 b 中标记（去重，避免重复找同一条直线）；
用 i→j 的差分向量代表这条直线的方向存入 d。
对每对方向 (i,j)，叉积 i.x*j.y - i.y*j.x ≠ 0 表示不平行，计数 c；
因为内层 (i,j) 和 (j,i) 各算一次，且 i==j 时叉积为 0 不计，所以 c 是"无序非平行方向对"的两倍，故答案 c>>1（除以 2）。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j;i<k;i++)
#define ii pair<int,int>
using namespace std;
bool cmp(ii a, ii b, ii c) {
    return (b.second-a.second)*(c.first-a.first) ==
        (b.first-a.first)*(c.second-a.second);
}

int n, c;
int main() {
    fast;
    cin >> n;
    vector<ii> a(n), d;
    vector b(n,vector<bool>(n));
    for (auto &[x,y] : a) cin >> x >> y;
    rep(i,0,n-1) rep(j,i+1,n) {
        if (b[i][j]) continue;
        vector v = {i,j};
        rep(k,j+1,n) if (cmp(a[i],a[j],a[k])) v.emplace_back(k);
        for (auto &x : v) for (auto &y : v) b[x][y] = 1;
        d.emplace_back(a[i].first-a[j].first,a[i].second-a[j].second);
    }
    for (auto &i : d) for (auto &j : d)
        c += i.first*j.second != i.second*j.first;
    cout << (c>>1) << '\n';
    return 0;
}