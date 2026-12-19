//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
a 是目标串，b 是源串。
如果 b 比 a 短，a 不可能由 b 删字符得到（因为只能删不能加）→ NO
双指针：i 遍历 a，j 遍历 b。
(a) 当 a[i] != b[j] 且 j 还没越界时，说明 b 当前字符不是 a 想要的，需要跳过 b 的字符。但要检查它能否被删
若 j==0（b 的第一个字符）：第一个字符绝不能删（因为是某重复组的第一个）→ 匹配失败，j=m 强制结束。
若 b[j]!=b[j-1]：这个字符是新出现（和前一个不同）‍，它不能通过"删重复"去掉 → 匹配失败。
否则（b[j]==b[j-1]，是重复块的多余字符）→ j++ 跳过，继续找。
(b) 若 j==m：b 已经走完还没匹配上 a[i] → NO。
(c) j++：成功匹配上 a[i]，j 前进一位，继续匹配 a 的下一个字符
i==n 说明 a 已经全部匹配完，但 b 可能还有多余的字符。
剩余的 b 结尾字符也必须能被删，即必须都是重复块的多余字符（b[j]==b[j-1]）。
若遍历到某处 b[j]!=b[j-1]（出现了不能删的新字符）→ NO。
若能一直删到 b 末尾 → YES
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int T, n, m, i, j;
string a, b;
int main() {
    fast;
    cin >> T;
    while(T--) {
        cin >> a >> b; n = a.size(), m = b.size();
        if (m < n) { cout << "NO\n"; continue; }
        j = 0;
        for (i = 0; i < n; i++) {
            while (a[i] != b[j] && j != m) {
                if (j == 0 || b[j] != b[j-1]) { j = m; break; }
                j++;
            }
            if (j == m) { cout << "NO\n"; break; }
            j++;
        }
        if (i == n) {
            for (; j < m; j++) if (b[j] != b[j-1]) break;
            if (j == m) cout << "YES\n"; else cout << "NO\n";
        }
    }
    return 0;
}