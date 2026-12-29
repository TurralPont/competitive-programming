#include <iostream>
#include <vector>

using namespace std;

int res = 0;
vector<vector<int> > pts;
int N;

inline int getD1(int i, int j){
  return i - j + N - 1;
}

inline int getD2(int i, int j){
  return i+j;
}

void DFSR(int i, int j, int sum, int R, vector<bool> & fbI, vector<bool> & fbJ, vector<bool> & fbD1, vector<bool> & fbD2){
  if (j!=-1){
    fbI[i] = true;
    fbJ[j] = true;
  }
  
  if (R==0){
    res = max(res, sum);

    if (j != -1){
      fbI[i] = false; 
      fbJ[j] = false;
    }
    return;
  }

  int I=i; while (fbI[I]) I++;
  for (int J=0; J<N; ++J){
    if (fbJ[J] || fbD1[getD1(I,J)] || fbD2[getD2(I,J)]) continue;

    DFSR(I, J, sum + pts[I][J], R-1, fbI, fbJ, fbD1, fbD2);
  }

  if (i >= 0 && j >= 0){
    fbI[i] = false; 
    fbJ[j] = false;
  }
}

void DFSQ(int i, int j, int sum, int R, int Q, vector<bool> & fbI, vector<bool> & fbJ, vector<bool> & fbD1, vector<bool> & fbD2){
  if (j != -1){
    fbI[i] = true;
    fbJ[j] = true;

    fbD1[getD1(i,j)] = true;
    fbD2[getD2(i,j)] = true;
  }

  if (Q==0){
    DFSR(0, -1, sum, R, fbI, fbJ, fbD1, fbD2);

    if (j != -1){
      fbI[i] = false;
      fbJ[j] = false;

      fbD1[getD1(i,j)] = false;
      fbD2[getD2(i,j)] = false;
    }

    return;
  }

  for (int I=i + (j != -1); I < N; ++I){
    if (fbI[I]) continue;

    for (int J=0; J<N; ++J){
      if (fbJ[J] || fbD1[getD1(I,J)] || fbD2[getD2(I,J)]) continue;

      DFSQ(I, J, sum + pts[I][J], R, Q-1, fbI, fbJ, fbD1, fbD2);
    }
  }

  if (j != -1){
    fbI[i] = false; 
    fbJ[j] = false;

    fbD1[getD1(i,j)] = false;
    fbD2[getD2(i,j)] = false;
  }
}

bool solve(){
  int Q, R; cin >> Q >> R;
  if (!cin) return false;

  N = Q+R;
  res = 0;
  pts = vector<vector<int> >(N, vector<int>(N));

  for (int i=0; i<N; ++i){
    for (int j=0; j<N; ++j){
      cin >> pts[i][j];
    }
  }

  vector<bool> A = vector<bool>(N, false), B = vector<bool>(N, false), C = vector<bool>(2*N-1, false), D = vector<bool>(2*N-1, false);

  DFSQ(0,-1,0,R,Q,A,B,C,D);

  cout << res << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}