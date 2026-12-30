#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
typedef struct {int noise,alt,n,seed,v,m,budget,prep,match,nmatch,shift,nshift,all,nall,tp,pred,truecount;} Row;
static Row rows[1024][6][3];
static int ids[1024],num;
static int pct(int x,int y){return y?(int)(100000LL*x/y):0;}
static unsigned state=111;
static unsigned sample(unsigned n){
 state^=state<<13;state^=state>>17;state^=state<<5;return state%n;
}
static int diff[1024],sums[2000];
static void sort(void){
 for(int i=1;i<2000;i++){
  int x=sums[i],j=i;
  while(j>0&&sums[j-1]>x){sums[j]=sums[j-1];j--;}
  sums[j]=x;
 }
}
int main(void){
 char line[512];assert(fgets(line,sizeof line,stdin));
 while(fgets(line,sizeof line,stdin)){
  Row r;
  assert(sscanf(line,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d",&r.noise,&r.alt,&r.n,&r.seed,&r.v,&r.m,&r.budget,&r.prep,&r.match,&r.nmatch,&r.shift,&r.nshift,&r.all,&r.nall,&r.tp,&r.pred,&r.truecount)==17);
  int i=0;while(i<num&&ids[i]!=r.seed)i++;
  if(i==num){assert(num<1024);ids[num++]=r.seed;}
  assert(!rows[i][r.m][r.budget/1000].seed);
  rows[i][r.m][r.budget/1000]=r;
 }
 puts("us,against,mean_millipoints,low,high");
 assert(num==384);
 for(int b=0;b<3;b++)for(int j=0;j<6;j++)if(j!=3){
  int total=0;
  for(int i=0;i<num;i++){
   Row a=rows[i][3][b],c=rows[i][j][b];assert(a.nmatch&&a.nmatch==c.nmatch);
   diff[i]=pct(a.match-c.match,a.nmatch);total+=diff[i];
  }
  for(int r=0;r<2000;r++){
   int s=0;
   for(int i=0;i<num;i++)s+=diff[(i/24)*24+sample(24)];
   sums[r]=s/num;
  }
  sort();printf("%d,%d,%d,%d,%d\n",500<<b,j,total/num,sums[49],sums[1949]);
 }
}
