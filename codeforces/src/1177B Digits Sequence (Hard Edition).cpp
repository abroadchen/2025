//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
l 累加前 i 档总位数，直到超过 k，锁定 h=第 k 位属于几位数（1-9 是 h=1，10–99 是 h=2…）
l = 不含第 h 档时已占位数，k-l = 在第 h 档内的偏移量
z = 这一档最小的数；
(k-l)/h = 偏移整数个数，加上 z 得到目标数 g；
(k-l)%h = 在该数内第几位；
边界修正：若 t2==0（正好落在某数最后一位/整除），退一格到 g-1 的最后一位
a[j] 是 g 的最高位（因为逆序存，最后存的是最高位）。
第 t2 位（从最高位算）在下标 j-t2+1，输出

位数为 1 的数：从 1 到 9，即 10-1 = 9 个；
位数为 2 的数：从 10 到 99，即 100-10 = 90 个；
位数为 3 的数：从 100 到 999，即 1000-100 = 900 个；
位数为 i 的数：从 10^(i-1) 到 10^i - 1，正好 10^i - 10^(i-1) = 9 × 10^(i-1) 个。
所以：
pow(10,i) - pow(10,i-1) = 位数为 i 的自然数一共有多少个（= 9 × 10^(i-1)）
再乘以 i（每个数有 i 位）= 这一档全部数字总共占多少位
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

constexpr int N = 22;
ll k, l, h, j;
int a[N];
int main() {
    fast;
    cin >> k;
    for (int i = 1; i <= 12; i++) {
        l += i*(pow(10,i)-pow(10,i-1));
        if (l >= k) { h = i; break; }
    }
    l -= h*(pow(10,h)-pow(10,h-1));
    ll z = pow(10,h-1), t1 = (k-l)/h, t2 = (k-l)%h, g = z + t1;
    if (t2 == 0) g--, t2 = h;//修正保证落到前一个整数的最末位
    while (g > 0) { a[++j] = g%10, g/=10; }
    cout << a[j-t2+1];
    return 0;
}