//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
对每个字符串统计元音总数 cnt 和最后的元音 lst，存成节点 {cnt, lst, 字符串}
把所有词按 cnt（再按 lst）排序后，相邻且(cnt,lst)完全相同的一对组成"最好的配对"，放进 w（完美对列表）。剩下未配对的进 x。
为什么"完全配对"要优先取：因为两行诗要求尾元音相同且元音数相同时最严格匹配。
node 排序里 lst < o.lst 是 char 比较，这里写 lst 作为排序次要键（char 按 ASCII 排）
对第一轮剩下的单词，按 cnt（元音数量相同）再两两配对，放进 y（次级配对列表）。
注意：这里"元音数相同但尾元音不同"，在组诗时通过后文的交叉摆放来保证两两成诗
每组诗 = 4 个字符串，拼成 2 行，每行 2 个词。贪心策略：
优先用 w（完全匹配的词）+ y（次级匹配的词）交叉搭配：
取 y 一个 + w 一个 → 第一行（y 词在行首，w 词行尾，保证行尾结尾元音/lst 一致）
再取 y 一个 + w 一个 → 第二行
若 y 用尽只剩 w，则取 4 个 w 自己组一组。
ans 按 [行1词1, 行1词2, 行2词1, 行2词2] 排列，即每 4 个元素是一组诗
输出总组数，然后每行输出相邻两个词（ans 中每 2 个元素为一行）
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j) for(int i=0, i##_end_=(j); i<i##_end_; ++i)
using namespace std;

constexpr int N = 1e6+5;
struct node {
    int cnt; char lst; string s;
    bool operator<(const node& o) const {
        return cnt != o.cnt ? cnt < o.cnt : lst < o.lst;
    }
};

int n;
vector<node> v, w, x, y;
char b[N];
int main() {
    fast;
    cin >> n;
    rep(i,n) {
        cin >> b;
        int len = strlen(b), cnt = 0;
        char lst = 0;
        rep(j,len) {
            switch(b[j]) {
                case 'a':
                case 'e':
                case 'i':
                case 'o':
                case 'u': cnt++; lst = b[j]; break;
            }
        }
        v.push_back({cnt,lst,b});
    }
    sort(v.begin(), v.end());
    rep(i,v.size()) {
        if (i+1 < v.size() && v[i].cnt == v[i+1].cnt && v[i].lst == v[i+1].lst) {
            w.push_back(v[i]); w.push_back(v[i+1]); i++;
        } else x.push_back(v[i]);
    }
    rep(i,x.size()) {
        if (i+1 < x.size() && x[i].cnt == x[i+1].cnt) {
            y.push_back(x[i]); y.push_back(x[i+1]); i++;
        }
    }
    vector<string> ans;
    while (1) {
        if (!w.empty() && !y.empty()) {
            rep(t,2) {
                ans.push_back(y.back().s); y.pop_back();
                ans.push_back(w.back().s); w.pop_back();
            }
        } else if (w.size() >= 4) {
            string t1 = w.back().s; w.pop_back();
            string t2 = w.back().s; w.pop_back();
            ans.push_back(w.back().s); w.pop_back(); ans.push_back(t1);
            ans.push_back(w.back().s); w.pop_back(); ans.push_back(t2);
        } else break;
    }
    cout << ans.size()/4 << '\n';
    rep(i,ans.size()/2) cout << ans[i<<1].c_str() << ' ' << ans[i<<1|1].c_str() << '\n';
    return 0;
}