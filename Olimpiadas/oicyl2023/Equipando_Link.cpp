#include <iostream>
#include <string>

using namespace std;

int getRupiasVerdes(int rojas, int azules, int verdes){
  return (rojas*42 + azules)*42 + verdes;
}

void solve(){
  int rupRojas, rupAzules, rupVerdes;
  cin >> rupRojas >> rupAzules >> rupVerdes;

  int rupiasLink= getRupiasVerdes(rupRojas, rupAzules, rupVerdes);
  string itemCaro; int precioCaro=-1;
  
  int N; cin >> N;
  for (int i=0; i<N; ++i){
    string obj; cin >> obj;
    int r1, r2, r3; cin >> r1 >> r2 >> r3;
    int precio = getRupiasVerdes(r1,r2,r3);

    if (precio > precioCaro && precio <= rupiasLink){
      itemCaro = obj;
      precioCaro = precio;
    }
  }

  if (precioCaro == -1){
    cout << "NO COMPRA\n";
    return;
  }

  cout << itemCaro << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}