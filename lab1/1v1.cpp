#include<bits/stdc++.h>
#define N 100009
using namespace std;
int n,k,m,lft,idx,idy;
bool vst[N];
int nsj(int i,int n){ //逆时针
    i++;
    if(i>n)i=1;
    return i;
}
int ssj(int i,int n){ //顺时针
    i--;
    if(i<1)i=n;
    return i;
}
int main(){
    cin>>n>>k>>m;
    lft=n,idx=1,idy=n;
    while(lft>0){
        int stp=1;
        while(stp<k){
            idx=nsj(idx,n);
            if(!vst[idx])stp++;
        }
        stp=1;
        while(stp<m){
            idy=ssj(idy,n);
            if(!vst[idy])stp++;
        }
        if(idx==idy){
            cout<<idx;
            vst[idx]=1;
            lft--;
        }else{
            cout<<idx<<" "<<idy;
            vst[idx]=1;
            vst[idy]=1;
            lft-=2;
        }
        if(lft<=0)break;
        putchar(32);
        do{idx=nsj(idx,n);}while(vst[idx]);
        do{idy=ssj(idy,n);}while(vst[idy]);
    }
    return 0;
}