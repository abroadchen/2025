//
// Created by Psy.C on 2026/12/12.
//

/**
真正学会的起点..
sum = 总权重;
sx = 好元素权重和,sy = 坏元素权重和;
把 0(坏)改成 -1:令好 = +1、坏 = −1,统一处理"抽到后权重 ±1"
对每一个目标元素 t,独立做一次 DP:
i:已抽次数(0..m);
j:这 i 次里,属于"好"的抽取次数(即净正向贡献次数 j),i-j 为坏次数;
k:这 i 次里,恰好抽中目标元素 t 的次数。
f[i][j][k] = 到达该状态的概率(模意义)
int S = sum + a[t] * (j - (i - j));   // 当前总权重的估算
int now = w[t] + a[t] * k;            // 目标元素当前权重
int ka = (a[t] > 0 ? sx : sy) + j * a[t];  // 与 t 同类元素的权重和(估算)
int kb = S - ka;                      // 与 t 异类元素的权重和(估算)
j-(i-j)=2j-i:好抽取比坏抽取多的净次数,每次好抽 +1、坏抽 −1,故总权重变化 = a[t]*(2j-i)(以 t 的符号为方向);
now:目标元素被抽中 k 次后的当前权重 w[t] + a[t]*k;
ka:与 t 同类的其他元素权重和;kb:异类的权重和
抽到异类:j、k 都不变;
抽到目标 t:j 和 k 都 +1(权重 now);
抽到同类但非 t:j +1,k 不变(权重 ka−now)。
概率 = 该情况权重 / 总权重 S,I = inv(S) 是模逆元
对完成 m 次的每个终态 (j,k),用目标元素的最终权重 w[t]+a[t]*k 乘概率求和。res 即元素 t 被抽中次数的期望(模意义)。
对每个 t 输出后 memset(f,0,...) 清空,分别处理下一个元素。总复杂度 O(n·m³) ≈ 55×2500 级别,n≤50,可行
*/
#include <bits/stdc++.h>
#define int long long
#define rep(i,a,b) for (int i=(a); i<=(b); i++)
using namespace std;

const int N = 55, mod = 998244353;
int n, m, sum, sx, sy, a[N], w[N], f[N][N][N];
int inv(int a, int b = mod - 2) {
    int res = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1) res = res * a % mod;
    return res;
}
void add(int &x, int y) { if ((x += y) > mod) x -= mod; }
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> n >> m;
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, n) cin >> w[i];
    rep(i, 1, n) {
        sum += w[i];
        if (a[i]) sx += w[i]; else sy += w[i];
        if (!a[i]) a[i] = -1;
    }
    rep(t, 1, n) {
        f[0][0][0] = 1;
        int res = 0;
        rep(i, 0, m - 1) {
            rep(j, 0, i) {
                rep(k, 0, j) {
                    int S = sum + a[t] * (j - (i - j)), I = inv(S), now = w[t] + a[t] * k,
                        ka = ((a[t] > 0 ? sx : sy) + j * a[t]), kb = S - ka;
                    add(f[i + 1][j][k], f[i][j][k] * kb % mod * I % mod);
                    add(f[i + 1][j + 1][k + 1], f[i][j][k] * now % mod * I % mod);
                    add(f[i + 1][j + 1][k], f[i][j][k] * (ka - now) % mod * I % mod);
                }
            }
        }
        rep(j, 0, m) rep(k, 0, j) add(res, (w[t] + a[t] * k) * f[m][j][k] % mod);
        cout << res << endl;
        memset(f, 0, sizeof f);
    }
    return 0;
}