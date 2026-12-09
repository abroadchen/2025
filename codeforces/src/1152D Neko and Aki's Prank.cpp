//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
读入 n，然后 n <<= 1（n 翻倍，即 n = 2n）。说明实际处理两倍规模。
边界：f[0][0]=0、g[0][0]=1（起点可达，方案数为 0）
双重循环枚举每个状态 (i, j)（i 行，j 列，从 1 到 n）
ret：当前状态的方案数累加器。
flg：是否至少有一个前驱状态可达
从左上 (i-1, j-1) 转移到当前——只有 j≠0 才允许这个转移（j 不能为负）。若前驱可达则 flg=1，并把前驱方案数累加进 ret
从左下 (i-1, j+1) 转移到当前——只有 j+1 <= i-1 才允许（即对角线限制：状态 i 行的列号 j 必须满足 j ≤ i-1 之类的边界）。同样累加方案数并更新 flg。取模运算这里与多个语句用逗号连接，实际上 ret 被取模，flg 被累或
若有前驱可达（flg=1）：当前可达，f[i][j] = (ret+1)%mod（在前驱方案数之和上加 1，代表"从某个前驱再走一步到达本地"的计数），并把 g[i][j] 置 0。
若无前驱可达（flg=0）：当前不可由已有状态到达，f[i][j] = ret%mod（ret 此时为 0），并把 g[i][j] 置 1。
这里的 g 语义与直觉相反：g=1 表示"当前不可达/无前驱"，g=0 表示"当前可达/有前驱"。结合 flg |= g[...] 用来统计前驱中是否有可达者
输出最终状态 (n, 0)（终点在第 n 行、第 0 列）的方案数。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

constexpr int N = 2010, mod = 1e9+7;

int n, f[N][N];
bool g[N][N];
signed main() {
    fast;
    cin >> n; n<<=1; f[0][0] = 0, g[0][0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j <= n; j++) {
            int ret = 0, flg = 0;
            if (j != 0) ret = (ret+f[i-1][j-1])%mod, flg |= g[i-1][j-1];
            if (j+1 <= i-1) ret = (ret+f[i-1][j+1])%mod, flg |= g[i-1][j+1];
            if (flg) f[i][j] = (ret+1)%mod, g[i][j] = 0;
            else f[i][j] = ret%mod, g[i][j] = 1;
        }
    cout << f[n][0] << '\n';
    return 0;
}