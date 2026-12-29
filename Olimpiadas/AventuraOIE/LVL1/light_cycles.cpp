#include <iostream>
#include <vector>

using namespace std;

int main(){
  int T; cin>>T;
  while (T--)
  {
    int n,m;
    int c, k;
    cin >> n >> m >> c >> k;
    bool blueWins = true; 
    vector< vector<int> > estela(n, vector<int>(m, -1e6+1));
    for (int i=0; i<c; i++){
      int ax, ay, bx, by;
      cin >> ax >> ay >> bx >> by;
      estela[ax][ay] = i;
      if (i - estela[bx][by] <= k){
        blueWins = false;
      }
    }
    cout << (blueWins? "AZUL" : "AMARILLO") << "\n";
  }
}// hazlo con snake