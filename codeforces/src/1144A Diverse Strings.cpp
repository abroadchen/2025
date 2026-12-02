//
// Created by Psy.C on 2026/12/1.
//

/**
真正学会的起点..
读入查询次数 q，每次读入字符串 s。
把 s 的每个字符存入 ch[1..sum]，然后 sort 按字典序排序（ch[1] 是最小字符，ch[sum] 是最大字符）
构造用于对照的小写字母表 c[0]='a', c[1]='b', ..., c[25]='z'（M=27，用前 26 个）
p = 最小字符在字母表中的下标（如 'a'→0, 'b'→1…）。
cnt = 最大字符在字母表中的下标
若 max字母跨度 + 1（即 cnt-p+1）‍不等于字符串长度 sum，说明存在字符重复或字符不连续，输出 No
若长度相等，再检查：排好序的字符串 ch[1..sum] 是否与字母表 c[p] 起、逐字符严格相等（即必须是连续且不重复的字母）。
完全匹配则输出 Yes，否则 No
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

constexpr int N = 105, M = 27;
int q;
int main() {
    fast;
    cin >> q;
    while (q--) {
        string s; cin >> s;
        char ch[N];
        int sum = 0;
        for (char i : s) { sum++; ch[sum] = i; }
        sort(ch+1,ch+1+sum);
        int p = 0, cnt = 0;
        char c[M]; c[0] = 'a';
        for (int i = 1; i <= M-1; i++) c[i] = 'a' + i;
        for (int i = 0; i <= M-2; i++) {
            if (c[i] == ch[1]) p = i;
            if (c[i] == ch[sum]) cnt = i;
        }
        if (cnt - p + 1 != sum) cout << "No\n";
        else {
            bool f = 0;
            for (int i = 1, j = p; i <= sum; i++, j++)
                if (ch[i] != c[j]) { cout << "No\n"; f = 1; break; }
            if (f == 0) cout << "Yes\n";
        }
    }
    return 0;
}