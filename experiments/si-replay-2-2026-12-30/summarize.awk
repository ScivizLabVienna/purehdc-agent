BEGIN{FS=","}
NR>1{
 group=$1" "$2" "$7
 id=group" "$3
 m=$4"-"$5
 score[id,m]=$9
 key=group" "m
 total[key]+=$9
 deep[key]+=$11
 steps[key]+=$12
 if(m=="primitive-first")for(j=1;j<=split("filtered-gain replay-gain random-gain filtered-first primitive-first random-first replay-first random-spread filtered-spread replay-spread",names," ");j++){
   a=names[j]; wins[group" "a]+=score[id,a]>score[id,"random-first"]
   own[group" "a]+=score[id,a]>score[id,substr(a,1,index(a,"-")-1)"-first"]
 }
}
END{for(k in total)printf "%s %.2f %.2f %.2f %d %d\n",k,total[k]/128,deep[k]/128,steps[k]/total[k],wins[k],own[k]}
