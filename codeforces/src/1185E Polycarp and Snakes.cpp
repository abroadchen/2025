//
// Created by Psy.C on 2026/12/19.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i = 0; i < n; i++)
#define rep1(i,n) for (int i = 1; i <= n; i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 2010, M = 200;
struct node { int x1, y1, x2, y2; } ans[M];

int n, m;
bool ok(int x, int y) {
    if (x < 1 || x > n || y < 1 || y > m) return 0;
    return 1;
}

int dx[] = {0,0,1,-1}, dy[] = {-1,1,0,0};
char a[N][N];
map<char,int> mp;
int check(int x, int y) {
    int cnt = 0, tx, ty;
    rep(i,4) {
        cnt = 1; tx = x+dx[i], ty = y+dy[i];
        while (a[tx][ty] >= a[x][y] && a[tx][ty] != '.' && ok(tx,ty)) {
            if (a[tx][ty] == a[x][y]) cnt++, a[tx][ty] = '.';
            tx += dx[i], ty += dy[i];
        }
        if (cnt == mp[a[x][y]]) {
            ans[a[x][y]] = {x,y,tx-dx[i],ty-dy[i]};
            a[x][y] = '.';
            return 1;
        }
    }
    return 0;
}

int T;
ii p[M];
int main() {
    fast;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        memset(ans,0,sizeof(ans)); memset(p,0,sizeof(p));
        mp.clear();
        rep1(i,n) scanf("%s", a[i]+1);
        int sum = 0;
        rep1(i,n) rep(j,m) if (a[i][j] != '.') {
            mp[a[i][j]]++;
            p[a[i][j]] = {i,j};
            sum = max(sum,(int)a[i][j]);
        }
        if (sum >= 'a') sum -= 'a'-1;
        for (int i = 'a'; i <= 'z'; i++) check(p[i].first, p[i].second);
        for (int i = 'z'-1; i >= 'a'; i--)
            if (p[i].first == 0 && p[i].second == 0) ans[i] = ans[i+1];
        int f = 1;
        rep1(i,n) rep1(j,m) if (a[i][j] != '.') { f = 0; break; }
        if (f) {
            cout << "YES\n";
            cout << sum << '\n';
            for (int i = 'a'; i <= 'z'; i++) if (ans[i].x1 != 0)
                cout << ans[i].x1 << ' ' << ans[i].y1 << ' ' <<
                    ans[i].x2 << ' ' << ans[i].y2 << '\n';
        } else cout << "NO\n";
    }
    return 0;
}