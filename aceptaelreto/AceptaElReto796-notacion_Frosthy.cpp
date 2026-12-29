#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int hI[8] = {-2, -2, -1, 1, 2, 2, 1, -1}; // additions
const int hJ[8] = {-1, 1, 2, 2, 1, -1, -2, -2};

const int kI[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
const int kJ[8] = {0, 1, 1, 1, 0, -1, -1, -1};

const int bI[4] = {-1, 1, 1, -1}; // multipliers 
const int bJ[4] = {1, 1, -1, -1};

const int rI[4] = {-1, 0, 1, 0};
const int rJ[4] = {0, 1, 0, -1}; 

bool isWhite(char piece){
  return piece <= 'Z';
}

bool inRange(int i, int j){
  return i >= 0 && j>=0 && i<8 && j<8;
}

void solve(){
  string str; cin >> str;
  int total = 64;

  vector<vector<char> > Tabla(8, vector<char>(8, 0));
  int i=0, j=0;
  for (char c : str){
    if (c == '/'){
      ++i;
      j=0;
      continue;
    }

    if (c <= '9'){
      j += c - '0';
    } else {
      Tabla[i][j] = c;
      --total;
      ++j;
    }
  }
  
  for (int i=0; i<8; ++i){
    for (int j=0; j<8; ++j){
      if (Tabla[i][j] <= 1) continue;
      char c = Tabla[i][j];

      if (c == 'k' || c == 'K'){
        for (int k=0; k<8; ++k){
          int ni = i + kI[k], nj = j + kJ[k];

          if (inRange(ni, nj) && Tabla[ni][nj]== 0){
            Tabla[ni][nj] = 1;
            --total;
          }
        }
      } else if (c == 'n' || c == 'N'){
        for (int k=0; k<8; ++k){
          int ni = i + hI[k], nj = j + hJ[k];

          if (inRange(ni, nj) && Tabla[ni][nj] == 0){
            Tabla[ni][nj] = 1;
            --total;
          }
        }
      } else if (c == 'P' || c == 'p'){
        int ni = i + (isWhite(c) ? -1 : 1), nj = j - 1;
        if (inRange(ni, nj) && Tabla[ni][nj] == 0){ 
          Tabla[ni][nj] = 1;
          --total;
        }
        nj += 2;
         if (inRange(ni, nj) && Tabla[ni][nj] == 0){ 
          Tabla[ni][nj] = 1;
          --total;
        }
        
      } else if (c == 'b' || c == 'B'){
        for (int k=0; k<4; ++k){
          for (int ix=1; ix<=8; ++ix){
            int ni = i + ix * bI[k], nj = j + ix * bJ[k];

            if (!inRange(ni,nj) || Tabla[ni][nj] > 1) break;

            if (Tabla[ni][nj] == 0){ 
              Tabla[ni][nj] = 1;
              --total;
            }
          }
        }
      } else if (c == 'r' || c == 'R'){
        for (int k=0; k<4; ++k){
          for (int ix=1; ix<=8; ++ix){
            int ni = i + ix * rI[k], nj = j + ix * rJ[k];

            if (!inRange(ni,nj) || Tabla[ni][nj] > 1) break;

            if (Tabla[ni][nj] == 0){ 
              Tabla[ni][nj] = 1;
              --total;
            }
          }
        }
      } else if (c == 'q' || c == 'Q'){ // b + r
        for (int k=0; k<4; ++k){
          for (int ix=1; ix<=8; ++ix){
            int ni = i + ix * bI[k], nj = j + ix * bJ[k];

            if (!inRange(ni,nj) || Tabla[ni][nj] > 1) break;

            if (Tabla[ni][nj] == 0){ 
              Tabla[ni][nj] = 1;
              --total;
            }
          }
        }

        for (int k=0; k<4; ++k){
          for (int ix=1; ix<=8; ++ix){
            int ni = i + ix * rI[k], nj = j + ix * rJ[k];

            if (!inRange(ni,nj) || Tabla[ni][nj] > 1) break;

            if (Tabla[ni][nj] == 0){ 
              Tabla[ni][nj] = 1;
              --total;
            }
          }
        }
      }
    }
  }

  cout << total << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}