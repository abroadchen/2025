//
// Created by Psy.C on 2026/12/8.
//

/**
真正学会的起点..
t = |a-b|：差值的绝对值。
mn：当前记录的最小 lcm，初始化为极大值 1<<62。
p：当前记录的答案 k，初始 0。
枚举 t 的所有因子。i 从 1 到 √t，若 t % i == 0 则 i 和 t/i 都是因子。这样 O(√t) 枚举所有因子
对于因子 d，要找最小的非负 k 使 a+k 是 d 的倍数：

a % d 是 a 除以 d 的余数，(d - a%d) % d 就是使 a+k ≡ 0 (mod d) 的最小非负 k。
k1 对应因子 d = i，k2 对应因子 d = t/i。
这样 gcd(a+k, t) 就至少包含因子 d
计算两种 k 对应的 lcm（最小公倍数）：

公式 lcm(x,y) = x/gcd(x,y)*y（先除后乘防溢出）。
a1 是取 k=k1 时的 lcm，a2 是取 k=k2 时的 lcm。
注意这里 gcd 用的是 (a+k, b+k) 的真实最大公约数，而不是估算的因子 d——因为要算准确的 lcm
如果当前计算的 lcm 比记录的最小值 mn 更小，就更新最小 lcm 和对应答案 k
输出使 lcm 最小的那个 k。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

ll a, b;
int main() {
    fast;
    cin >> a >> b;
    ll t = abs(a-b), mn = 1ll<<62, p = 0;
    for (int i = 1; i*i <= t; i++) if (t%i == 0) {
        ll k1 = (i-a%i)%i, k2 = (t/i-a%(t/i))%(t/i);
        ll a1 = (a+k1)/__gcd(a+k1,b+k1)*(b+k1);
        ll a2 = (a+k2)/__gcd(a+k2,b+k2)*(b+k2);
        if (mn > a1) { mn = a1; p = k1; }
        if (mn > a2) { mn = a2; p = k2; }
    }
    cout << p;
    return 0;
}