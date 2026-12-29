#include <iostream>

using namespace std;

int getReversed(int n){
  int res =0;
  while(n > 0){
    res = res*10 + n%10;
    n/=10;
  }
  return res;
}

bool isInverse(int n1, int n2){
  return n1 == getReversed(n2);
}

bool isNumeroAdan(int n){
  int n2 = getReversed(n);

  return isInverse(n*n, n2*n2);
}

int main(){
  int N; cin >> N;
  
  for (int i=1; i<=N; ++i){
    if (isNumeroAdan(i)) cout << i << ' ';
  }
  cout << '\n';
  return 0;
}