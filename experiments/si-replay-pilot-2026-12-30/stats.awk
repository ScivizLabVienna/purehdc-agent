NR>1{key=$1" "$3" "$5;s[key]+=$7;d[key]+=$6;p[key]+=$8;h[key]+=$10;g[key]+=$9}
END{for(i in s)printf "%s %.3f %.2f %.3f\n",i,100*s[i]/d[i],p[i]/s[i],100*h[i]/g[i]}
