
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int solve(int X,int*chain_out){
int*dcnt=calloc(X+2,sizeof(int));for(int g=1;g<=X;g++)for(int b=g;b<=X;b+=g)dcnt[b]++;
int*off=malloc((X+2)*sizeof(int));off[1]=0;for(int b=1;b<=X;b++)off[b+1]=off[b]+dcnt[b];
int*divs=malloc(off[X+1]*sizeof(int));int*cur=malloc((X+2)*sizeof(int));for(int b=1;b<=X;b++)cur[b]=off[b];
for(int g=1;g<=X;g++)for(int b=g;b<=X;b+=g)divs[cur[b]++]=g;
int*dp=malloc((X+1)*sizeof(int));int*par=malloc((X+1)*sizeof(int));
for(int b=1;b<=X;b++){dp[b]=1;par[b]=0;int T=X/b;
 for(int di=off[b];di<off[b+1];di++){int g=divs[di];int v=b/g;int umax=T<v-1?T:v-1;
  for(int u=1;u<=umax;u++){if(gcd(u,v)!=1)continue;int a=g*u;if(dp[a]+1>dp[b]){dp[b]=dp[a]+1;par[b]=a;}}}}
int best=0,bb=0;for(int b=1;b<=X;b++)if(dp[b]>best){best=dp[b];bb=b;}
int c=0;for(int b=bb;b;b=par[b])chain_out[c++]=b;
for(int i=0;i<c/2;i++){int t=chain_out[i];chain_out[i]=chain_out[c-1-i];chain_out[c-1-i]=t;}
free(dcnt);free(off);free(divs);free(cur);free(dp);free(par);
return best;}
int main(){int Xs[]={1000,10000,100000,1000000};
FILE*ch=fopen("chains.txt","w");
printf("x,max_A,vertices,end,ratio\n");
for(int t=0;t<4;t++){int X=Xs[t];int*chain=malloc((X+1)*sizeof(int));int best=solve(X,chain);
printf("%d,%d,%d,%d,%.6f\n",X,best-1,best,chain[best-1],(best-1)/sqrt((double)X));
fprintf(ch,"x=%d",X);for(int i=0;i<best;i++)fprintf(ch," %d",chain[i]);fprintf(ch,"\n");free(chain);}
fclose(ch);return 0;}
