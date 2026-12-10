//
// Created by Psy.C on 2026/12/10.
//

/**
真正学会的起点..
遍历相邻两个字母，如果它们的编号差的绝对值等于 1，则 flg 被设为 0（说明存在相邻字母紧挨，不合格）。
如果所有相邻都不满足"差为1"，返回 true（排列成功）。
注意这里 flg &= (条件)?0:1，等价于"只要有一处相邻差为1，整体就失败"
从下表 1 开始读入字符串
把每个字母转成编号（'a' 是 1，'b' 是 2…），按奇偶分到两个数组，并各自升序排序
尝试方案一：奇数在前，偶数在后
组成 [奇数字母全部][偶数字母全部] 的排列。
检查是否合格（只可能 o[io] 和 e[1] 交界处有问题）
尝试方案二：偶数在前，奇数在后
组成 [偶数字母全部][奇数字母全部] 的排列。
再检查是否合格。
如果两个方案都不行，输出 No answer
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,n) for (int i=1; i<=(n); ++i)
using namespace std;

constexpr int N = 110;

int len;
bool check(int t[]) {
    bool flg = 1;
    rep(i,len-1) flg &= abs(t[i]-t[i+1])==1?0:1;
    return flg;
}
inline int rd() {
    int f = 0, ch = 0; int x = 0;
    for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = 1;
    for (; isdigit(ch); ch = getchar()) x = (x<<1)+(x<<3)+(ch&15);
    if (f) x = -x;
    return x;
}

int T, io, ie, o[N], e[N], t[N];
char ch[N];
int main() {
    fast;
    T = rd();
    while (T--) {
        scanf("%s", ch+1); len = strlen(ch+1); io = ie = 0;
        rep(i,len) {
            if ((ch[i]-'a'+1)%2) o[++io] = ch[i]-'a'+1;
            else e[++ie] = ch[i]-'a'+1;
        }
        sort(o+1,o+io+1); sort(e+1,e+ie+1);
        rep(i,len) { if (i <= io) t[i] = o[i]; else t[i] = e[i-io]; }
        if (check(t)) {
            rep(i,len) cout << (char)(t[i]+'a'-1);
            cout << '\n'; continue;
        }
        rep(i,len) { if (i <= ie) t[i] = e[i]; else t[i] = o[i-ie]; }
        if (check(t)) {
            rep(i,len) cout << (char)(t[i]+'a'-1);
            cout << '\n'; continue;
        }
        cout << "No answer\n";
    }
    return 0;
}