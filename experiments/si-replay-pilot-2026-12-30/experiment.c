// gcc -std=c11 -O2 experiment.c && ./a.out > runs.csv
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
typedef struct { char p[9],w[128]; } Path;
static Path id={"01234567",""},ops[64],train[16],queue[4097];
static int n,k;
static unsigned rng;
static unsigned draw(unsigned m){rng=rng*1664525u+1013904223u;return (rng>>8)%m;}
// compile action words as slot maps
static Path compile(const char *w){
 Path a=id;
 strcpy(a.w,w);
 for(;*w;w++){
  Path b=a;
  for(int i=0;i<n;i++){
   int j=*w=='r'?(i+1)%n:*w=='s'?(i<2?1-i:i):n-1-i;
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
  else for(int i=0;i<(*w=='s'?1:n/2);i++){
   int j=*w=='s'?1:n-1-i;char c=s[i];s[i]=s[j];s[j]=c;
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
int main(void){
 puts("slots,seed,method,operators,budget,heldout,solved,primitive_steps,hard_total,hard_solved");
 const char *names[]={"primitive","stored","merged","replay","combined","random","short"};
 for(n=7;n<=8;n++)for(unsigned seed=1;seed<=64;seed++){
  rng=seed;
  if(seed==1){distances();}
  int hard=0;for(int z=0;z<40320;z++)hard+=depth[z]>=10;
  memset(excluded,0,sizeof excluded);
  excluded[0]=1;
  for(int i=0;i<16;i++){
   train[i]=sample(4);excluded[rankof(train[i])]=1;
  }
  int total=n==7?5040:40320;
  for(int i=0;i<40320;i++)total-=excluded[i];
  unsigned state=rng;
  for(int m=0;m<7;m++){
   rng=state;k=0;
   add(compile("r"),1);add(compile("s"),1);add(compile("f"),1);
   int eq=m==2||m>=4;
   if(m>0&&m<6)for(int i=0;i<16;i++)add(train[i],eq);
   if(m>=3&&m<=5)for(int i=0;i<32;i++){
    Path a=train[draw(16)],b=train[draw(16)];
    strcat(a.w,b.w);
    if(m==5)add(sample(8),1);
    else{
     a=compile(a.w);add(a,eq);
    }
   }
   if(m==6)for(int i=0;i<27;i++){
    char w[4]={"rsf"[i/9],"rsf"[i/3%3],"rsf"[i%3],0};
    add(compile(w),1);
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
      printf("%d,%u,%s,%d,%d,%d,%d,%d,%d,%d\n",n,seed,names[m],k,t,total,count,steps,hard,deep);
    }
   }
  }
 }
}
