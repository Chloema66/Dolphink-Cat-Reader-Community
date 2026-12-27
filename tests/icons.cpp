#include "wort_cats.hpp"
#include <cassert>
int main(){
static_assert(sizeof(wgcat::cat0)==128*128 && sizeof(wgcat::cat1)==128*128 &&
 sizeof(wgcat::cat2)==128*128 && sizeof(wgcat::cat3)==128*128 && sizeof(wgcat::cat4)==88*88);
for(int i=0;i<5;i++){
 int n=i==4?88:128, black=0;
 for(int j=0;j<n*n;j++){
 auto x=wgcat::masks[i][j];assert(x==0||x==255);black+=x!=0;
 if(i<4 && j>=120*n) assert(x==0);
 }
 assert(black>n*n/12&&black<n*n/2);
}
}
