//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
读 n。
读 a[i]，然后立刻把它换成它的贡献系数：a[i] * i * (n-i+1)。
这个 i*(n-i+1) 表示：位置 i 在多少个长度为 i..n 的和里出现。
贡献分解：若目标是最后求「所有子数组和」相关的值（这类题常是每个位置 i 对答案的贡献 = a[i] × 该位置出现次数），位置 i 出现的子数组个数 = 左端点可取个数(i) × 右端点可取个数(n-i+1) = i*(n-i+1)。这就是 a[i]*i*(n-i+1) 的由来。
再读 b[i]（原题里 b 是要和 a 配对乘起来的另一个数组）
a 升序排序。
b 先升序、再 reverse → 变成降序
⚠️ 细节：a[i]%mod * b[i] 中，a[i] 已经是乘过 i*(n-i+1) 的大数，先 %mod 防溢出，再乘 b[i]（b 没取模）。(long long) 运算下一般仍可能溢出，但这里是 int（long long，因为 #define int long long），所以能承受。严格应按 (a[i]%mod) * (b[i]%mod) % mod 更稳妥

*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
#define int long long
using namespace std;

constexpr int N = 2e5+10, mod = 998244353;
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int n, a[N], b[N], s;
void solve() {
    n = rd();
    rep(i,n) a[i] = rd(), a[i] = a[i]*i*(n-i+1);
    rep(i,n) b[i] = rd();
    sort(a+1,a+n+1);
    sort(b+1,b+n+1), reverse(b+1, b+n+1);
    rep(i,n) s = (s+a[i]%mod*b[i])%mod;
    cout << s << '\n';
}

signed main() {
    fast;
    solve();
    return 0;
}