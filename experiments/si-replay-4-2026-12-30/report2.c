#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
typedef struct {int noise,alt,n,seed,v,m,budget,prep,match,nmatch,shift,nshift,all,nall,tp,pred,truecount;} Row;
static Row rows[1024][6][3];
static int ids[1024],num;
static int pct(int x,int y){return y?(int)(100000LL*x/y):0;}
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
 puts("group,us,method,count,setup_us,matched,shifted,all,precision,recall,wins0,wins1,wins2,wins4,wins5,beats_all");
 const char *names[]={"overall","small","large","clean","noise","seven","eight","small8","large8"};
 for(int g=0;g<9;g++)for(int b=0;b<3;b++)for(int m=0;m<6;m++){
  int count=0,x=0,y=0,z=0,tp=0,p=0,t=0,prep=0,w[6]={0},all=0;
  for(int i=0;i<num;i++){
   Row r=rows[i][m][b];assert(r.seed&&r.nmatch&&r.nshift);
   if((g==1&&r.v>6)||(g==2&&r.v<=6)||(g==3&&r.noise)||(g==4&&!r.noise)||(g==5&&r.n!=7)||(g==6&&r.n!=8)||(g==7&&(r.n!=8||r.v>6))||(g==8&&(r.n!=8||r.v<=6)))continue;
   count++;x+=pct(r.match,r.nmatch);y+=pct(r.shift,r.nshift);z+=pct(r.all,r.nall);
   tp+=r.tp;p+=r.pred;t+=r.truecount;prep+=r.prep;
   int won=1;
   for(int j=0;j<6;j++)if(j!=m){int win=r.match>rows[i][j][b].match;w[j]+=win;won&=win;}
   all+=won;
  }
  assert(count);
  printf("%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",names[g],500<<b,m,count,prep/count,x/count,y/count,z/count,pct(tp,p),pct(tp,t),w[0],w[1],w[2],w[4],w[5],all);
 }
}
