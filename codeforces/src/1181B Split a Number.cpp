//
// Created by Psy.C on 2026/12/15.
//

/**
真正学会的起点..
mx = max(i, n-i) 是两段中较长者的长度。结果位数一定是 max(i,n-i) 或 max+1（进位可能多一位），所以想知道哪个切分给出的位数最小，先比较 max(i,n-i)。
遍历所有可切位置，记录下 max(i,n-i) 最小的那些 i 到 v。也就是说先用一层"贪心"剔除那些明显会得到更长结果的切分，只保留"较长段最短"的候选
将两段倒序（个位在前）逐位相加，处理进位。c 是和的每一位（字典序比较时用高精度逐位比）
sz 记录当前最优结果的位数，mn 存最优结果的各位数字。
若 x < sz：新的和位数更短（更优），直接替换；
若 x == sz：位数相同，则从高位到低位逐位比较 mn 与 c，取字典序更小（数值更小）‍者。
因为 mn 是"低位在前"存储的，所以从高位（sz）往低位（1）倒序输出，即结果字符串
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j; i<=k; i++)
using namespace std;

constexpr int N = 1e5+5;
int n, a[N], b[N], c[N], mn[N];
string s;
vector<int> v;
int main() {
    fast;
    cin >> n >> s; s = '*' + s;
    int mx = N-5, sz = N-5;
    rep(i,1,n-1) if (s[i+1] != '0') {
        if (max(i,n-i) < mx) { mx = max(i,n-i); v = {i}; }
        else if (max(i,n-i) == mx) v.push_back(i);
    }
    for (int i : v) {//存的是上一段筛选出的最优切分点
        int x = max(i,n-i);
        rep(j,1,x+1) { a[j] = 0; b[j] = 0; c[j] = 0; }
        //把左右两段各自倒序存入 a、b（低位在前）
        rep(j,1,i) a[i-j+1] = s[j] - '0';
        rep(j,i+1,n) b[n-j+1] = s[j] - '0';
        rep(j,1,x) {//高精度相加
            c[j] += a[j] + b[j];
            if (c[j] >= 10) { c[j] -= 10; c[j+1]++; }
        }
        if (c[x+1] != 0) x++;
        if (sz > x) {
            sz = x;
            rep(j,1,x) mn[j] = c[j];
        } else if (sz == x) {
            for (int j = x; j >= 1; j--) {
                if (mn[j] > c[j]) {
                    sz = x;
                    rep(k,1,x) mn[k] = c[k];
                    break;
                }
                if (mn[j] < c[j]) break;
            }
        }
    }
    for (int i = sz; i >= 1; i--) cout << mn[i];
    return 0;
}