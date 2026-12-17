//
// Created by Psy.C on 2026/12/17.
//

/**
真正学会的起点..
maxn[x] = 删掉 x 后最大的连通块大小。
重心 = maxn 最小的节点 rt。
树的重心：删去它后，所有剩余连通块大小都不超过 n/2。这里取全局最小 maxn 的那个
对每个从重心长出的分支，往深处走，直到碰到度>=3的节点（有分叉）则标记 len=-1（非法）；否则继续走，len 记录链长度，ed 记录链末端叶子。
意图：重心的每个分支都必须是"一条纯链"（无分叉）‍，这样从重心看出去每一支都形态相同。
求树的重心。
先尝试把重心当根，若能通过 check → 输出重心，结束。
若不行，遍历重心的分支；对每个纯链分支（长度 len），用该分支的叶子末端 ed 当根再试一次 check（每个长度最多试一次，vis[len] 去重，且最多试 2 个分支 kk<2）。
全部失败 → 输出 -1
*/
#include <bits/stdc++.h>
using namespace std;

int n,maxn[100001],minn=1e9,in[100001],siz[100001],deg[100001],cnt,rt,flag,vis[100001],len,ed,kk;
vector<int> g[100001];
struct node { int id,deg; }d[100001];
bool cmp(node a,node b){return a.deg<b.deg;}
void dfs(int x,int fa) {
    siz[x]=1;
    for(int y:g[x])
        if(y!=fa) {
            dfs(y,x); siz[x]+=siz[y];
            maxn[x]=max(maxn[x],siz[y]);
        }
    maxn[x]=max(maxn[x],n-siz[x]);
    if(maxn[x]<minn) minn=maxn[x],rt=x;
}
void dfs1(int x,int fa) {
    deg[x]=deg[fa]+1;d[++cnt]={x,deg[x]};
    for(int y:g[x])
        if(y!=fa) dfs1(y,x);
}
void check(int i) {
    cnt=flag=0;dfs1(i,0);
    sort(d+1,d+n+1,cmp);
    for(int j=2;j<=n;j++)//同层但"标记"不同 → 不合法
        if(d[j-1].deg==d[j].deg&&in[d[j-1].id]!=in[d[j].id]) { flag=1; break; }
    if(!flag){cout<<i;exit(0);}//全部同层同标记 → 输出该根，程序成功
}
void dfs2(int x,int fa) {
    if(g[x].size()>=3){len=-1;return;}
    len++;ed=x;
    for(int y:g[x])
        if(y!=fa) dfs2(y,x);
}
int main() {
    cin>>n;deg[0]=-1;
    if(n==1){puts("1");return 0;}
    for(int i=1;i<n;i++) {
        int u,v;scanf("%d%d",&u,&v);
        g[u].push_back(v); g[v].push_back(u);
        in[v]++;in[u]++;
    }
    dfs(1,0);
    check(rt);
    for(int i:g[rt]) {
        if(kk==2) break;
        len=ed=0;dfs2(i,rt);
        if(len!=-1&&!vis[len]) { check(ed); kk++;vis[len]=1; }
    }
    puts("-1");
    return 0;
}