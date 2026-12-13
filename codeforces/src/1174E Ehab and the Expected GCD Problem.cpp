//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
add:模加法（一次减法优化）;
upd:累加取模;
f(x)=n/x:统计 [1,n] 内能被 x 整除的个数（容斥常用）
先让 cnt 增长到 1<<cnt > n,然后 cnt--,即在解里的最大满足 2^cnt ≤ n 的指数
只放 1 个数时,合法的形式是 2^cnt（纯 2 的幂、不含因子 3）;
若 2^(cnt-1)*3 ≤ n,则 2^(cnt-1)*3 这种"含一个 3"的形式也在 [1,n] 内,也可作为起点。
这里 [x][0/1] 的 0/1 表示是否含有因子 3。
标准的"数 N 可分解为准 (2^a·3^b·...) 形式"的计数 DP。
p = i&1 / q = (i-1)&1 是滚动数组:只保留相邻两层的 DP（减少内存）。每轮先清零当前层。
每种转移的含义（都用容斥 f(A) - f(B) 计数 [1,n] 中"能被 A 整除但不能被 B 整除"的个数）:
转移	含义
dp[x][0] += dp[x][0] * (f(2^x) - (i-1))	延续纯 2 幂,新增一个"2^x 形式"的数（除去已用 i-1 个）
dp[x][1] += dp[x][1] * (f(3·2^x) - (i-1))	延续含 3 形式
dp[x][0] += dp[x+1][0] * (f(2^x) - f(2^(x+1)))	从更大的 2 指数降级选数
dp[x][1] += dp[x+1][1] * (f(3·2^x) - f(3·2^(x+1)))	含 3 形式的降级
dp[x][0] += dp[x][1] * (f(2^x) - f(3·2^x))	从含 3 形式转为纯 2 形式
其中乘上的因子就是当前可选新数的个数（可取值范围 = 该形式的数量 − 已用的 i−1 个,或用容差区间）。
n&1 取滚动数组最终层;
输出 [0][0]:即"2 的指数 = 0、不含因子 3"时的方案数,表示最终所有数都降为 x=0,含 3 的标志归 0——对应"从 2^cnt 一路降到 2^0"的完成态。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

constexpr int N = 30, mod = 1e9+7;

int add(int x, int y) { return x+y < mod ? x + y : x - mod + y; }
void upd(int &x, int y) { x = add(x, y); }
int n;
int f(int x) { return n/x; }

int cnt, dp[2][N][2];
signed main() {
    fast;
    cin >> n;
    for (cnt = 0; 1<<cnt <= n; cnt++) {}
    cnt--; dp[1][cnt][0] = 1;
    if ((1<<(cnt-1))*3 <= n) dp[1][cnt-1][1] = 1;
    for (int i = 2; i <= n; i++) for (int x = 0; x <= cnt; x++) {
        int p = i&1, q = (i-1)&1; dp[p][x][0] = dp[p][x][1] = 0;
        upd(dp[p][x][0],dp[q][x][0]*add(f(1<<x),mod-(i-1))%mod);
        upd(dp[p][x][1],dp[q][x][1]*add(f((1<<x)*3),mod-(i-1))%mod);
        upd(dp[p][x][0],dp[q][x+1][0]*add(f(1<<x),mod-f(1<<(x+1)))%mod);
        upd(dp[p][x][1],dp[q][x+1][1]*add(f((1<<x)*3),mod-f((1<<(x+1))*3))%mod);
        upd(dp[p][x][0],dp[q][x][1]*add(f(1<<x),mod-f((1<<x)*3))%mod);
    }
    cout << dp[n&1][0][0] << '\n';
    return 0;
}