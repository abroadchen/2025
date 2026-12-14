//
// Created by Psy.C on 2026/12/14.
//

/**
真正学会的起点..
t=i 临时变量，不断 t%10 取个位存到 a[h]，再 t/=10，直到 t=0。
由于从个位开始取出，a[] 里是 倒序 的各数位（个位在 a[1]）。tot 记录位数
从 a[tot] 到 a[1] 遍历，即把 i 的数位按正确顺序（最高位在前）‍写入序列 b，cnt 记录已写位数。
i++ 处理下一个自然数
循环到 cnt > k（序列长度超过或等于 k）时停止，输出 b[k]
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 1e4+5;

int k, cnt, t, a[10], tot, h = 1, i = 1, j = 1, b[N];
int main() {
    fast;
    cin >> k;
    while (cnt <= k) {
        t = i;
        do { a[h] = t%10; t /= 10; tot++; h++; } while (t);
        h = 1;
        for (; tot >= 1; tot--) { b[j] = a[tot]; j++; cnt++; }
        i++;
    }
    cout << b[k] << '\n';
    return 0;
}