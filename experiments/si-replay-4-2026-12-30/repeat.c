#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
typedef struct { char p[9],w[256]; } Path;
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
enum {N=40320,D=24,L=96,C=4096};
static int blocked[N],targets[2][N],hit[N],vocab,noise;
static Path bank[32];
static char demos[D][L];
static int truth[D][L],lens[D];
static void reset(void){k=0;add(compile("r"),1);add(compile("s"),1);add(compile("f"),1);}
static Path randomword(int len){
 char w[L]={0};
 for(int i=0;i<len;i++){
  char p=i?w[i-1]:0;
  w[i]=p=='s'?"rf"[draw(2)]:p=='f'?"rs"[draw(2)]:"rsf"[draw(3)];
 }
 return compile(w);
}
static void world(unsigned seed){
 rng=seed;reset();vocab=(seed>=80000?7+draw(6):4+draw(3));
 while(k<3+2*vocab)add(randomword(5+draw(8)),1);
 memcpy(bank,ops+3,2*vocab*sizeof(Path));
 memset(blocked,0,sizeof blocked);blocked[0]=1;
 memset(truth,0,sizeof truth);
 for(int i=0;i<D;i++){
  char *s=demos[i];strcpy(s,randomword(draw(10)).w);
  char clean[L]={0};
  int count=3+draw(3);
  for(int j=0;j<count;j++){
   Path a=bank[draw(vocab)];
   truth[i][strlen(s)]=(int)strlen(a.w);
   strcat(s,a.w);strcat(clean,a.w);
   if(noise&&draw(3)==0)strcat(s,randomword(1).w);
  }
  strcat(s,randomword(draw(10)).w);lens[i]=(int)strlen(s);
  blocked[rankof(compile(clean))]=1;
  for(int j=0;j<lens[i];j++){
   char w[L]={0};memcpy(w,s,j+1);blocked[rankof(compile(w))]=1;
   if(truth[i][j]){
    w[0]=0;
    for(int t=j;t<lens[i];t++)if(truth[i][t]){
     strncat(w,s+t,truth[i][t]);blocked[rankof(compile(w))]=1;
    }
   }
  }
 }
 memset(targets,0,sizeof targets);
 for(int h=0;h<2;h++)for(int i=0;i<4096;i++){
  char w[L]={0};int count=3+draw(3);
  for(int j=0;j<count;j++)strcat(w,bank[h*vocab+draw(vocab)].w);
  int r=rankof(compile(w));if(!blocked[r])targets[h][r]=1;
 }
}
typedef struct {int child[3],count,left[4],row,pos,len,score;} Node;
static Node trie[16384];
static int sym(char c){return c==114?0:c==115?1:c==102?2:3;}
static int nodes,top[32],picked[8],np;
static int pos[25][D*L];
static int grow(int len,int lo,int hi){
 int z=nodes++,cnt[4]={0},left[4]={0};
 assert(z<16384);Node *p=&trie[z];
 *p=(Node){.row=pos[len][lo]/L,.pos=pos[len][lo]%L,.len=len,.count=hi-lo};
 for(int a=lo;a<hi;a++){
  int i=pos[len][a]/L,j=pos[len][a]%L;
  left[j?sym(demos[i][j-1]):3]++;
  cnt[sym(demos[i][j+len])]++;
 }
 int l=0,r=0;
 for(int a=0;a<3;a++){
  if(l<left[a])l=left[a];
  if(r<cnt[a])r=cnt[a];
 }
 if(len>=2)p->score=(int)((long long)(hi-lo-l)*(hi-lo-r)*len*len*len*4/(hi-lo));
 if(len==24||r<5)return z;
 int start[4]={lo,lo+cnt[0],lo+cnt[0]+cnt[1],lo+cnt[0]+cnt[1]+cnt[2]};
 for(int a=lo;a<hi;a++){
  int v=pos[len][a];
  pos[len+1][start[sym(demos[v/L][v%L+len])]++]=v;
 }
 for(int a=0;a<3;a++)if(cnt[a]>=5)p->child[a]=grow(len+1,start[a]-cnt[a],start[a]);
 return z;
}
static void mine(void){
 int count=0;nodes=0;
 for(int i=0;i<D;i++)for(int j=0;j<lens[i];j++)pos[0][count++]=i*L+j;
 grow(0,0,count);
}
static void insert(int z){
 if(trie[z].score<=trie[top[31]].score)return;
 int i=0;while(i<32&&trie[top[i]].score>=trie[z].score){if(top[i]==z)return;i++;}
 for(int j=31;j>i;j--)top[j]=top[j-1];
 top[i]=z;
}
static Path word(int z){
 Node p=trie[z];char w[L]={0};memcpy(w,demos[p.row]+p.pos,p.len);return compile(w);
}
static void setup(int m,unsigned seed){
 reset();np=0;rng=seed^93281923u;
 if(!m)return;
 if(m>=2){
  mine();memset(top,0,sizeof top);
  if(m==5){
   for(int q=0;q<512;q++){
    int i=draw(D),j=draw(lens[i]),p=0;
    int u=draw(D),v=draw(lens[u]),cut=1+draw(5);
    if(cut>lens[i]-j)cut=lens[i]-j;
    for(int a=0;a<24;a++){
     if(a>=cut&&v+a-cut>=lens[u])break;
     char c=a<cut?demos[i][j+a]:demos[u][v+a-cut];
     p=trie[p].child[sym(c)];if(!p)break;if(a>=cut)insert(p);
    }
   }
  }else if(m==2||m==4){
   for(int q=0;q<(m==2?128:512);q++){
    int i=draw(D),j=draw(lens[i]),p=0;
    for(int a=j;a<lens[i]&&a<j+24;a++){
     p=trie[p].child[sym(demos[i][a])];if(!p)break;insert(p);
    }
   }
  }else for(int z=1;z<nodes;z++)insert(z);
  for(int j=0;j<32&&top[j]&&k<11;j++){
   int old=k;add(word(top[j]),1);if(k>old)picked[np++]=top[j];
  }
 }
 while(k<11)add(randomword(2+draw(23)),1);
}
static int elapsed(clock_t start){return (int)((clock()-start)*1000000LL/CLOCKS_PER_SEC);}
static int inverse[128][8];
static void run(int m,unsigned seed){
 clock_t start=clock();
 setup(m,seed);for(int j=0;j<k;j++){verify(ops[j]);for(int i=0;i<n;i++)inverse[j][ops[j].p[i]-48]=i;}memset(hit,0,sizeof hit);hit[0]=-1;queue[0]=id;
 int tail=1,t=0,last=elapsed(start),prep=last,cuts[3]={1,1,1};
 for(int h=0;h<tail&&last<=2000;h++)for(int jj=0;jj<k;jj++){
  int j=(jj+3)%k;
  Path a=queue[h];
  for(int i=0;i<n;i++)a.p[i]=queue[h].p[ops[j].p[i]-48];
  int r=rankof(a);
  if(!hit[r]){
   assert(strlen(a.w)+strlen(ops[j].w)<256);
   strcat(a.w,ops[j].w);for(int i=0;i<n;i++)assert(a.p[inverse[j][i]]==queue[h].p[i]);queue[tail++]=a;hit[r]=-1;
  }
  if(++t%32==0){
   last=elapsed(start);
   if(last>2000)break;
   for(int b=0;b<3;b++)if(last<=(500<<b))cuts[b]=tail;
  }
 }
 for(int a=1;a<tail;a++)verify(queue[a]);
 for(int slot=0;slot<3;slot++){
  int budget=500<<slot;
  for(int i=1;i<cuts[slot];i++)hit[rankof(queue[i])]=1;
  int a=0,b=0,c=0,x=0,y=0,z=0;
  for(int i=0;i<(n==7?5040:N);i++)if(!blocked[i]){
   x+=targets[0][i];y+=targets[1][i];z++;
   if(hit[i]>0){a+=targets[0][i];b+=targets[1][i];c++;}
  }
  int tp=0,pred=0,total=0;
  if(m>=2)for(int i=0;i<D;i++)for(int j=0;j<lens[i];j++){
   total+=!!truth[i][j];int p=0;
   for(int a=j;a<lens[i]&&a<j+24;a++){
    p=trie[p].child[sym(demos[i][a])];if(!p)break;
    for(int u=0;u<np;u++)if(p==picked[u]){
     pred++;tp+=truth[i][j]==a-j+1;
    }
   }
  }
  printf("%d,%d,%d,%u,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",noise,alt,n,seed,vocab,m,budget,prep,a,x,b,y,c,z,tp,pred,total);
 }
}
int main(int argc,char **argv){
 assert(CLOCKS_PER_SEC>=1000000);
 int count=argc>1?atoi(argv[1]):24;
 puts("noise,alt,n,seed,vocab,method,us,setup,a,x,b,y,c,z,tp,pred,total");
 for(int big=0;big<2;big++)for(noise=0;noise<2;noise++)for(alt=0;alt<2;alt++)for(n=7;n<=8;n++)for(int i=0;i<count;i++){
  unsigned seed=60000+40000*big+i+1000*alt+100*n+3000*noise;
  world(seed);
  int ids[6]={0,1,2,3,4,5};
  for(int j=5;j>0;j--){int p=draw(j+1),tmp=ids[j];ids[j]=ids[p];ids[p]=tmp;}
  for(int j=0;j<6;j++)run(ids[j],seed);
 }
}
