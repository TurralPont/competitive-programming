#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int modI[4] = {-1,0,1,0};
const int modJ[4] = {0,1,0,-1};
const int ordenAgujeros[6] = {1,5,3,2,4,0};
const char letraFiguraAgujeros[6] = {'W', 'A', 'K', 'J', 'S', 'D'};

vector<vector<bool> > image;
vector<vector<bool> > visited;

int hexToDec(char c){
  if (c <= '9'){
    return c-'0';
  } else {
    return c-'a'+10;
  }
}

vector<bool> toBinary(string hexa){
  vector<bool> res(hexa.length()*4, false);
  for (int i=0; i<hexa.length(); ++i){
    int num = hexToDec(hexa[i]);
    for (int j=8, k=0; j>=1; j=j>>1, k++){
      if (num & j){
        res[i*4+k] = true;
      }
    }
  }

  return res;
}

void marcarBlanco(int i, int j){
  if (visited[i][j]) return;
  visited[i][j] = true;

  for (int k=0; k<4; ++k){
    int ni = i + modI[k], nj = j+modJ[k];
    if (ni>=0 && nj >= 0 && ni < image.size() && nj < image[0].size() && !image[ni][nj]){
      marcarBlanco(ni,nj);
    }
  }
}

void marcarNegro(int i, int j, int & agujeros){
  if (visited[i][j]) return;
  visited[i][j] = true;

  for (int k=0; k<4; ++k){
    int ni = i + modI[k], nj = j+modJ[k];
    if (ni>=0 && nj >= 0 && ni < image.size() && nj < image[0].size()){
      if (image[ni][nj]){
        marcarNegro(ni, nj, agujeros);
      } else if (!visited[ni][nj]){
        agujeros++;
        marcarBlanco(ni,nj);
      }
    }
  }
}

bool solve(int caso){
  int H, W; cin >> H >> W;
  if (H==0) return false;
  W*=4;

  image.assign(H, vector<bool>(W, false));
  visited.assign(H, vector<bool>(W, false));

  for (int i=0; i<H; ++i){
    string linea; cin >> linea;
    image[i] = toBinary(linea);
  }

  for (int i=0; i<W; ++i){
    if (!image[0][i]) marcarBlanco(0,i);
    if (!image[H-1][i]) marcarBlanco(H-1,i);
  }

  for (int i=0; i<H; ++i){
    if (!image[i][0]) marcarBlanco(i,0);
    if (!image[i][W-1]) marcarBlanco(i,W-1);
  }

  int cadaUno[6] = {0,0,0,0,0,0};

  for (int i=0; i<H; ++i){
    for (int j=0; j<W; ++j){
      int actual=0;
      if (!visited[i][j]){
        marcarNegro(i, j, actual);
        cadaUno[actual]++;
      } 
    }
  }

  cout << "Case " << caso << ": ";
  for (int i=0; i<6; ++i){
    int actual = ordenAgujeros[i];
    while(cadaUno[actual]){
      cout << letraFiguraAgujeros[actual];
      cadaUno[actual] -= 1;
    }
  }

  cout << '\n';
  return true;
}

int main(){
  int caso=1;
  while(solve(caso)) ++caso;
  return 0;
}