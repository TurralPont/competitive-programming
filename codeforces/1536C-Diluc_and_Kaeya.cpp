#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

#define pi pair<int,int>

pi operator/(pi par, int k){
  return pi(par.first/k, par.second/k);
}

int gcd(int a, int b){
  if (b == 0) return a;

  return gcd(b, a%b);
}

pi operator~(pi par){
  if (par.first == 0 || par.second == 0){
    return par;
  }

  int g = gcd(par.first, par.second);
  return par / g;
}

pi f(int a, int b){
  if (a == 0){
    return pi(0, -1);
  } else if (b == 0){
    return pi(-1, 0);
  } else {
    return ~pi(a,b);
  }
}

void solve(){
  int N; cin >> N;

  string s; cin >> s;

  map<pi, int> dp;
  vector<int> res(N);

  int d=0, k=0;
  for (int i=0; i<N; ++i){
    char c = s[i];
    if (c == 'D'){ 
      d++;
    } else {
      k++;
    }

    pi ratio = f(d, k);
    dp[ratio]++;
    res[i] = dp[ratio];
  }

  for (int n : res){
    cout << n << ' ';
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}