//
// Created by Psy.C on 2026/12/21.
//

/**
真正学会的起点..
在带权图上，让 k 个"单位"（机器人/人）从各自起点出发，沿边移动，最终汇聚到某点（汇点），求最小总费用的题。费用模型为：
时间分层：从一个点走到相邻点耗时 1 个单位时间；
在一条边上，如果有 x 个单位同一时刻通过，费用与 x 相关 d·(2x−1)（即第 1 个通过代价 d、第 2 个代价 3d、第 3 个代价 5d……递增）；
在点上等待每单位时间费用为 c；
所有单位最终到达 t（即点 1？不，是汇点）
将"每个时刻 × 每个结点"作为一个网络流结点：
结点 has(now, ti) = 时刻 ti 在点 now。
这样把时间维度展开，形成分层图
源点 s 向每个单位的初始位置连容量 1、费用 0 的边，表示每个单位从源头出发（向该起点注入一个单位流量）
对每条无向边 (u,v)，从时刻 j 连到时刻 j+1（移动花 1 时间），容量为 1、费用 d*(2x-1)：
第 x 个通过这条边的单位费用为 d·(2x−1)（x=1 时 d，x=2 时 3d，x=3 时 5d...）。这是一种费用随使用量递增的技巧：把"同边通过 x 个"的总费用 x²·d 拆成 1+3+5+... 的等差增量，用 k 条容量 1、费用递增的并行边近似表示。
每条边建 k 条平行弧（容量1、费用 1d,3d,5d,…,(2k-1)d）★ —— 但注意代码里内层循环是 for x=1..k 连了同一对结点的多条容量1边，这实际是加了 k 条并行的费用递增边。
不过严格说：MCMF 中若从 has(u,j) 到 has(v,j+1) 加了 k 条容量1、费用分别 d,3d,…,(2k-1)d 的平行边，那么通过的流量总和会被切成 1+1+1…，各自按递增费用计，恰好模拟"第 x 个通过成本 (2x-1)d"，总成本 = d·(1+3+5+…+(2k-1))=d·k²
每个点在相邻时刻之间连容量 INF、费用 0 的边，表示可以在原地停留等待，不花钱（等待的费用由"走到汇点的时刻"间接体现，见下）
每个单位到达目标点（点 1 ★？这里的 has(1,j) 表明目标是点 1）的每个时刻 j，连向汇点 t，费用 c·j（到达时间越晚花费越多），代表每个单位在时刻 j 到达时支付 c·(到达时刻) 的等待/时间费用。
由此，总费用 = 移动过程产生的"重叠递增费用 d" + 到达时刻累计的"时间费用 c"
spfa()：用 SPFA 求最短路（因为存在负边权反向边，需 SPFA 而非 Dijkstra）。
EK()：Edmonds-Karp + SPFA（实际上是 MCMF 的 SSP 算法），增广直到无法增广，累加 lim[t]·dist[t]。
输出最小总费用 cost = 所有单位到达目标的最小总代价
*/
#include<bits/stdc++.h>
using namespace std;
const int MX_N=50100,MX_M=5010000,INF=0x3f3f3f3f;
const int tim=120;
struct node{
    int next,to;
    int w,c;
}edge[MX_M<<1];
int head[MX_N]={0},edge_cnt=0;
inline void Add(int x,int y,int w,int c){
    node &i=edge[edge_cnt];
    i.next=head[x],i.w=w,i.c=c,i.to=y;
    head[x]=edge_cnt++;
}
inline void add(int x,int y,int w,int c){
    Add(x,y,w,c),Add(y,x,0,-c);
}
int s=0,t=MX_N-1;
int dist[MX_N]={0},pre[MX_N]={0},lim[MX_N]={0};
bool vis[MX_N]={0};
bool spfa(){
    for(int i=0;i<MX_N;i++)  dist[i]=INF,lim[i]=vis[i]=0;
    queue<int > qu;qu.push(s);vis[s]=1,dist[s]=0,lim[s]=INF;
    while(!qu.empty()){
        int now=qu.front();qu.pop();vis[now]=0;
        for(int i=head[now];~i;i=edge[i].next){
            int to=edge[i].to,w=edge[i].w,c=edge[i].c;
            if(dist[to]>dist[now]+c&&w){
                dist[to]=dist[now]+c;
                pre[to]=i;
                lim[to]=min(lim[now],w);
                if(!vis[to]){
                    qu.push(to);
                    vis[to]=1;
                }
            }
        }
    }
    return lim[t]>0;
}
void EK(int &flow,int &cost){
    flow=cost=0;
    while(spfa()){
        flow+=lim[t];
        cost+=lim[t]*dist[t];
        for(int i=t;i!=s;i=edge[pre[i]^1].to){
            edge[pre[i]].w-=lim[t];
            edge[pre[i]^1].w+=lim[t];
        }
    }
}
int n,m,k,c,d;
inline int has(int now,int ti){
    return ti*n+now;
}
signed main(){
    memset(head,-1,sizeof(head));
    scanf("%d%d%d%d%d",&n,&m,&k,&c,&d);
    for(int i=1;i<=k;i++){
        int ai;scanf("%d",&ai);
        add(s,has(ai,0),1,0);
    }
    for(int i=1;i<=m;i++){
        int u,v;scanf("%d%d",&u,&v);
        for(int j=0;j<=tim;j++){
            for(int x=1;x<=k;x++){
                add(has(u,j),has(v,j+1),1,d*(x*2-1));
                add(has(v,j),has(u,j+1),1,d*(x*2-1));
            }
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=tim;j++){
            add(has(i,j-1),has(i,j),INF,0);
        }
    }
    for(int j=0;j<=tim;j++)  add(has(1,j),t,INF,c*j);
    int flow,cost;EK(flow,cost);
    printf("%d",cost);
    return 0;
}