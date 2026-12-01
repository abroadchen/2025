//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
a[i] = s[i] - '0'：把字符数字拆成整数数组；
M = 11：状态数（模 11）；
tr[]：一张长度为 11 的转移表，关键在数位模运算中用到；
f[i][c]：核心 DP 表，从位置 i 出发……见下文
倒序（从尾到头）递推。f[n+1][c] = n+1 是边界哨兵，表示不存在可达位置。核心转移：

若 a[i] >= c：说明当前位置 i 就能满足状态 c，取 i；
否则：跳到下一个位置的某种状态。这里用 (tr[c] + a[i]) % 11 这种模 11 的余数映射来更新 c。
这种倒推 + 取位置下标的写法，本质是在为每个起点快速求出一个"最早/某个结束位置"
对于每个非零起点 i（跳过 0，避免前导零），f[i][10] 是"从 i 开始，状态为 10 时最早能结束的位置"，那么 f[i][10] - i 就是以 i 为起点的合法子串数量，全部累加得到 ans

如果我们知道 x 的排名，则 10x 的排名总是一定的（在 mod11 意义下）
rank(x)	rank(10x)
0	不存在
1	10
2	0
3	2
4	5
5	9
6	3
7	9
8	5
9	2
10	0
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j; i<=k; ++i)
#define int long long
using namespace std;

constexpr int N = 1e5+10, M = 11;

string s;
int n, a[N], ans, f[N][M], tr[] = {-1,10,0,2,5,9,3,9,5,2,0};
signed main() {
    fast;
    cin >> s; n = s.size(); s = ' ' + s;
    rep(i,1,n) a[i] = s[i] - '0';
    rep(c,0,10) f[n+1][c] = n+1;
    for (int i = n; i >= 1; --i) {
        rep(c,0,10) {
            if (a[i] >= c) f[i][c] = i;
            else f[i][c] = f[i+1][(tr[c]+a[i])%M];
        }
        if (!a[i]) continue;//跳过以 0 开头的起点（避免重复/前导零)
        ans += f[i][10] - i;
    }
    cout << ans << '\n';
    return 0;
}