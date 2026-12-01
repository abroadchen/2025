//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
分支 A：(x%10) * dfs(dfs, x/10)

保持当前最低位 x%10 不变，递归求解去掉最低位后的 x/10，两者相乘。
分支 B：9 * dfs(dfs, x/10 - 1)

把最低位替换为 9，并把前一位减 1（产生退位），递归求解 x/10 - 1，再乘 9。
取两分支的较大值
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define int long long
using namespace std;

int x;
signed main() {
    fast;
    cin >> x;
    auto dfs = [&](auto dfs, int x) {
        if (x < 10) return max(x,(int)1);//把 0 当作 1 处理（因为乘积中不希望有 0）
        return max((x%10)*dfs(dfs,x/10),9*dfs(dfs,x/10-1));
    };
    cout << dfs(dfs,x) << '\n';
    return 0;
}