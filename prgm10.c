#include<stdio.h>
#include<stdlib.h>
int i,j,u,v,rv,ru,n,ne=1;
int min,mincost=0,cost[10][10],parent[10];
int find(int u)
{
while(parent[u])
u=parent[u];
return u;
}
void uni(int ru,int rv)
{
parent[rv]=ru;
return;
}
void main()
{
printf("\enter the number of vertices:");
scanf("%d",&n);
printf("\enter the cost adjascency matrix:\n");
for(i=1;i<=n;i++)
{
for(j=1;j<=n;j++)
{
scanf("%d",&cost[i][j]);
if(cost[i][j]==0)
cost[i][j]=999;
}}
printf("the edge of minimum cost spanning tree:\n");
while(ne<n)
{
min=999;
for(i=1;i<=n;i++)
for(j=1;j<=n;j++)
if(cost[i][j]<min)
{
min=cost[i][j];
u=i;
v=j;}
ru=find(u);
rv=find(v);
if(ru!=rv)
{
uni(ru,rv);
printf("%d edge(%d,%d)=%d\n",ne++,u,v,min);
mincost+=min;
}
cost[u][v]=cost[v][u]=999;
}
printf("\n\t minimun cost=%d\n",mincost);
}
