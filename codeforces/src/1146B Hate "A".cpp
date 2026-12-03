//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
|p| + |sf| == |s|：前缀 p 加上非 a 累积串恰好填满整个 s。
p + sf == s：且把这两段拼接起来正好等于原串。
成功时输出前缀 p；否则无解输出 :( 
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

string s, p, sf;
int main() {
    fast;
    cin >> s;
    for (char c : s) {
        p += c;
        if (c != 'a') sf += c;
        if (p.size()+sf.size() == s.size() && p+sf == s) {
            cout << p << '\n'; return 0;
        }
    }
    cout << ":(" << '\n';
    return 0;
}