//
// Created by Psy.C on 2026/12/24.
//

/**
真正学会的起点..
t = "RGB" 作为循环模式，通过下标取模得到任意循环偏移下的目标字符
外层 j：长度为 k 的滑动窗口起点（共 n-k+1 个）。
中层 o：目标循环串的 3 种起点。
内层 p：窗口内第 p 个字符应与 t[(p+o)%3] 匹配，不匹配计数 +1。
取所有 (窗口, 偏移) 组合下的最小修改数。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

string t = "RGB", s;
int q, n, k, ans;
int main() {
    fast;
    cin >> q;
    while (q--) {
        cin >> n >> k >> s; ans = 1e9;
        for (int j = 0; j < n-k+1; ++j)
            for (int o = 0; o < 3; ++o) {//枚举循环起点偏移 o（0=RGB,1=GBR,2=BRG）
                int cur = 0;
                for (int p = 0; p < k; ++p)//遍历窗口内每个位置
                    if (s[j+p] != t[(p+o)%3]) ++cur;
                ans = min(ans,cur);
            }
        cout << ans << '\n';
    }
    return 0;
}