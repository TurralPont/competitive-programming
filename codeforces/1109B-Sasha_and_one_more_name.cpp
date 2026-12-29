#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

bool isPalindrome(int ix, string & s){
  int N = s.size();

  for (int i=0; i<N/2; ++i){
    int ni1 = (i+ix)%N;
    int ni2 = (N-i-1+ix)%N;

    if (s[ni1] != s[ni2]){
      return false;
    }
  }

  for (int i=0; i<N; ++i){
    int ni = (i+ix)%N;

    if (s[i] != s[ni]){
      return true;
    }
  }

  return false;
}

void solve(){
  string s; cin >> s;
  int N = s.size();

  char c = s[0];
  for (int i=0; i<=N/2; ++i){
    if (i == N/2){
      cout << "Impossible\n";
      return;
    }

    if (c != s[i]) break;
  }

  for (int i=1; i<N; ++i){
    if (isPalindrome(i, s)){
      cout << "1\n";
      return;
    }
  }

  cout << "2\n";
  return;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}