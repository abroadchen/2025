//
// Created by Psy.C on 2026/12/13.
//

/**
真正学会的起点..
把六个"幸运数"映射成其在目标序列中的位置 1-6，方便用 ans[1..6] 计数
ans[k] 表示"已完整形成的、以第 k 个幸运数结尾的不完全计数"。
遇到「4」：无条件 ans[1]++。
遇到非「4」的数（位置 k>1）：只有当前一个位置（k-1）的计数大于当前 k 的计数时才 ans[k]++。这样保证每个数被"拼接"到前一段之后，不会乱序。
这等价于统计最多能构造多少个有序的完整 6 连子序列——ans[6] 就是完整序列的个数
完整序列个数 = ans[6]（最后一个位置 42 的计数）。
每个完整序列消耗 6 个数，总保留 6×ans[6] 个，需要删掉 n - 6×ans[6] 个
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

map<int,int> mp;
int n, ans[10];
int main() {
    fast;
    mp[4] = 1; mp[8] = 2; mp[15] = 3; mp[16] = 4; mp[23] = 5; mp[42] = 6;
    cin >> n;
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        if (mp[x] == 1) ans[mp[x]]++;
        else if (ans[mp[x]-1] > ans[mp[x]]) ans[mp[x]]++;
    }
    cout << n-6*ans[6] << '\n';
    return 0;
}