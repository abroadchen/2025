//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
循环体是空的({}),只是利用自增推进 i;
退出条件:i*2-1 >= n。
也就是说:m = 满足 m*2 - 1 >= n 的最小整数。
所以 m = ceil((n+1)/2)。
这是一个"伪 while / for"写法,本质是求 m 的最小值。
输出这个最小边长 m(第一行)。
坐标生成的规则:

当 i ≤ m:输出点 (1, i) —— 即第一行、第 i 列;
当 i > m:输出点 (i-m+1, m) —— 即 第 (i-m+1) 行、第 m 列。
所以这些点分成两组:

前 m 个点:排在第 1 行,横坐标 1,纵坐标从 1 到 m;
后 (n-m) 个点:排在第 m 列,纵坐标 m,横坐标从 2 到 n-m+1。
这正好形成一个 L 形:

(1,1) (1,2) (1,3) ... (1,m)
 (2,m)
 (3,m)
 ...
(n-m+1, m)
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, m;
int main() {
    fast; int i;
    cin >> n;
    for (i = 1; i*2-1 < n; i++) {}
    m = i;
    cout << m << '\n';
    for (i = 1; i <= n; i++) {
        if (i <= m) cout << "1 " << i;//第一段:i 属于 [1, m]
        else cout << i-m+1 << ' ' << m;//第二段:i 属于 [m+1, n]
        cout << '\n';
    }
    return 0;
}