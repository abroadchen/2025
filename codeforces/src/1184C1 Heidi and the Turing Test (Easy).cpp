//
// Created by Psy.C on 2026/12/18.
//

/**
真正学会的起点..
把除 no 外的所有点做网格标记 f[x][y]=1，并算它们的包围盒：mnx..mx（x范围）、mny..my（y范围）。
关键判定：如果是正方形，则包围盒宽度 = 高度（mx-mnx == my-mny），否则直接返回 false
遍历四条边（上下、左右）上的所有格子，统计有多少个是"有点"的（f=1）。
如果所有点 n-1 个正好全部落在正方形边界上（cnt == n-1），说明其余点恰好构成一条完整正方形边——那就说明第 no 个点是多余的坏点。注意四角在上下边已各算一次，所以左右边从 mny+1 到 my-1 跳过角，避免重复计数
对每个点都假设它是坏点，调用 check。第一个（或唯一）使 check 为 true 的点，就是那个多余的坏点，输出它的坐标。
因为 4k 个点是正方形边界，恰好只有一个点不在，所以枚举时会有唯一一个 no 使其余点正好构成正方形边界 → 输出它
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 55, inf = 0x3f3f3f3f;
bool f[N][N];
int n;
ii a[N];
bool check(int no) {
    memset(f,0,sizeof(f));
    int mnx = inf, mx = 0, mny = inf, my = 0;
    rep(i,n) {
        if (i == no) continue;
        f[a[i].first][a[i].second] = 1;
        mnx = min(mnx, a[i].first), mx = max(mx, a[i].first);
        mny = min(mny,a[i].second), my = max(my, a[i].second);
    }
    if (mx - mnx != my - mny) return 0;
    int cnt = 0;
    for (int i = mnx; i <= mx; i++) {
        if (f[i][mny]) cnt++;
        if (f[i][my]) cnt++;
    }
    for (int i = mny+1; i <= my-1; i++) {
        if (f[mnx][i]) cnt++;
        if (f[mx][i]) cnt++;
    }
    return cnt == n-1;
}

int main() {
    fast;
    cin >> n; n = n*4+1;
    rep(i,n) cin >> a[i].first >> a[i].second;
    rep(i,n) if (check(i)) cout << a[i].first << ' ' << a[i].second << '\n';
    return 0;
}