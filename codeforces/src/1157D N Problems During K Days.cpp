//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
n 先减去最小递增序列 1..m 的和 m(m+1)/2。
调整后：n 表示额外能加到这 m 个数上的总量。
若调整后 n>=0，意味着原始 n 至少够构造最小递增序列
n < 0：原始 n 连最小序列 1..m 都给不起 → 无解。
n == m-1 && 1 < m < 4：一个特殊情况无解。
m=2 或 m=3 时，若恰好 n == m-1（即剩余恰好是 m-1）则判 NO。
这是为了避免"给最后一个数加太多导致不再严格递增"的构造失败（见下方推导）
对每个 i（第 i 个数，原始最小值是 i），加上分配量输出：
基础：i（最小序列的值）
+ n/m：均匀地给每个数加 n/m（整除）
+ (i > m - n%m + 1)：把余数 n%m 分配到靠后的 n%m 个数上（保证递增且大数多加点）
+ (n%m && i==m)：最后一个数若有剩余余数，再多加 1（处理边界）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

ll n, m;
int main() {
    fast;
    cin >> n >> m; n -= m*(m+1)/2;
    if (n < 0 || n == m-1 && m > 1 && m < 4) cout << "NO\n";
    else {
        cout << "YES\n";
        for (int i = 1; i <= m; i++)
            cout << i+n/m+(i>m-n%m+1)+(n%m&&i==m) << ' ';
    }
    return 0;
}