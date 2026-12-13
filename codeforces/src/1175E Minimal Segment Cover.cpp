//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
a[l]：位置 l 处，一条线段起始能覆盖到的最远 r；
mx：所有右端点的最大值（坐标范围）
从 1 到 mx 扫描，a[i] 继承前一个位置的最远覆盖能力。含义：从位置 i 出发，选择一条（或以 i 为起点覆盖最远的）线段，能到达的最远点。
即 a[i] = "从 i 位置开始，用 1 条线段最远能到哪"。
这是关键的"单位步"：f[i][0] = a[i] 就是从 i 用 1 条线能跳到的点
f[j][i] = 用 2^i 条线段，从 j 出发能到达的最远点；
递推：f[j][i] = f[ f[j][i-1] ][i-1]（先走 2^(i-1) 条，再走 2^(i-1) 条，共 2^i 条）
从最大幂次 2^20 往下试，只要 f[l][i]（跳 2^i 条后）仍无法到达 r，就累加这 2^i 步并把 l 前进到 f[l][i]；
循环结束时，l 是最接近 r 的位置、ans 是已用步数；
最后判断：若 a[l] >= r（再补 1 条线段就能到达 r），则 ans+1 即为最少线段数；否则无法覆盖，输出 -1。
标准"倍增跳 + 1"技巧：贪心取最大步长跳到尽可能接近 r，最后剩一步补齐
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j; i<=k; ++i)
using namespace std;

constexpr int N = 6e5+5;
int n, m, l, r, a[N], mx, f[N][22];
int main() {
    fast;
    cin >> n >> m;
    rep(i,1,n) {
        cin >> l >> r; a[l] = max(a[l],r);
        mx = max(mx,r);
    }
    rep(i,1,mx) a[i] = max(a[i],a[i-1]);
    rep(i,0,mx) f[i][0] = a[i];
    rep(i,1,20) rep(j,0,mx) f[j][i] = f[f[j][i-1]][i-1];
    while (m--) {
        cin >> l >> r;
        int ans = 0;
        for (int i = 20; i >= 0; i--)
            if (f[l][i] < r) { ans += 1<<i; l = f[l][i]; }
        if (a[l] >= r) cout << ans+1 << '\n'; else cout << "-1\n";
    }
    return 0;
}