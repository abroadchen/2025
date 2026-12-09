//
// Created by Psy.C on 2026/12/9.
//

/**
真正学会的起点..
l：未定左括号数（或统计量）。
r：右括号统计量。
cnt：前缀和。
s：输入字符串
读入长度与串。若 n 为奇数，不可能配平，直接输出 :(
先统计已有的左括号数 l 和右括号数 r
若已有括号数超过一半 n/2，则无法补足另一半，输出 :(。
现在 l 表示：还需要多少个左括号（因为最终必须恰好 n/2 个左括号，已有了 l 个）
扫描字符串，把所有 ? 尽量靠前地替换为 (（直到补满需要的左括号数 l），剩下的 ? 全替换为 )。
这一贪心策略让左括号尽量靠前，有利于保持前缀和恒 ≥ 0
校验生成的括号序列：
统计前缀和 cnt（左括号 +1，右括号 -1）。
若在非末位位置前缀和归零（cnt==0 && i!=n-1），说明过早闭合，整体不是合法序列，输出 :(。因为合法序列要求除末位外前缀和必须 >0。
若任意时刻前缀和 <0，右括号过多，也输出 :(。
通过校验则输出构造好的括号序列。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<n; i++)
using namespace std;

int n, l, r, cnt;
string s;
int main() {
    fast;
    cin >> n >> s;
    if (n&1) return cout << ":(\n", 0;
    rep(i,n) {
        if (s[i] == '(') l++;
        else if (s[i] == ')') r++;
    }
    if (l > n/2 || r > n/2) return cout << ":(\n", 0;
    l = n/2-l;
    rep(i,n) {
        if (l > 0 && s[i] == '?') { s[i] = '('; l--; }
        else if (l == 0 && s[i] == '?') s[i] = ')';
    }
    rep(i,n) {
        if (s[i] == '(') cnt++; else cnt--;
        if (cnt == 0 && i != n-1) return cout << ":(\n", 0;
        if (cnt < 0) return cout << ":(\n", 0;
    }
    cout << s << '\n';
    return 0;
}