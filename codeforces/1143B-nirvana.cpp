#include <iostream>

using namespace std;

int log10_(int n){
  int res=0;
  while(n > 0){
    res++;
    n/=10;
  }

  return res;
}

int pot(int a, int b){
  if (b==0) return 1;

  int x = pot(a, b/2);

  if (b%2 == 0){
    return x*x;
  } else {
    return x*x*a;
  }
}

int getMax(int n){
  if (n < 10) return n;

  int lg = log10_(n);
  int ten = pot(10, lg-1);

  int first =  n / ten;

  int a = first * getMax(n % ten);
  int b = max(first-1, 1) * pot(9, lg-1); 

  return max(a,b);
}

void solve(){
  int N; cin >> N;

  cout << getMax(N) << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}