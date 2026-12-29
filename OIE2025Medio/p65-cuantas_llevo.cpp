#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

bool solve(){
  string a, b; cin >> a >> b;
  if (a == "0" && b=="0") return false;
  reverse(a.begin(), a.end());
  reverse(b.begin(), b.end());

  if ((int)a.size() < (int)b.size()) swap(a,b);

  int acc=0, ans = 0;
  for (int i=0; i < (int)b.size(); ++i){
    int act = a[i]-'0' + b[i]-'0' + acc;

    if (act > 9) {
      ans++;
      acc = 1;
    } else {
      acc = 0;
    }
  }

  for (int i=b.size(); i< (int)a.size() && acc > 0 && a[i] == '9'; ++i) ++ans;

  cout << ans << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}