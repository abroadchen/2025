//
// Created by Psy.C on 2026/12/23.
//

/**
真正学会的起点..
s：初始串
t：目标串
p：可使用的"字母库"（在任意位置插入任意次，但不能删除）
问：能否从字符串 p 中取一些字符（每个字母只能用 p 里有的个数），按原顺序插入 s，最终得到 t
第一步：双指针 —— 确认 s 是 t 的"顺序子序列"。
pos：当前匹配到 s 的第几个字符（初始 0）。
遍历 t（i 从 0 到 len(t)-1）：
若 s[pos] == t[i]，说明 t[i] 可以由 s 中的某个字符按顺序匹配 → 标记 vis[i]=1（这个位置由 s 贡献），pos++。
若 pos 已到 s.size()，说明 s 的字符全部匹配完了，break。
结果：vis[i]=1 表示 t[i] 由 s 提供；vis[i]=0 表示 t[i] 必须从 p 补充
若 pos == s.size()（所有 s 字符都按顺序匹配到 t 里了），继续：
统计 p 里每个字母的可用个数 cnt[]。
遍历 t 中未被 s 覆盖的位置（!vis[i]），需要的字母从 cnt 中扣除，若不够（<0）则失败 flg=0。
否则（s 没匹配完），直接 flg=0。
这步本质：补充缺失字母的用量不能超过 p 的库存
满足两个条件 → YES：
s 是 t 的顺序子序列（位置关系正确）。
p 中字母足够补齐所有空缺。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j) for(int i=0, i##_end_=(j); i<i##_end_; ++i)
using namespace std;

constexpr int N = 105, M = 30;
int q, pos, cnt[M];
string s, t, p;
bool flg, vis[N];
int main() {
    fast;
    cin >> q;
    while (q--) {
        cin >> s >> t >> p; pos = 0; flg = 1;
        memset(cnt,0,sizeof cnt); memset(vis,0,sizeof vis);
        rep(i,t.size()) if (s[pos] == t[i]) {
            vis[i] = 1;
            if (++pos == s.size()) break;
        }
        if (pos == s.size()) {
            for (char i : p) cnt[i-'a']++;//p 中各字母个数
            rep(i,t.size()) if (!vis[i]) {
                if (--cnt[t[i]-'a'] < 0) { flg = 0; break; }
            }
        } else flg = 0;
        if (flg) cout << "YES\n"; else cout << "NO\n";
    }
    return 0;
}