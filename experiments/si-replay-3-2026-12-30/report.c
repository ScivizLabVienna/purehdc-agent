#include <stdio.h>
#include <assert.h>
#include <string.h>
static const char *names[]={"primitive","fast","random","random_freq","learn","learn_freq","freq_only","random_block","learn_block","block_only","sample_freq","sample_only"};
static int data[2][3][12][256][4],count[2][3][12];
int main(void){
 char line[256],name[40];assert(fgets(line,sizeof line,stdin));
 int methods=0;
 while(fgets(line,sizeof line,stdin)){
  int o,a,n,s,t,u,x,y,z,l,h,g;
  assert(sscanf(line,"%d,%d,%d,%d,%39[^,],%d,%d,%d,%d,%d,%d,%d,%d",&o,&a,&n,&s,name,&t,&u,&x,&y,&z,&l,&h,&g)==13);
  int m=0;while(m<12&&strcmp(names[m],name))m++;assert(m<12);
  if(m>=methods)methods=m+1;
  int b=t/1000,i=64*(2*a+n-7)+s%100-1;assert(i>=0&&i<256);
  int *v=data[o][b][m][i];count[o][b][m]++;
  v[0]=100000*x/y;v[1]=100000*z/l;v[2]=(int)(100000LL*h/g);v[3]=u;
 }
 puts("order,us,method,matched_millipct,shift_millipct,all_millipct,setup_us,vs_random_freq,vs_sample_freq,vs_primitive,vs_random_block,vs_sample_only");
 for(int o=0;o<2;o++)for(int b=0;b<3;b++)for(int m=0;m<methods;m++){
  int sum[4]={0},wins[5]={0},comp[]={3,10,0,7,11};
  assert(count[o][b][m]==256);
  for(int i=0;i<256;i++){
   int *v=data[o][b][m][i];
   for(int j=0;j<4;j++)sum[j]+=v[j];
   for(int j=0;j<5;j++)if(comp[j]<methods)wins[j]+=v[0]>data[o][b][comp[j]][i][0];
  }
  printf("%d,%d,%s",o,500<<b,names[m]);
  for(int j=0;j<4;j++)printf(",%d",sum[j]/256);
  for(int j=0;j<5;j++)printf(",%d",comp[j]<methods?wins[j]:-1);
  puts("");
 }
}
