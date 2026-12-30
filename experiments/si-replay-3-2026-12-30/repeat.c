#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
typedef struct { char p[9],w[128]; } Path;
static Path id={"01234567",""},ops[128],queue[40320];
static int n,k,alt;
static unsigned rng;
static unsigned draw(unsigned m){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng%m;}
// compile action words as slot maps
static Path compile(const char *w){
 Path a=id;
 strcpy(a.w,w);
 for(;*w;w++){
  Path b=a;
  for(int i=0;i<n;i++){
   int j=*w=='r'?(i+1)%n:*w=='s'?(i<2?1-i:i):((alt&&i>=4)?i:(alt?4:n)-1-i);
   a.p[i]=b.p[j];
  }
 }
 return a;
}
// separate interpreter for certificates
static void verify(Path a){
 char s[9]="01234567";
 for(char *w=a.w;*w;w++){
  if(*w=='r'){char c=s[0];memmove(s,s+1,n-1);s[n-1]=c;}
  else for(int i=0;i<(*w=='s'?1:(alt?4:n)/2);i++){
   int j=*w=='s'?1:((alt&&i>=4)?i:(alt?4:n)-1-i);char c=s[i];s[i]=s[j];s[j]=c;
  }
 }
 assert(!strcmp(a.p,s));
}
static int rankof(Path a){
 int v=0;
 for(int i=0;i<n;i++){
  v*=n-i;
  for(int j=i+1;j<n;j++)v+=a.p[j]<a.p[i];
 }
 return v;
}
static void add(Path a,int eq){
 verify(a);
 if(eq){
  if(!strcmp(a.p,id.p))return;
  for(int i=0;i<k;i++)if(!strcmp(a.p,ops[i].p)){
   if(strlen(a.w)<strlen(ops[i].w))ops[i]=a;
   return;
  }
 }
 ops[k++]=a;
}
#include <time.h>
#include <stdlib.h>
enum {N=40320,P=32,D=24};
static Path bank[16],pool[P],words[408];
static char demos[D][25];
static int weight[408],freq[N],blocked[N],target[2][N],hit[N],mark[N],epoch,used[P];
static void reset(void){
 k=0;add(compile("r"),1);add(compile("s"),1);add(compile("f"),1);
}
static Path filtered(void){
 char w[9]={0};
 for(int j=0;j<8;j++){
  char p=j?w[j-1]:0;
  w[j]=p=='s'?"rf"[draw(2)]:p=='f'?"rs"[draw(2)]:"rsf"[draw(3)];
 }
 return compile(w);
}
static void world(unsigned seed){
 rng=seed;reset();memset(blocked,0,sizeof blocked);blocked[0]=1;
 while(k<19)add(filtered(),1);
 memcpy(bank,ops+3,sizeof bank);
 for(int i=0;i<D;i++){
  demos[i][0]=0;
  for(int j=0;j<3;j++)strcat(demos[i],bank[draw(8)].w);
  for(int j=1;j<=24;j++){
   char w[25]={0};memcpy(w,demos[i],j);blocked[rankof(compile(w))]=1;
   if(j>=8){memcpy(w,demos[i]+j-8,8);w[8]=0;blocked[rankof(compile(w))]=1;}
  }
 }
 memset(target,0,sizeof target);
 for(int s=0;s<2;s++)for(int i=0;i<4096;i++){
  char w[33]={0};
  for(int j=0;j<4;j++)strcat(w,bank[8*s+((i>>(3*j))&7)].w);
  int r=rankof(compile(w));if(!blocked[r])target[s][r]=1;
 }
}
static int base[N],stamp;
static int compose(int a,int b){
 Path p=id;for(int i=0;i<n;i++)p.p[i]=ops[a].p[ops[b].p[i]-48];return rankof(p);
}
static void prepare(void){
 ++stamp;base[0]=stamp;
 for(int i=0;i<k;i++){base[rankof(ops[i])]=stamp;for(int j=0;j<k;j++)base[compose(i,j)]=stamp;}
}
static int fresh(int r){if(base[r]==stamp||mark[r]==epoch)return 0;mark[r]=epoch;return 1;}
static int gain(Path a){
 ops[k]=a;++epoch;int v=fresh(rankof(a));
 for(int i=0;i<k;i++){v+=fresh(compose(i,k));v+=fresh(compose(k,i));}
 return v+fresh(compose(k,k));
}
static int order;
static void setup(int m,unsigned seed){
 reset();rng=seed^32123451u;
 if(m==0)return;
 int num=0;
 if(m>=3){
  memset(freq,0,sizeof freq);
  for(int i=0;i<D;i++)for(int j=0;j<=16;j+=((m>=7&&m<=9)?8:1)){
   char w[9]={0};memcpy(w,demos[i]+j,8);Path a=compile(w);
   int r=rankof(a);if(!freq[r]++ && r && strcmp(a.p,ops[0].p)&&strcmp(a.p,ops[1].p)&&strcmp(a.p,ops[2].p))words[num++]=a;
  }
 }
 if(m==10||m==11){
  for(int i=0;i<P;i++){char w[9]={0};int d=draw(D);memcpy(w,demos[d]+draw(17),8);add(compile(w),1);}
 }
 if(m>=4&&m!=7&&m<10){
  for(int i=0;i<num;i++)weight[i]=freq[rankof(words[i])];
  for(int i=0;i<num&&i<P;i++){
   int best=i,score=-1;
   for(int j=i;j<num;j++){int f=weight[j];if(f>score){best=j;score=f;}}
   weight[best]=weight[i];Path tmp=words[i];words[i]=words[best];words[best]=tmp;add(words[i],1);
  }
 }
 while(k<3+(m==1?8:P))add(filtered(),1);
 if(m!=1){
 memcpy(pool,ops+3,sizeof pool);reset();memset(used,0,sizeof used);
 while(k<11){
  if(m!=1&&m!=6&&m!=9&&m!=11)prepare();
  int best=-1,score=-1;
  for(int i=0;i<P;i++)if(!used[i]){
   int v=(m==1||m==6||m==9||m==11)?0:gain(pool[i]);
   if(m==3||m==5||m>=6)v+=freq[rankof(pool[i])];
   if(v>score){score=v;best=i;}
  }
  used[best]=1;add(pool[best],1);
 }
 }
 rng=seed^321987u;
 for(int i=10;i>3;i--){int j=3+draw(i-2);Path tmp=ops[j];ops[j]=ops[i];ops[i]=tmp;}
}
static int elapsed(clock_t start){return (int)((clock()-start)*1000000LL/CLOCKS_PER_SEC);}
static void run(int m,unsigned seed){
 clock_t start=clock();
 setup(m,seed);memset(hit,0,sizeof hit);hit[0]=-1;queue[0]=id;
 int tail=1,t=0,last=elapsed(start),prep=last,cuts[3]={1,1,1};
 for(int h=0;h<tail&&last<=2000;h++)for(int jj=0;jj<k;jj++){
  int j=order?(jj+3)%k:jj;
  Path a=queue[h];
  for(int i=0;i<n;i++)a.p[i]=queue[h].p[ops[j].p[i]-48];
  int r=rankof(a);
  if(!hit[r]){
   assert(strlen(a.w)+strlen(ops[j].w)<128);
   strcat(a.w,ops[j].w);verify(a);queue[tail++]=a;hit[r]=-1;
  }
  if(++t%32==0){
   last=elapsed(start);
   if(last>2000)break;
   for(int b=0;b<3;b++)if(last<=(500<<b))cuts[b]=tail;
  }
 }
 for(int slot=0;slot<3;slot++){
  int budget=500<<slot;
  for(int i=1;i<cuts[slot];i++)hit[rankof(queue[i])]=1;
  int a=0,b=0,c=0,x=0,y=0,z=0;
  for(int i=0;i<(n==7?5040:N);i++)if(!blocked[i]){
   x+=target[0][i];y+=target[1][i];z++;
   if(hit[i]>0&&hit[i]<=budget+1){a+=target[0][i];b+=target[1][i];c++;}
  }
  printf("%d,%d,%d,%u,%s,%d,%d,%d,%d,%d,%d,%d,%d\n",order,alt,n,seed,
   (const char*[]){"primitive","fast","random","random_freq","learn","learn_freq","freq_only","random_block","learn_block","block_only","sample_freq","sample_only"}[m],
   budget,prep,a,x,b,y,c,z);
 }
}
int main(int argc,char **argv){
 assert(CLOCKS_PER_SEC>=1000000);
 int count=argc>1?atoi(argv[1]):64;
 puts("order,alt,n,seed,method,us,setup_us,matched,total_m,shift,total_s,all,total_all");
 for(alt=0;alt<2;alt++)for(n=7;n<=8;n++)for(int i=0;i<count;i++){
  unsigned seed=110001+i+1000*alt+100*n;
  world(seed);
  int ids[12];for(int j=0;j<12;j++)ids[j]=j;
  for(int j=11;j>0;j--){int p=draw(j+1),tmp=ids[j];ids[j]=ids[p];ids[p]=tmp;}
  for(int j=0;j<12;j++)for(int q=0;q<2;q++){order=(q+i)%2;run(ids[j],seed);}
 }
}
