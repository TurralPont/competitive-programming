#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

int gcd(int a, int b){
  if (b==0) return a;

  return gcd(b, a%b);
}

int lcm(int a, int b){
  return a * (b / gcd(a,b));
}

pi sum(pi a, pi b){
  int l = lcm(a.second, b.second);

  int c =  (a.first * (l / a.second)) + (b.first * (l / b.second));

  return pi(c, l);
}

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  pi total = pi(0,1);
  for (int i=0; i<N; ++i){
    int a, b; char aux;
    cin >> a >> aux >> b;

    total = sum(total, pi(a,b));
  }

  cout <<  total.second - total.first << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}