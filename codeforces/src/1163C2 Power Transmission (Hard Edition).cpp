//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
cnt: 已统计的不同直线条数
key=归一化法向量(a,b), value=该方向上不同常数c的集合
通过两点 (x1,y1),(x2,y2) 求直线的一般式 Ax+By+C=0：
A = y1-y2
B = x2-x1
C = (x2-x1)*y1 + x1*(y1-y2)（由代入点得到）
用 gcd 归一化系数，并统一符号（保证 A>0，或 A==0 时 B>0），使同一条直线唯一对应一个 (a,b,c) 三元组；
now={a,b} 作为方向法向量，决定直线方向
若该方向 now 下已存在常数 c，说明是同一条直线，跳过；
否则这就是新出现的一条直线，cnt 加 1；
ans += cnt - mp[now].size()：
cnt 是当前所有不同直线总数；
mp[now].size() 是该方向现在已有的直线条数；
相减得到"来自其他方向的直线条数"，这条新直线与此前每个其它方向的直线各交于一个新点 → 新增 cnt - size 个交点
通过累加，ans = 所有可形成交点（来自两个不同方向的直线相交）的总数，即题目要求的答案
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j;i<=k;i++)
#define ll long long
#define ii pair<int,int>
using namespace std;

constexpr int N = 1e3+10;
struct node { int x, y; } p[N];
int n, cnt;
map<ii,set<int>> mp;
ll ans;
int main() {
    fast;
    cin >> n;
    rep(i,1,n) cin >> p[i].x >> p[i].y;
    rep(i,1,n) rep(j,i+1,n) {
        int x1 = p[i].x, y1 = p[i].y, x2 = p[j].x, y2 = p[j].y;
        int a = y1-y2, b = x2-x1, c = (x2-x1)*y1+x1*(y1-y2), f = __gcd(a,b); a/=f, b/=f, c/=f;
        if (a < 0 || (a == 0 && b < 0)) a = -a, b = -b, c = -c;
        ii now = {a,b};
        if (!mp[now].contains(c)) {
            cnt++; mp[now].insert(c);
            ans += cnt-(int)mp[now].size();
        }
    }
    cout << ans << '\n';
    return 0;
}