//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
读入长度 n 和字符串 s（下标从 0 开始）
从左往右找第一个满足 s[i] < s[i-1] 的位置 i（出现逆序，说明把此处较小的字符往前放可让字典序变小）。
找到后，置 f=1，并从 i+1 开始向右延伸 j，条件是 s[j] < s[j-1]（连续递减），找到这段递减的末尾。
注意：这里对 j 的循环有一处顺序问题——条件里先访问 s[j] 再判 j<len，i 是首个逆序所以 j 至少从 i+1 开始，实际在多数样例正常。逻辑意图是找一段连续的递减段 [i, r]
若找到逆序：输出 YES 和区间 [l, r]（交换该区间的首尾/对该区间操作，令字典序变小）。
否则输出 NO（原串已是非递减，无法通过交换变小）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int n, l, r;
string s;
int main() {
    fast;
    cin >> n >> s;
    bool f = 0;
    for (int i = 1, len = s.length(); i < len; i++) if (s[i] < s[i-1]) {
        f = 1;
        int j;
        for (j = i+1; s[j] < s[j-1] && j < s.length(); j++) {}
        l = i, r = j;
        break;
    }
    if (f) cout << "YES " << l << ' ' << r << '\n';
    else cout << "NO\n";
    return 0;
}