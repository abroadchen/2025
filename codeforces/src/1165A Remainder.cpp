//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
a[N]：数组版存二进制位（用于 n 较大的情况）。
f：unsigned long long，把串压成一个整数（用于 n 较小的情况）
读入 n（位数）、x（要操作的位数）、y（某个目标位置）。
y += 1：把题目里的 0-based 下标转成 1-based（这里 y 存的是 1-based 的目标位）
n ≥ 32：位数多，用 int a[] 数组逐个存每一位。
n < 32：位数少（不超过 32），可以用 ull 的位压缩成一个整数 f 来处理
逐个读字符 k，k-'0' 转成 0/1。
关键：反转存储。a[n-i+1]，当 i=1 时存到 a[n]，i=n 时存到 a[1]。
这样 a[j] 就表示从低位起第 j 位（即原来的第 j 位），下标与后面统一按"位置 i"处理
同样读字符。
w = n-i+1：同样是反转后的位号（对应数组方案的 a[w]）。
k=='1'：把 f 的第 w-1 位置 1（f |= 1<<(w-1)）。
k=='0'：执行 f = f | !(1<<(w-1))。
⚠️ 这里有个逻辑 bug：f | !(1 << (w-1))。

!(1<<(w-1))：当 w-1 ≥ 1 时，1<<(w-1) 非零，取非得 0；当 w-1 == 0（即 w==1）时，1<<0 == 1，取非得 0。总之 !(...)永远等于 0（因为位移结果总是非零）。
所以 f | 0 = f，这一行什么都不做。也就是说"0 分支"是无效代码，对 f 没有任何影响。
意图上应该写的是"把那一位设为 0"，即 f &= -(1<<(w-1))，或者干脆不设置。但实际写出来的这行不会报错、也不会破坏已有 bit，属于"死代码"。因为 f 初始为 0，且只有"1"分支真正置位，功能上结果其实是对的（0 位本来就该为 0）
（方案 B 用 (f>>(i-1))&1 替代 a[i]，含义完全一致：a[i] 就是第 i 位。）
对除 y 外的每个位置 i（1..x）‍：要求该位为 1，若当前为 0 则需翻转（ans++）。代码里 if (a[i]) 判断是否为 1，若为 1 不计数，若为 0 计数 +1 → 即"需要翻转的次数"。
对位置 y（当 y≤x 时）：要求该位为 0，若当前为 1 则需翻转（if (!a[i]) ans++）。
最终 ans = 满足所有目标所需的最少翻转次数。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; i++)
#define ull unsigned long long
using namespace std;

constexpr int N = 5e5+5;
int n, x, y, a[N], ans;
ull f;
int main() {
    fast;
    cin >> n >> x >> y; y += 1;
    if (n >= 32) {
        rep(i,n) { char k; cin >> k; a[n-i+1] = k-'0'; }
        rep(i,x) {
            if (i != y) { if (a[i]) ans++; }
            if (i == y) if (!a[i]) ans++;
        }
        cout << ans << '\n';
    } else {
        rep(i,n) {
            char k; cin >> k; int w = n-i+1;
            if (k == '1') f = f|1<<(w-1);
            if (k == '0') f = f|!(1<<(w-1));
        }
        rep(i,x) {
            if (i != y) { if (f>>(i-1)&1) ans++; }
            if (i == y) if (!(f>>(i-1)&1)) ans++;
        }
        cout << ans << '\n';
    }
    return 0;
}