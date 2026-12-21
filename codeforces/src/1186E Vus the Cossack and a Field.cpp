//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
有一个 n×m 的 0/1 基础棋盘（第一象限）。
用这个基础块按周期扩展铺满整个无限大棋盘，扩展规则为：向右/向下每跨过一个 n 或 m 的倍数块，颜色取反。即坐标 (x,y) 的格子，若 ⌊x/n⌋ + ⌊y/m⌋ 为奇数则反色，偶数则同色。
有 q 次查询，每次给一个矩形 (x1,y1) - (x2,y2)（1-based），求该矩形内 1 的个数。
n, m 可到 1000，q 很大，坐标 x、y 可能非常大（大到 long long），需要 O(1)/O(log) 回答。
关键：棋盘是双周期（周期 2n × 2m），在任意 2n×2m 块内，四个 n×m 象限分别是：原样、水平反、垂直反、对角线反
先读 n×m 基础块。
构造出完整的 2n×2m 最小重复单元：四个 n×m 象限按规则填充（右/下跨块即反色，所以两个方向都跨就是双反=原样）。
对整块 2n×2m 建立二维前缀和 sum，用于 O(1) 求任意子矩形的 1 个数
这个函数利用周期棋盘每块内 0/1 数相等（因为反色块与原块是互补，1 和 0 数量相同）来 O(1) 求解：
整块部分：坐标 (x,y) 可以拆成 qx 个完整 2m 宽、qy 个完整 2n 高的整块。每个 2n×2m 整块内恰好一半是 1（四个象限两两互补），所以整块部分贡献 (qx*qy)*(2n*2m)/2 = (x*y - rx*ry)/2 —— 也就是把整个大矩形看作"所有格子数的一半"，再补上最右/最下不足一整块的边缘矩形的修正。
这里 (x*y - rx*ry)/2 表示：完整整块覆盖的区域共 xy 格，其中 rxry 是边缘矩形（右下角不足一块的部分），其余部分 1 的个数 = 一半。
边缘矩形 (rx×ry)：它是某个 2n×2m 块的一部分，其"是否与基础块同色"由 rev（qw 与 qy 奇偶性是否相同）决定：
rev==1（同色）：边缘矩形内 1 的个数 = 前缀和 sum[rx][ry]；
rev==0（反色）：1 的个数 = 总格数 − 1 个数 = rx*ry - sum[rx][ry]。
这样 solve(x,y) 就是矩形 (1,1)-(x,y) 的 1 总数
标准的二维前缀和容斥：矩形 (x1,y1)-(x2,y2) 内 1 的个数 = S(x2,y2) − S(x2,y1−1) − S(x1−1,y2) + S(x1−1,y1−1)，其中 S = solve。
四个 solve 调用各 O(1)，所以单次查询 O(1)
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define int long long
using namespace std;

constexpr int N = 1010;

int n, m, sum[N<<1][N<<1];
int solve(int x, int y) {
    int qx = x/(n<<1), qy = y/(m<<1);//完整 2n×2m 块的个数
    int rev = __builtin_popcount(qx)%2 == __builtin_popcount(qy)%2;//是否需反色
    int rx = x%(n<<1), ry = y%(m<<1);//剩余不足一块的部分
    int res = rev==0 ? rx*ry-sum[rx][ry] : sum[rx][ry];//剩余部分的 1 个数
    return (x*y-rx*ry)/2+res;
}

int q, t[N<<1][N<<1];
string s;
signed main() {
    fast;
    cin >> n >> m >> q;
    rep(i,n) {
        cin >> s; s = ' ' + s;
        rep(j,m) t[i][j] = s[j] - '0';//第1象限：原样
    }
    rep(i,n) rep(j,m) t[i][j+m] = 1-t[i][j];//右上：水平反
    rep(i,n) rep(j,m) t[i+n][j] = 1-t[i][j];//左下：垂直反
    rep(i,n) rep(j,m) t[i+n][j+m] = t[i][j];//右下：原样（双反=原样）
    rep(i,n<<1) rep(j,m<<1) sum[i][j] = sum[i-1][j]+sum[i][j-1]-sum[i-1][j-1]+t[i][j];
    for (int x1, y1, x2, y2; q > 0; q--) {
        cin >> x1 >> y1 >> x2 >> y2;
        int res = solve(x2, y2); res -= solve(x2,y1-1);
        res -= solve(x1-1,y2); res += solve(x1-1,y1-1);
        cout << res << '\n';
    }
    return 0;
}