#include <iostream>
#include <unordered_map>

using namespace std;

int main(){
  int N, M; cin >> N >> M;
  unordered_map<int,int> pairs;

  int countZero, countPairs, countMiddle;
  countMiddle = countZero = 0;
  countPairs = 1;

  bool imposibleSinUno=false;

  for (int i=0; i<N; ++i){
    int num; cin >> num;
    int mod = num % M;
    if (mod == 0) countZero++;
    else if (2*mod == M) countMiddle++;
    else {
      if (pairs.count(mod)){
        countPairs = 2;
      } 

      pairs[M-mod]++;
      if(pairs[M-mod] == N-1) imposibleSinUno = true;
    }
  }

  int res = max(countZero, max(countPairs, countMiddle));
  if (countPairs == 1 && res == 1) cout << "1\n";
  else if (res*2 > N || N < 4 || imposibleSinUno) cout << "-1\n";
  else cout << res << '\n';

  return 0;
}