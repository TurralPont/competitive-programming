#include <iostream>
#include <string>
#include <map>

using namespace std;

void solve(){
  int N; cin >> N;

  map<char, string> change;
  for (int i=0; i<N; ++i){
    char a, aux; string bc;
    cin >> a >> aux >> aux >> bc;

    change[a] = bc;
  }

  string s, t; cin >> s >> t; // s -> original. t -> new
  while(!s.empty() && !t.empty()){
    if (s.back() == t.back()){ // there's no other way to get 'c' again
      s.pop_back();
      t.pop_back();
    } else { // we change it (our only hope)
      char f = s.back();
      if (!change.count(f)){
        cout << "NO\n";
        return;
      }

      s.pop_back();
      s.append(change[f]);
    }
  }

  if (s.empty() && t.empty()){
    cout << "SI\n";
  } else {
    cout << "NO\n";
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}