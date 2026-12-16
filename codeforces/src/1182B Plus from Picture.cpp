//
// Created by Psy.C on 2026/12/16.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=0; i<(n); ++i)
using namespace std;

constexpr int N = 501;
int w, h, cnt[5];
char s[N][N];
int main() {
    fast;
    cin >> w >> h;
    rep(i,w) cin >> s[i];
    rep(i,w) rep(j,h) {
        int a1 = 0, a2 = 0;
        if (s[i][j] != '*') continue;
        if (i-1 >= 0 && s[i-1][j] == '*') a1++;
        if (i+1 < w && s[i+1][j] == '*') a1++;
        if (j-1 >= 0 && s[i][j-1] == '*') a2++;
        if (j+1 < h && s[i][j+1] == '*') a2++;
        if (a1%2 && a2%2) { cout << "NO\n"; return 0; }
        cnt[a1+a2]++;
    }
    if (cnt[0] == 0 && cnt[1] == 4 && cnt[3] == 0 && cnt[4] == 1)
        cout << "YES\n";
    else cout << "NO\n";
    return 0;
}