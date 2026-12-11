//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
f 是"失败标志"
先把数组初始化为极大值 0x3f（这样访问 a[i][j+1] 这种越界位置时值为极大，不会误判"仍是递增"）
对每个位置，保证 a[i][j] ≤ b[i][j]——把较小者放进 A。这是贪心关键。
a[i][j] >= a[i][j+1]：向右不是严格递增（等于也不行）→ 违反单调；
a[i][j] >= a[i+1][j]：向下同理；
两矩阵任一被破坏，就置 f=1。
越界处因初始化为 0x3f（极大），a[i][j] >= 极大 为假，不会误触发。

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=0;i<n;i++)
using namespace std;

constexpr int N = 100;
int n, m, a[N][N], b[N][N], f;
int main() {
    fast;
    cin >> n >> m;
    memset(a,0x3f,sizeof(a)); memset(b,0x3f,sizeof(b));
    rep(i,n) rep(j,m) cin >> a[i][j];
    rep(i,n) rep(j,m) cin >> b[i][j];
    rep(i,n) rep(j,m) if (a[i][j] > b[i][j]) swap(a[i][j],b[i][j]);
    rep(i,n) rep(j,m) {
        if (a[i][j] >= a[i][j+1] || a[i][j] >= a[i+1][j]) f = 1;
        if (b[i][j] >= b[i][j+1] || b[i][j] >= b[i+1][j]) f = 1;
    }
    if (f == 0) cout << "Possible\n"; else cout << "Impossible\n";
    return 0;
}