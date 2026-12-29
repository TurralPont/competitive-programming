#include <iostream>
#include <vector>

using namespace std;

bool ask(int a, int b){
  cout << "? " << a << ' ' << b << endl;

  bool res; cin >> res;
  return res;
}

void solve(){
  int N; cin >> N;

  int h=0;
  for (int i=0; i<N; ++i){
    while(h < N && ask(i, h)){
      ++h;
    }
  }

  cout << "! " << h << endl;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}