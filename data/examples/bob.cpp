#include <bits/stdc++.h>
using namespace std;
int main(){
  int cnt;  cin>>cnt;   // read input
  long long total=0;
  for(int j=0;j<cnt;j++){ int val; cin>>val; total+=val; }
  cout<<total;
}
