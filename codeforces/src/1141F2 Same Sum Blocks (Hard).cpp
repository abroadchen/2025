//
// Created by Psy.C on 2026/11/30.
//

/**
真正学会的起点..

N = 1.5e3+10	数组长度上限
a[N]	原数组
tot	不同子段和的计数（id 分配器），作用同上一题 k
ans	最大不相交子段个数
mp	和值 → id
v[id]	id 对应的所有已挑中的、不相交区间 (左端点, 右端点)
rep(i,n)	右端点（枚举右端点 i）
int cnt = 0	每轮从右端点 i 向左累加
for (j = i; j; j--)	左端点从 i 向下枚举（子段 [j..i]）
cnt += a[j]	得 [j..i] 的和
if (!mp[cnt]) mp[cnt] = ++tot	首次遇到该和 → 分配新 id
末尾 if(...)	实时贪心（详见下方）
v[...].emplace_back(j, i)	存入区间 (左端点 j, 右端点 i)
v[mp[cnt]].empty() ：该和值还没有任何区间 → 直接入选。
否则取 v[mp[cnt]] 的最后一个区间，.second 是其右端点。
条件 j > 上一个右端点：当前区间左端点 j 大于上一个已选区间的右端点 → 不重叠，可加入

rep(i,tot) ans = max(ans, (int)v[i].size())	遍历所有和值 id，取最大区间数
cout << ans	输出最大不相交子段个数
rep(i,tot) if (v[i].size() == ans)	找到那个能达到最优的和值 id
for (auto &[fst,snd] : v[i])	遍历它的所有入选区间
cout << fst << ' ' << snd	输出 左端点 右端点
return 0	找到第一个最优解即结束（题目可能只要求一组）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for(int i=1;i<=n;i++)
#define ii pair<int,int>
using namespace std;

constexpr int N = 1.5e3+10;
int n, a[N], tot, ans;
map<int, int> mp;
vector<ii> v[N*N];
int main() {
    fast;
    cin >> n;
    rep(i,n) {
        cin >> a[i];
        int cnt = 0;
        for (int j = i; j; j--) {
            cnt += a[j];
            if (!mp[cnt]) mp[cnt] = ++tot;
            if (v[mp[cnt]].empty() || j > v[mp[cnt]][v[mp[cnt]].size()-1].second)
                v[mp[cnt]].emplace_back(j,i);
        }
    }
    rep(i,tot) ans = max(ans, (int)v[i].size());
    cout << ans << '\n';
    rep(i,tot) if (v[i].size() == ans) {
        for (auto &[fst, snd] : v[i])
            cout << fst << ' ' << snd << '\n';
        return 0;
    }
    return 0;
}