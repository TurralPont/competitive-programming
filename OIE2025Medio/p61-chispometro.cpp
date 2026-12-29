#include <iostream>
#include <vector>

using namespace std;

int ask(int a, int b){
  cout << "? " << a << ' ' << b << endl;

  int res; cin >> res;
  return res;
}

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<int> voltajes(N);

  int a = ask(1,2), b = ask(2,3), c = ask(1,3);
  voltajes[0] = (a-b+c) / 2; // ((a+b) - (b+c) +(c+a)) / 2 = a
  voltajes[1] = a - voltajes[0];
  voltajes[2] = b - voltajes[1];

  for (int i=4; i<=N; ++i){
    int res = ask(i-1, i);

    voltajes[i-1] = res - voltajes[i-2];
  }

  cout << "Respuesta:";
  for (int v : voltajes) cout << ' ' << v;
  cout << endl;

  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}