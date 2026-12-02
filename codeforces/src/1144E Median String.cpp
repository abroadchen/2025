//
// Created by Psy.C on 2026/12/2.
//

/**
真正学会的起点..
读入两个长度均为 n 的字符串，把每个字符 'a'-'z' 转成数字 0-25 存入 a[] 和 b[]
从低位到高位（i 从 n 到 1），把 a[i]+b[i] 加到 c[i]()，进行 基26 进位：
进位量加到 c[i-1]（更高位）。
当前位取模 26。
结果 c[] 就是 A + B 的和，按 26 进制存储（c[0] 是最高可能的进位位）
把 c[]（和）‍除以 2，得到 (A+B)/2，即两个串的中位数：
当前位商 c[i]/2 存入 a[i]。
余数 c[i]%2 乘 26 加到下一位（模拟除法进位，因为 26 进制的一位折到低位是 ×26）
把数值转回字符 'a'+值 并输出
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
using namespace std;

constexpr int N = 2e5+5;
int n, a[N], b[N], c[N];
int main() {
    fast;
    cin >> n;
    rep(i,n) { char ch; cin >> ch; a[i] = ch - 'a'; }
    rep(i,n) { char ch; cin >> ch; b[i] = ch - 'a'; }
    for (int i = n; i >= 1; i--) {
        c[i] += a[i] + b[i];
        c[i-1] += c[i]/26; c[i] %= 26;
    }
    int s = 1;
    if (c[0]) s--;
    fill(a+s,a+1+n,0);
    for (int i = s; i <= n; i++) {
        a[i] = c[i]/2;
        c[i+1] += c[i]%2*26;
    }
    rep(i,n) cout << (char)(a[i]+'a');
    return 0;
}