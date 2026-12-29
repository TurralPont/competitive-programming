#include <cmath>
#include <cstdio>
#include <vector>
#include <queue>
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
  int N, M;
  cin >> N >> M;
  cin.ignore();

  vector<string> nombres;
  for (int i = 0; i < N; ++i)
  {
    string name;
    getline(cin, name);
    nombres.push_back(name);
  }

  cout << N/M + (N%M != 0) << '\n';

  sort(nombres.begin(), nombres.end());

  int it = 0;
  for (int i = 1; it < N; ++i)
  {
    cout << i << '\n';
    
    cout << nombres[it] << '\n';

    cout << (it + M-1 < N ? nombres[it+M-1] : nombres[N-1]);
    // 0 1 2 3
    it+=M;
    cout << '\n';
  }

  return 0;
}
