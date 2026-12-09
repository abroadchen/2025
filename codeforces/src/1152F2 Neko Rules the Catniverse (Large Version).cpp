//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
N=500 需容纳状态数 (k+1)*(1<<m)
标准三重循环矩阵乘法（O(V^3)），V = (k+1)*(1<<m) 为状态维数，每项取模
求 a^x。这里初始 res=a, ans=a，然后 x--，等价于先算一次再快速幂，得到 a^x。
标准快速幂循环：奇数次乘入 ans，res 自乘平方，x 右移
把状态 (i,j) 线性展开成一维下标 i*(1<<m)+j（从 0 计，代码里 +1 使下标从 1 起始）。

转移一（选特殊元素）‍：若 i != k，从状态 (i,j) 到 (i+1, 新掩码) 的边权加 1 + popcount(j)。这与上一题转移一完全对应。
转移二（不选）‍：从 (i,j) 到 (i, 新掩码) 的边权加 1。j<<1&(1<<m)-1 即 (j<<1)&((1<<m)-1)，左移截断 m 位，对应上一题转移二。
这样 a 的 a[from][to] 记录了从状态 from 到状态 to 的转移方案数
读入 n, k, m，初始化转移矩阵。
求 b = a^n（矩阵快速幂，n 步）。
初始状态是第 1 行（f[0][0][0] 对应展开下标 0*(1<<m)+0，+1 后为 1）。
终止状态 j=k，掩码 i 取遍 0..2^m-1，对应列 k*(1<<m)+i+1，累加这些列的第 1 行值即总方案数，取模输出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
#define rep1(i,n) for (int i=1; i<=n; i++)
#define int long long
using namespace std;

constexpr int N = 500, mod = 1e9+7;
struct mtx { int a[N][N]; } a;

int k, m;
mtx operator*(const mtx &x, const mtx &y) {
    mtx z{};
    rep1(i,(k+1)*(1<<m)) rep1(j,(k+1)*(1<<m)) z.a[i][j] = 0;
    rep1(i,(k+1)*(1<<m)) rep1(j,(k+1)*(1<<m)) rep1(l,(k+1)*(1<<m))
        z.a[i][j] = (z.a[i][j]+x.a[i][l]*y.a[l][j]%mod)%mod;
    return z;
}
mtx ksm(int x) {
    mtx res = a, ans = a; x--;
    while (x) {
        if (x&1) ans=ans*res;
        res=res*res;
        x>>=1;
    }
    return ans;
}
void init() {
    rep(i,k+1) rep(j,1<<m) {
        if (i != k) a.a[i*(1<<m)+j+1][(i+1)*(1<<m)+((j<<1|1)&(1<<m)-1)+1] +=
            1 + __builtin_popcount(j);
        a.a[i*(1<<m)+j+1][i*(1<<m)+(j<<1&(1<<m)-1)+1]++;
    }
}

int n, ans;
signed main() {
    fast;
    cin >> n >> k >> m; init();
    auto b = ksm(n);
    rep(i,1<<m) ans = (ans+b.a[1][k*(1<<m)+i+1])%mod;
    cout << ans;
    return 0;
}