#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int ask(int a, int b){
  cout << "? " << a << ' ' << b << endl;
  int x; cin >> x;

  return x;
}

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  queue<int> ganadores;
  vector<vector<int> > enfrentamientos(N+1);
  
  for (int i=1; i<=N; ++i){
    ganadores.push(i);
  }

  while(ganadores.size() > 1){
    int a = ganadores.front(); ganadores.pop();
    int b = ganadores.front(); ganadores.pop();

    int c = ask(a, b);
    ganadores.push(c);
    enfrentamientos[c].push_back((c == a ? b : a));
  }
  int primero = ganadores.front();
  
  int segundo = enfrentamientos[primero][0];
  for (int i = 1; i < (int)enfrentamientos[primero].size(); ++i){
    segundo = ask(segundo, enfrentamientos[primero][i]);
  }

  cout << "=> " << primero << ' ' << segundo << endl;
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}