//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

constexpr int N = 1e6+5;

int sum, n, now[N], k[N];
vector<int> v[N];
bool check(int x) {
    int nx = x, ns = sum, l = 0;
    rep(i,n) now[i] = k[i];
    for (int i = x; i >= 1; i--) {
        for (int j : v[i]) { while (now[j] && nx) nx--, ns--, now[j]--; }
        if (nx >= i) nx--, l++;
    }
    return l >= ns*2;
}

int m;
int main() {
    fast;
    cin >> n >> m;
    rep(i,n) { cin >> k[i]; sum += k[i]; }
    rep(i,m) { int x, y; cin >> x >> y; v[x].push_back(y); }
    int l = sum, r = sum<<1;
    while (l < r) {
        int mid = (l+r)>>1;
        if (check(mid)) r = mid; else l = mid+1;
    }
    cout << l;
    return 0;
}