#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> numeros;
vector<int> results;

int lis(int index){
  if (index==0) return 1;

  int mx=1;

  for (int i=index-1; i>=0; i--){
    if (numeros[i]<numeros[index]){
      int act_lis = (results[i] != -1) ? results[i]+1 : (lis(i)+1);
      mx = max(mx, act_lis);
    }
  }

  return mx;
}

int lis_start(){

  int mx=1;

  for (int i=numeros.size()-1; i>=0; i--){
    int act_lis = results[i] != -1 ? results[i] : lis(i);
    mx = max(mx, act_lis);
  }

  return mx;
}

int main(){
  int l;
  cin >> l;

  numeros.assign(l, 0);
  results.assign(l, -1);
  results[0] = 1;

  for(int i=0; i<l;i++){
    cin >> numeros[i];
  }

  cout << lis_start() << "\n";

}