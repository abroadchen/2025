//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
cnt[花色][牌面]：标记每种花色的哪些牌面出现过（1 表示有）。
mp：统计每种具体牌（如 "3s"）出现次数（判断刻子用）
p->second 是每种牌的出现次数。
mx1 = 出现次数最多的那种牌的数量（刻子方向最多能凑几张，相同一副牌）
对每种花色，检查连续三张 j-1, j, j+1：
i[k] 在 k∈[1..9] 时表示该牌面是否出现（1/0），越界 j+1=10 或 j-1=0 自动为 0。
x = 连续三张中已拥有的张数。
mx2 = 所有（花色×位置）中，顺子方向上最多已衔接的张数
mx = max(mx1, mx2) = 当前已能凑成的最大面子长度（刻子方向或顺子方向取最优）。
一个面子要 3 张，所以最少还需补 3 - mx 张到齐 3 张成型。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

string t;
int cnt[3][15], mx1, mx2;
map<string,int> mp;
int main() {
    fast;
    for (int i = 0; i < 3; i++) {
        cin >> t;
        if (t[1] == 's') cnt[0][t[0]-'0'] = 1;
        else if (t[1] == 'p') cnt[1][t[0]-'0'] = 1;
        else if (t[1] == 'm') cnt[2][t[0]-'0'] = 1;
        mp[t]++;
    }
    auto p = mp.begin();
    while (p != mp.end()) {
        mx1 = max(mx1, p->second);
        ++p;
    }
    for (auto &i : cnt) for (int j = 1; j <= 9; j++) {
        int x = i[j+1]+i[j]+i[j-1];
        mx2 = max(mx2, x);
    }
    cout << 3-max(mx1,mx2) << '\n';
    return 0;
}