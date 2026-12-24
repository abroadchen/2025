//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
只读入第一个元素 g[1][1]、乘数 x、加数 y、模数 z。
按序号 i 从 2 到 n·m，逐个生成后续元素：g[i] = (x·g[i-1] + y) % z。
用 i/m+1, i%m+1 把一维序号映射回二维行列（i 是"当前格子在行主序里的序号"）。
这样 O(n·m) 生成出整个矩阵，省去手动输入 n×m 个数。
对每一行跑一个单单调队列，滑过宽度 b 的窗口。
因为 >= 出队，队列单调递增，队首 q[l] 是窗口内最小值。
c[i][j] = 第 i 行、以 j 为右端点、宽度 b 窗口的最小值。
结果：c 是 n×(m-b+1) 的有效"行压缩"数组，代表每段 b 宽横条的最小值。
这一遍把"一个 a×b 子矩阵的列范围"压缩成"一根竖线上每段 b 宽行段的最小值"
对 c 的每一列再跑一次单调队列，滑过高度 a 的窗口。
同样维护单调递增，队首是最小值。
当 i>=a && j>=b 时，说明当前位置已能组成完整的 a×b 子矩阵，取该列窗口中最小值（也就是整个 a×b 子矩阵的最小值）累加到 ans。
第二遍把"行段最小值"再按列方向聚合，最终每个 a×b 子矩阵的最小值被恰加一次
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define ll long long
using namespace std;

constexpr int N = 3001;
int n, m, a, b, x, y, z;
int g[N][N], q[N], c[N][N];
ll ans;
int main() {
    fast;
    cin >> n >> m >> a >> b >> g[1][1] >> x >> y >> z;
    rep(i,n*m-1) g[i/m+1][i%m+1] = (1ll*x*g[(i-1)/m+1][(i-1)%m+1]+y)%z;
    rep(i,n) {
        int l = 0, r = -1;
        rep(j,m) {
            if (q[l] == j-b && j > b) ++l;
            while (l <= r && g[i][q[r]] >= g[i][j]) --r;
            q[++r] = j; c[i][j] = g[i][q[l]];
        }
    }
    for (int j = b; j <= m; ++j) {
        int l = 0, r = -1;
        rep(i,n) {
            if (q[l] == i-a && i > a) ++l;
            while (l <= r && c[q[r]][j] >= c[i][j]) --r;
            q[++r] = i;
            if (i >= a && j >= b) ans += c[q[l]][j];
        }
    }
    cout << ans << '\n';
    return 0;
}