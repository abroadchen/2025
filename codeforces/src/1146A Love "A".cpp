//
// Created by Psy.C on 2026/12/3.
//

/**
真正学会的起点..
尽可能保留所有 a，再多保留部分非 a；
但 a 必须严格过半，所以非 a 最多能保留 cnt-1 个，总长 cnt + (cnt-1) = 2cnt-1；
再和原长 len 取小，就是答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)

using namespace std;

string s;
int main() {
    fast;
    cin >> s;
    int len = s.length(), cnt = 0;
    for (int i = 0; i < len; i++)
        if (s[i] == 'a') cnt++;
    cout << min(len,2*cnt-1) << '\n';
    return 0;
}