#include<stdio.h>
#include<stdlib.h>
#define SIZE 10
struct node 
{
int data;
int status;
struct node *next,*point;
};
struct topsort 
{
int n;
struct topsort *next;
};
struct node *q[10];
int front=0,rear=0;
struct node *g=0;
struct topsort *tsort=0;
void addvertex(int n)
{
struct node *t=(struct node*)malloc(sizeof(struct node));
t->data=n;
t->point=0;
t->next=g;
g=t;
}
struct node *find(int n)
{
struct node *t=g;
while(t!=0 && t->data!=n)
t=t->next;
return t;
}
void addedge(int u,int v)
{
struct node *v1,*v2,*t;
v1=find(u);
v2=find(v);
t=(struct node*)malloc(sizeof(struct node));
t->next=v1->point;
v1->point=t;
t->point=v2;
return;
}
void printgraph()
{
struct node *t1,*t2,*t3;
printf("\n vertex \t edge list \n");
t1=g;
while(t1!=0)
{
printf("\n %d->\t",t1->data);
t2=t1->point;
while(t2!=0)
{
t3=t2->point;
printf("%d,",t3->data);
t2=t2->next;
}
t1=t1->next;}
}
void topsorting(int n)
{
struct topsort *z=(struct topsort *)malloc(sizeof(struct topsort));
z->n=n;
z->next=tsort;
tsort=z;
}
void topsortout()
{
while(tsort!=0)
{
printf("%d,",tsort->n);
tsort=tsort->next;
}
}
void dfs_visit(struct node *u)
{
struct node *t,*t1;
u->status=1;
printf("%d,",u->data);
t=u->point;
while(t!=0)
{
t1=t->point;
if(t1->status==0)
dfs_visit(t1);
t=t->next;
}
topsorting(u->data);
return;
}
void dfs(struct node *g1)
{
struct node *t=g;
while(t!=0)
{
t->status=0;
t=t->next;
}
dfs_visit(g1);
}
void enqueue(struct node *s)
{
int r1=rear;
r1=(r1+1)%SIZE;
if(front==r1)
{
printf("Q full");
exit(1);
}
rear=r1;
q[rear]=s;
}
int emptyq()
{
if(front==rear)
return 1;
else
return 0;
}
struct node *deque()
{
if(emptyq())
{
printf("empty q");
exit(2);
}
front=(front+1)%SIZE;
return q[front];
}
void bfs(struct node *s)
{
struct node *t=g,*t1,*u;
while(t!=0)
{
t->status=0;
t=t->next;
}
s->status=1;
printf("%d, ",s->data);
enqueue(s);
while(!emptyq())
{
u=deque();
t=u->point;
while(t!=0)
{
t1=t->point;
if(t1->status==0)
{
printf("%d,",t1->data);
t1->status=1;
enqueue(t1);
}
t=t->next;
}
}
}
int main()
{
addvertex(1);
addvertex(2);
addvertex(3);
addvertex(4);
addvertex(5);
addvertex(6);
addedge(1,2);
addedge(2,1);
addedge(1,3);
addedge(3,1);
addedge(2,3);
addedge(3,2);
addedge(3,5);
addedge(5,3);
addedge(3,4);
addedge(4,3);
addedge(3,6);
addedge(6,3);
addedge(6,5);
addedge(5,6);
printf("the graph is :\n");
printgraph();
printf("\n DFS traverse:");
dfs(find(1));
printf("\n BFS travers:");
bfs(find(1));
printf("\n topological sort order is: ");
topsortout();
}
