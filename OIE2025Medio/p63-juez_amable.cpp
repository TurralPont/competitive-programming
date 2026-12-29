#include <iostream>
#include <string>
#include <queue>
#include <set>

using namespace std;

#define pi pair<int,int>

bool ask(int a, int b){
  cout << "? " << a << ' ' << b << endl;

  string res; cin >> res;
  return res == "WA";
}

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  if (N==1){
    if (ask(1,1)){
      cout << "Veredicto: WA en 1";
    } else {
      cout << "Veredicto: AC";
    }
    cout << endl;
    return true;
  }

  queue<pi> next; 
  if (ask(1, N/2)){
    next.push(pi(1, N/2));
  } 
  if (ask(N/2+1, N)){
    next.push(pi(N/2+1, N));
  }
  
  if (next.empty()) {
    cout << "Veredicto: AC" << endl;
    return true;
  }
  
  set<int> bads;
  while(next.size() < 4 && !next.empty()){
    pi tp = next.front(); next.pop();

    if (tp.second == tp.first) { 
      bads.insert(tp.first);
      continue;
    }

    bool l = ask(tp.first, (tp.second+tp.first) / 2), r = ask((tp.second+tp.first) / 2 + 1, tp.second);

    if (l){
      next.push(pi(tp.first, (tp.second+tp.first) / 2));
    }
    if (r){
      next.push(pi((tp.second+tp.first) / 2 + 1, tp.second));
    }
  }

  cout << "Veredicto: WA";

  if (next.empty() && bads.size() < 4){
    cout << " en";
    for (int n : bads) cout << ' ' << n;
  }

  cout << endl;
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}