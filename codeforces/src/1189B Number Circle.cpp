//
// Created by Psy.C on 2026/12/22.
//

/**
真正学会的起点..
b[] 已升序排序。
t 轮流取 0/1：偶数次取 b[i] 放到数组前端，奇数次取 b[i] 放到后端，从两端往中间填。
但注意这里循环 i 从小到大、b[i] 是升序取的，却交替从前、后填——实际是把小值交错分布在两端、大值留在中间空位附近
用 a[0]=a[n] 和 a[n+1]=a[1] 把数组虚拟成环（首尾相连的相邻关系）。
遍历每个位置 i，若出现 a[i] >= (前一个+后一个) 则违反严格小于 → 输出 NO。
能全数通过上述检查就输出 YES 和排好的环序列。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 1; i <= n; ++i)
#define int long long
using namespace std;
template<class T>
void read(T& x) {
    int f = 0, ch = 0; x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
}
constexpr int N = 1e5+5;
int n, a[N], b[N];
signed main() {
    fast;
    read(n);
    rep(i,n) read(b[i]);
    sort(b+1,b+n+1);
    int l = 1, r = n, t = 0;
    rep(i,n) {
        if (t == 0) a[l++] = b[i]; else a[r--] = b[i];
        t = 1 - t;
    }
    a[0] = a[n]; a[n+1] = a[1];
    rep(i,n) if (a[i] >= a[i-1]+a[i+1]) { cout << "NO\n"; return 0; }
    cout << "YES\n";
    rep(i,n) cout << a[i] << ' ';
    return 0;
}