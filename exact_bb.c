#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128;
static int N,T;
static int tr[5000][3];
static u128 W[512], best;
static int bestdel[512], curdel[512];
static long long nodes;
static int cmp_u128(u128 a,u128 b){return a<b?-1:a>b?1:0;}
static u128 minw(int t){u128 m=W[tr[t][0]];if(W[tr[t][1]]<m)m=W[tr[t][1]];if(W[tr[t][2]]<m)m=W[tr[t][2]];return m;}
static int order[5000];
static int cmp_ord(const void*pa,const void*pb){int a=*(int*)pa,b=*(int*)pb;return cmp_u128(minw(a),minw(b));}
static void print_u128(u128 x){char buf[64];int i=63;buf[i]=0;if(!x)buf[--i]='0';while(x){buf[--i]='0'+(int)(x%10);x/=10;}printf("%s",buf+i);}
// deleted as bitmask arrays del[1..N] char, passed by value copy via recursion with undo
static char del[512];
static void rec(u128 cost){
 nodes++;
 if(cost>=best)return;
 // packing lower bound + find branch triple (max min weight uncovered)
 static char used[512];
 memset(used,0,N+1);
 u128 lb=0; int branch=-1; u128 branchmw=0; int uncovered=0;
 for(int oi=0;oi<T;oi++){
   int t=order[oi];
   if(del[tr[t][0]]||del[tr[t][1]]||del[tr[t][2]])continue;
   uncovered++;
   u128 mw=minw(t);
   if(mw>branchmw){branchmw=mw;branch=t;}
   if(!used[tr[t][0]]&&!used[tr[t][1]]&&!used[tr[t][2]]){
     used[tr[t][0]]=used[tr[t][1]]=used[tr[t][2]]=1; lb+=mw;
     if(cost+lb>=best)return;
   }
 }
 if(!uncovered){best=cost;memcpy(bestdel,del,sizeof(del));return;}
 if(cost+lb>=best)return;
 int elems[3]={tr[branch][0],tr[branch][1],tr[branch][2]};
 // sort by weight ascending (cheapest deletion first)
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(W[elems[j]]<W[elems[i]]){int tmp=elems[i];elems[i]=elems[j];elems[j]=tmp;}
 for(int i=0;i<3;i++){int x=elems[i];del[x]=1;rec(cost+W[x]);del[x]=0;}
}
static long long llgcd(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(int argc,char**argv){
 N=atoi(argv[1]);
 // L=lcm(1..N) in u128 with overflow check
 u128 L=1;
 for(int n=2;n<=N;n++){
   // L = L/gcd(L,n)*n ; gcd via L mod n
   long long r=(long long)(L%(u128)n); long long g=llgcd(r,n);
   u128 cand=(L/(u128)g)*(u128)n;
   if(cand/(u128)n!=L/(u128)g){fprintf(stderr,"overflow at %d\n",n);return 2;}
   L=cand;
 }
 printf("L=");print_u128(L);printf("\n");
 for(int n=1;n<=N;n++)W[n]=L/(u128)n;
 T=0;
 for(int a=1;a<=N;a++)for(int b=a+1;b<=N;b++)for(int c=b+1;c<=N;c++){
   long long lab=a/llgcd(a,b)*b, lac=a/llgcd(a,c)*c, lbc=b/llgcd(b,c)*c;
   if(lab==lac&&lac==lbc){tr[T][0]=a;tr[T][1]=b;tr[T][2]=c;T++;}
 }
 for(int i=0;i<T;i++)order[i]=i;
 qsort(order,T,sizeof(int),cmp_ord);
 // incumbent deleted from argv[2] comma list
 best=0; memset(bestdel,0,sizeof(bestdel));
 char* s=strdup(argv[2]); char* tok=strtok(s,",");
 while(tok){int x=atoi(tok);best+=W[x];bestdel[x]=1;tok=strtok(NULL,",");}
 printf("N=%d bad=%d incumbent_cost=",N,T);print_u128(best);printf("\n");fflush(stdout);
 rec(0);
 printf("nodes=%lld best_cost=",nodes);print_u128(best);printf(" deleted=");
 int first=1;for(int n=1;n<=N;n++)if(bestdel[n]){printf("%s%d",first?"":",",n);first=0;}
 printf(" set=");first=1;for(int n=1;n<=N;n++)if(!bestdel[n]){printf("%s%d",first?"":",",n);first=0;}
 printf("\n");
 return 0;
}
