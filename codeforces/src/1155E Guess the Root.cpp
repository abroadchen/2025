//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
int f[M];          // 采集到的已知点 f[i] = f(i), i=0..10
int v[N+50];       // 逆元表
int o[N+50];       // 阶乘表 (mod N)
拉格朗日插值：对 n=11 个点 (i, f[i])，计算
z = ∏(x-i) 是所有 (x-j) 的乘积。
对每个 i，k 计算项 f[i] * (z/(x-i)) * 1/(i-j) 乘积。(z/(x-i)) 用逆元 v[x-i]。
分母 ∏_{j≠i}(i-j) = (−1)^{10−i}·i!·(10−i)!，用 o[i]·o[10-i] 表示，符号由 10-i&1 决定（奇数次取负）。
累加 q，最后 q*z 得到 f(x) mod N
o[i] = i! 阶乘 mod N。
v[i] 用线性求逆元公式 v[i] = (N - N/i) * v[N%i] % N（N 是质数）
先向判题机询问 f(0)..f(10)（11 个点，足够确定次数 ≤10 的多项式）。
然后枚举 x=0..N-1，用插值计算 f(x)，若为 0 则找到根，输出 ! x。
若全范围无根，输出 ! -1
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for (int i=j; i<=k; ++i)
#define int long long
using namespace std;

constexpr int N = 1e6+3, M = 20;

int f[M], v[N+50], o[N+50];
int func(int x) {
    if (x <= 10) return f[x];
    int z = 1, q = 0;
    rep(i,0,10) z = z*(x-i)%N;
    for (int i = 0, k; i <= 10; ++i)
        k = f[i]*v[x-i]%N*v[o[i]]%N*v[o[10-i]]%N, q = 10-i&1?(q+N-k)%N:(q+k)%N;
    return q*z%N;
}

signed main() {
    fast;
    for (int i = o[0] = 1; i <= N; ++i) o[i] = o[i-1]*i%N;
    v[1] = 1;
    rep(i,2,N-1) v[i] = (N-N/i)*v[N%i]%N;
    rep(i,0,10) {
        cout << "? " << i << endl;
        cin >> f[i];
    }
    rep(i,0,N-1) if (!func(i)) {
        cout << "! " << i << endl;
        return 0;
    }
    cout << "! -1" << endl;
    return 0;
}