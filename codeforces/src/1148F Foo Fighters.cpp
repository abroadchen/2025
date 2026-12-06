//
// Created by Psy.C on 2026/12/5.
//

/**
真正学会的起点..
有 n 组数据，每组有 (v[i], a[i])。
v[i] 是该组选择的收益系数（可正可负）。
a[i] 是二进制掩码 / 向量。
求一个答案值 res（63 位内），使得：
对每个 i，如果 res & a[i] 的某种条件成立就翻转 v[i] 的符号，最终所有 v 的和被最大化

若初始总和 s < 0，把所有 v 取反。意义：先让总收益尽量为正，便于后续贪心（等价于把答案整体取反方向）
mb[i] = a[i] 的最高有效位（二进制位数，即 floor(log2(a[i]))+1）。用右移循环计算
对每一位 i（0..62）：
找出所有 mb[j] == i+1 的项（即最高位正好是第 i 位的那些），累加它们的 v[j] 得到 sum。
若 sum > 0：
把 res 的第 i 位置 1（res |= 1<<i）。
然后对所有 a[j] 在第 i 位为 1 的项，翻转 v[j] 的符号（v[j] = -v[j]）
输出最终构造出的答案 res

sum 是该位"未处理前"的净收益；若为正，就"选取"这一位（置 1），并消元——把所有带该位的向量的 v 翻转，等于把这一位的贡献"消掉/规范化"，为更高位的判断做准备。这是高斯消元式贪心：从低位向高位，用当前位的正收益决策，翻转后消除该位对后续高位的影响。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=n; i++)
#define ll long long
using namespace std;

constexpr int N = 3e5+5;
template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}

int n, v[N], mb[N];
ll a[N], s, res;
int main() {
    fast;
    read(n);
    rep(i,n) read(v[i]), read(a[i]), s += v[i];
    if (s < 0) rep(i,n) v[i] = -v[i];
    rep(i,n) for (ll x = a[i]; x; x >>= 1) mb[i]++;
    for (int i = 0; i < 63; i++) {
        ll sum = 0;
        rep(j,n) if (mb[j] == i+1) sum += v[j];
        if (sum > 0) {
            res |= 1ll<<i;
            rep(j,n) if (a[j]>>i&1) v[j] = -v[j];
        }
    }
    cout << res << '\n';
    return 0;
}