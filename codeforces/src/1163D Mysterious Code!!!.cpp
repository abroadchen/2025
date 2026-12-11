//
// Created by Psy.C on 2026/12/11.
//

/**
真正学会的起点..
int ac[N][26];   // 转移表（含 fail 回退后的最终转移 go）
int fail[N];     // fail 指针
int sum[N];      // 该状态（及其 fail 祖先链）的累计得分
int val[N];      // 节点是否为某模式串结尾的权值（+1 / -1）
int ch[N][26];   // Trie 子节点
val[o]：节点 o 处标记的模式串累计权值；
sum[x] = sum[fail[x]] + val[x]：AC 自动机常用技巧——一个状态囊括所有"包含"它的模式串（含 fail 祖先链），这样不必回退也能一次拿到匹配全部模式串的得分。
BFS 建 fail；
对每个缺失的转移 ac[x][i] 填成 ac[fail[x]][i]，实现一步到位的自动机（无需 while 回跳）；
sum[x] 在 BFS 中由父链累加完成。
以 s2 权值 +1、s3 权值 -1 插入 Trie。
dp[i][j] = 处理完主串前 i 个字符、自动机停在状态 j 时的最大得分；
每个位置：若是 * 则枚举 26 字母，否则固定该字符；
走自动机一步到 x，累加 sum[x]（当前状态能匹配到的所有模式串权值）；
最终答案 = 处理完 n 个字符后，所有状态中 dp[n][…] 的最大值。
*/
#include <bits/stdc++.h>
#define fast ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define rep(i,j,k) for(int i=j;i<=k;++i)
using namespace std;

constexpr int N = 2e3+10;

int ac[N][26], fail[N], sum[N], val[N], ch[N][26];
queue<int> q;
void build(int o) {
    rep(i,0,25) ac[o][i] = o;//根节点的所有转移指向自己(空转移回根)
    q.push(o), fail[o] = o;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        sum[x] = sum[fail[x]] + val[x];//累计 = fail 链权值和
        rep(i,0,25) {
            if (ch[x][i]) {//有真实子节点
                int y = ch[x][i];
                q.push(y);
                fail[y] = ac[fail[x]][i]; // y 的 fail = fail[x]走i
                ac[x][i] = y;//真实转移
            } else ac[x][i] = ac[fail[x]][i];//缺失转移: 回退到 fail 的转移
        }
    }
}

int tot;
void add(int &o, char *s, int v) {
    if (!o) o = ++tot;//建节点
    if (*s) add(ch[o][*s-'a'],s+1,v);//递归插入
    else val[o] += v;//词尾累加权值
}

char s1[N], s2[N], s3[N];
int T, dp[N][N];
int main() {
    fast;
    scanf("%s%s%s", s1+1, s2, s3);
    add(T,s2,1), add(T,s3,-1); build(T);
    //dp 初始化为极小(0xef≈负数) dp[0][根节点] = 0（匹配前，位于根）
    int n = strlen(s1+1); memset(dp,0xef,sizeof(dp)); dp[0][1] = 0;
    rep(i,1,n) rep(j,1,tot) {
        int l = 'a', r = 'z';
        if (s1[i] != '*') l = r = s1[i];//非通配符: 固定字符
        rep(c,l,r) {//通配符则枚举 26 个字母
            int x = ac[j][c-'a'];//状态 j 吃字符 c 后到达 x
            dp[i][x] = max(dp[i][x],dp[i-1][j]+sum[x]);// 转移并加分
        }
    }
    cout << *max_element(dp[n]+1,dp[n]+tot) << '\n';
    return 0;
}