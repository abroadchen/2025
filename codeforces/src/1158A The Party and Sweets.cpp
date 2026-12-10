//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
多组测试（while(cin>>... )）。
读入每行最小值 b、每列最大值 g，各升序排列
判可构造性：全局最大的“行最小值”b[n-1] 若大于全局最小的“列最大值”g[0] → 无法构造，输出 -1。
因为存在一个格子同时属于某行和某列，该格的值既要 >= b[n-1]（作为行最小值下的行内最大…实际是行最小值上界）又要满足列最大值，会造成矛盾，故不可行
情况1：b[n-1] == g[0]（全局行最小值=全局列最大值）‍
这种情况下，存在交叉点可以"兼容"两极端，构造最省：
前 n-1 行每行填 m 个 b[i]（该行最小值恰好 = b[i]，且都不触发更大列最大值）。
最后一行填 g[i]（即整列最大值所在），这样第0..m-1列的列最大值由这行提供 = g[i]。
元素和 = Σ_{i<n-1} b[i]*m + Σ_j g[j]。
情况2：b[n-1] > g[0]（其实这里 else 覆盖的是 b[n-1] < g[0] 且不相等）‍
这是 b[n-1] < g[0] 的情形（否则已在上面 NO 分支拦截过 b[n-1] > g[0]）。
构造思路：同样先 Σ_{i<n-1} b[i]*m，但得把多出来的部分省掉并把列最大值塞进去：
- b[n-2]：把第 n-2 行的最小值那格（原本是 b[n-2]）替换/让位给更大的值。
+ g[0]：第 n-2 行被改为放 g[0]（满足某列最大值）。
+ b[n-1]：第 n-1 行填全局最大行最小值。
其余列 g[1..m-1] 累加。
这样利用"第二大行最小值除以填补列最大值"实现最小代价。
输出每种构造的最小元素和。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<(n); i++)
#define ll long long
using namespace std;

constexpr int N = 1e5+10;
ll n, m, b[N], g[N];
int main() {
    fast;
    while(cin >> n >> m) {
        rep(i,n) cin >> b[i];
        rep(i,m) cin >> g[i];
        sort(b,b+n); sort(g,g+m);
        if (b[n-1] > g[0]) cout << "-1\n";
        else {
            ll sum = 0;
            if (b[n-1] == g[0]) {
                rep(i,n-1) sum += b[i]*m;
                rep(i,m) sum += g[i];
            } else {
                rep(i,n-1) sum += b[i]*m;
                sum = sum - b[n-2] + g[0] + b[n-1];
                for (int i = 1; i < m; i++) sum += g[i];
            }
            cout << sum << '\n';
        }
    }
    return 0;
}