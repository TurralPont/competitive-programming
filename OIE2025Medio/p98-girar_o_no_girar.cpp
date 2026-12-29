#include <iostream>
#include <string>

using namespace std;

#define int long long

bool solve(){
  string str; cin >> str;
  if (!cin) return false;

  int N = str.size();

  int act = 0, next = 0;
  int ax = 0;
  for (int i=0; i<N; ++i){
    if (str[i] == '0'){
      ++ax;
      next++;
      int nxt = (i+1) % N;
      if (str[nxt] == '0'){
        act++;
      } else {
        act--;
      }
    } else {
      next--;
    }
  }
  act *= N;
  next *= ax;

  if (act == next){
    cout << "Da igual\n";
  } else if (act > next){
    cout << "No girar\n";
  } else {
    cout << "Girar\n";
  }
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}