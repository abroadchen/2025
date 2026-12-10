//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
a：读入网格。
r[N]、c[N]：行标记、列标记（01 序列）。
v：记录需要校验的单元格（第一行、第一列之外的格子）。
随机数引擎用于洗牌 v
读网格。
收集所有 i>=1 && j>=1 的格子（排除第0行、第0列）放入 v。
洗牌 v——随机调整校验顺序，配合枚举快速找到可行解。
枚举所有可能的翻转区域起点 (x,y)（决定 b(i,j) 的形状）。
b(i,j)= 该格是否在"从 (x,y) 向右下展开的矩形区域"内。
枚举 r[0]=0 或 1。
由第0行的约束 r[0]^c[j]^a[0][j] = b(0,j) 反解出 c[j] = r[0]^b(0,j)^a[0][j]。
由第0列的约束 r[i]^c[0]^a[i][0] = b(i,0) 反解出 r[i] = c[0]^b(i,0)^a[i][0]。
这一步是"由第一行、第一列确定所有 r、c"的奠基，把边界上的每个向量确定下来。
对 v 中所有内部格验证约束 a[i][j]^r[i]^c[j] == b(i,j)。
一旦全成立 → 输出 YES，打印 r（每行1个字符）和 c（每列1个字符），exit(0) 终止。
若有任一格不满足 → 直接 return（回退到外层继续枚举下一组）
所有 (x,y) × r[0]∈{0,1} 组合都无法满足 → 输出 NO。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j;i<k;i++)
#define ii pair<int,int>
#define int unsigned
using namespace std;

constexpr int N = 200;
int n, m, a[N][N], r[N], c[N];
vector<ii> v;
random_device seed;
mt19937 rnd(seed());
signed main() {
    fast;
    cin >> n >> m;
    rep(i,0,n) rep(j,0,m) cin >> a[i][j];
    rep(i,1,n) rep(j,1,m) v.emplace_back(i,j);
    ranges::shuffle(v, rnd);
    rep(x,0,n) rep(y,0,m) {
        auto b = [&](int i, int j) -> int {
            return i > x || (i == x && j >= y);
        };
        for (r[0] = 0; r[0] <= 1; r[0]++) {
            rep(j,0,m) { c[j] = r[0]^b(0,j)^a[0][j]; }
            rep(i,1,n) { r[i] = c[0]^b(i,0)^a[i][0]; }
            [&]() -> void {
                for (auto &[i,j] : v)
                    if (a[i][j]^r[i]^c[j] != b(i,j)) return;
                cout << "YES\n";
                rep(i,0,n) cout << r[i];
                cout << '\n';
                rep(j,0,m) cout << c[j];
                exit(0);
            }();
        }
    }
    cout << "NO";
    return 0;
}