// gcc -std=c11 -O3 test.c && ./a.out > results.csv
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
typedef struct { char p[9],w[128]; } Path;
static Path id={"01234567",""},ops[128],train[16],queue[4097];
static int n,k,alt;
static unsigned rng;
static unsigned draw(unsigned m){rng=rng*1664525u+1013904223u;return (rng>>8)%m;}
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
static Path sample(int len){
 char w[16]={0};
 for(int j=0;j<len;j++)w[j]="rsf"[draw(3)];
 return compile(w);
}
static unsigned char seen[40320],excluded[40320];
static int depth[40320];
static Path frontier[40320];
static void distances(void){
 memset(depth,0,sizeof depth);int tail=1;frontier[0]=id;
 for(int h=0;h<tail;h++)for(int j=0;j<3;j++){
  Path a=frontier[h];int d=depth[rankof(a)];
  strcat(a.w,j==0?"r":j==1?"s":"f");a=compile(a.w);int r=rankof(a);
  if(r&&!depth[r]){depth[r]=d+1;frontier[tail++]=a;}
 }
 assert(tail==(n==7?5040:40320));
}
static Path pool[128];
static int chosen[128],mark[40320],epoch;
static int fresh(int a,int b){
 Path p=id;
 for(int i=0;i<n;i++)p.p[i]=ops[a].p[ops[b].p[i]-48];
 int r=rankof(p);
 if(mark[r]==epoch)return 0;
 mark[r]=epoch;return 1;
}
// Maximize distinct one- and two-action outcomes, without using targets.
static int gain(int c){
 ops[k]=pool[c];++epoch;mark[0]=epoch;
 for(int i=0;i<k;i++)mark[rankof(ops[i])]=epoch;
 for(int i=0;i<k;i++)for(int j=0;j<k;j++)fresh(i,j);
 int r=rankof(ops[k]),v=mark[r]!=epoch;mark[r]=epoch;
 for(int i=0;i<k;i++){v+=fresh(i,k);v+=fresh(k,i);}
 return v+fresh(k,k);
}
static int diversity(int c){
 int best=n;
 for(int i=-1;i<k;i++){
  int diff=0;
  for(int j=0;j<n;j++)diff+=pool[c].p[j]!=(i<0?id:ops[i]).p[j];
  if(diff<best)best=diff;
 }
 return best;
}
static void reset(void){
 k=0;add(compile("r"),1);add(compile("s"),1);add(compile("f"),1);
}
static int generate(int mode,unsigned state){
 rng=state;reset();
 for(int i=0;i<64;i++){
  if(mode==0){
   Path a=train[draw(16)],b=train[draw(16)];
   strcat(a.w,b.w);add(compile(a.w),1);
  }else if(mode==1)add(sample(8),1);
  else{
   char w[9]={0};
   for(int j=0;j<8;j++){
    char prev=j?w[j-1]:0;
    w[j]=prev=='s'?"rf"[draw(2)]:prev=='f'?"rs"[draw(2)]:"rsf"[draw(3)];
   }
   add(compile(w),1);
  }
 }
 return k-3;
}
int main(void){
 puts("alt,slots,seed,pool,policy,macros,budget,total,solved,hard,deep,steps");
 for(alt=0;alt<=1;alt++)for(n=7;n<=8;n++){
  distances();int total=n==7?5040:40320,hard=0;
  for(int i=0;i<total;i++)hard+=depth[i]>=10;
  for(unsigned seed=2001;seed<=2128;seed++){
   rng=seed;memset(excluded,0,sizeof excluded);excluded[0]=1;int held=total-1;
   for(int i=0;i<16;i++){
    train[i]=sample(4);int r=rankof(train[i]);held-=!excluded[r];excluded[r]=1;
   }
   unsigned state=rng;int limit=8;
   for(int m=0;m<3;m++){int size=generate(m,state);if(size<limit)limit=size;}
   for(int m=0;m<4;m++){
    int size=m==3?0:generate(m,state);
    memcpy(pool,ops+3,size*sizeof(Path));
    rng=seed*71933u;
    for(int i=size-1;i>0;i--){int j=draw(i+1);Path tmp=pool[i];pool[i]=pool[j];pool[j]=tmp;}
    for(int policy=0;policy<(m==3?1:3);policy++){
     reset();memset(chosen,0,sizeof chosen);
     while(m!=3&&k<3+limit){
      int best=-1,score=-1;
      for(int c=0;c<size;c++)if(!chosen[c]){
       int v=policy==2?gain(c):policy==1?diversity(c):0;
       if(v>score){best=c;score=v;}
      }
      assert(best>=0);chosen[best]=1;add(pool[best],1);
     }
   memset(seen,0,sizeof seen);seen[0]=1;queue[0]=id;
   int tail=1,count=0,deep=0,steps=0,t=0;
   for(int h=0;t<4096;h++){
    assert(h<tail);
    for(int j=0;j<k&&t<4096;j++){
     Path a=queue[h];
     for(int i=0;i<n;i++)a.p[i]=queue[h].p[ops[j].p[i]-'0'];
     int r=rankof(a);
     if(!seen[r]){
      seen[r]=1;
      assert(strlen(a.w)+strlen(ops[j].w)<128);
      strcat(a.w,ops[j].w);verify(a);queue[tail++]=a;
      if(!excluded[r]){count++;deep+=depth[r]>=10;steps+=(int)strlen(a.w);}
     }
     t++;
     if(t==256||t==1024||t==4096)
      printf("%d,%d,%u,%s,%s,%d,%d,%d,%d,%d,%d,%d\n",alt,n,seed,
       (const char*[]){"replay","random","filtered","primitive"}[m],
       (const char*[]){"first","spread","gain"}[policy],k-3,t,held,count,hard,deep,steps);
    }
   }
    }
   }
  }
 }
}
