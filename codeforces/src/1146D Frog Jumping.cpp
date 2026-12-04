//
// Created by Psy.C on 2026/12/4.
//

/**
真正学会的起点..
从 0 出发，沿 +a / -b 递归，标记已访问。用 lst 记录了一次 DFS 访问到的点数，i 是当前 DFS 的可达上界（只能到 ≤ i）
对每个新上界 i，如果 i-a 已可达就继续 DFS，把新增点数 lst 累进 ans
当 m 很大时，不可能逐点 DFS，改用裴蜀定理 + 等差求和一次性算出余下所有可达点数（c = gcd(a,b) 决定周期性规律）。
这是一个典型结论：当上界足够大后，可达点的集合会进入以 gcd(a,b) 为周期的规律，于是可以 O(1) 求和

1. d - i + 1
第 1 段：从当前位置 i 到 d 之间，有多少个“不能整除 c 的特殊开头项”，每项加的是“按某个递增规律”的值（即前面的循环 if(i%c==0) break; ans+=i/c+1;）。
这一段是处理从 i 走到第一个能被 c 整除的点之前的过渡项。
2. (m/c-1+i/c)*(m/c-1-i/c+1)/2 * c
第 2 段：从“第一个能整除 c 的点”开始到接近 m 的整段，贡献是一个等差数列的求和：
等差项的首项、末项分别是 m/c-1 和 i/c（注意这里是 i/c 和 m/c，即整除后的商）。
(首+末)×项数/2 就是等差数列求和公式。
项数 = (m/c-1) - (i/c) + 1。
再乘 c，把“每单位商”对应的实际贡献放大回来。
这一段是利用每个可达点按 c 分组的等差规律，把中间一大段 O(m) 的逐个累加压缩成 O(1) 公式。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

constexpr int N = 1e6+5;

bool v[N];
int lst, a, b, i;
void dfs(int x) {
    if (v[x]) return;
    lst++; v[x] = 1;
    if (x+a <= i) dfs(x+a);
    if (x-b >= 0) dfs(x-b);
}

int m, ans;
signed main() {
    fast;
    cin >> m >> a >> b;
    int k = a+b-1; dfs(0); ans += lst;
    for (i = 1; i <= min(k,m); i++) {
        if (i-a >= 0 && v[i-a]) dfs(i);
        ans += lst;
    }
    if (m < k) { cout << ans << '\n'; return 0; }
    int c = __gcd(a,b);
    for (i = k+1; i <= m; i++) {
        if (i%c == 0) break;
        ans += i/c+1;
    }
    int d = m/c*c-1;
    ans += d-i+1+(m/c-1+i/c)*(m/c-1-i/c+1)/2*c;
    for (i = d+1; i <= m; i++) ans += i/c+1;
    cout << ans << '\n';
    return 0;
}