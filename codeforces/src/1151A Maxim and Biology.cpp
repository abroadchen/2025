//
// Created by Psy.C on 2026/12/7.
//

/**
真正学会的起点..
把字母看成环上的26个点（A=0, B=1, ..., Z=25，按 ASCII 差计算）。
x = |a-b|：顺时针直接距离。
y = 26 - |a-b|：绕环另一侧的逆时针距离。
返回 min(x,y) = 两字母间"可以正走也可以逆走"的最短字母距离（环形距离）。
例：f('Z','A') = min(25, 1) = 1（从 Z 逆走一步到 A）
l：字符串长度。
s：字符串（长度 ≤50，存成字符数组）。
c, c1, c2, c3：临时存的连续四个字符
滑动窗口，窗口长度 4，从 i=0 扫到 i=l-4（i < l-3）。
对每个窗口内的 4 个字符 s[i..i+3]：
分别计算它们到 "ACTG" 对应字符的距离：
s[i]   → 'A'
s[i+1] → 'C'
s[i+2] → 'T'
s[i+3] → 'G'
cnt = 四个距离之和（把该窗口改成 "ACTG" 的总代价）。
mn 记录所有窗口的最小代价。
输出 mn
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

int f(char a, char b) {
    int x = abs(a-b), y = 26-abs(a-b);
    return min(x,y);
}

int l;
char s[51], c, c1, c2, c3;
int main() {
    fast;
    cin >> l >> s;
    int mn = INT_MAX;
    for (int i = 0, cnt = 0; i < l-3; i++) {
        c = s[i]; c1 = s[i+1]; c2 = s[i+2]; c3 = s[i+3];
        cnt = f(c,'A')+f(c1,'C')+f(c2,'T')+f(c3,'G');
        mn = min(mn,cnt);
    }
    cout << mn << '\n';
    return 0;
}