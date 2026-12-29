#include <iostream>
#include <vector>

using namespace std;

#define vi vector<int>

vi merge(vi A, vi B)
{
  vi R;
  int i=0,j=0;
  while (!(B.size()==j) || !(A.size()==i))
  {
    if (B.size()==j){
      R.push_back(A[i]);
      i++;
    }else if (A.size()==i){
      R.push_back(B[j]);
      j++;
    }
    else if (A[i] < B[j])
    {
      R.push_back(A[i]);
      i++;
    }
    else
    {
      R.push_back(B[j]);
      j++;
    }
  }
  return R;
}

vi mergeSort(vi A)
{ 
if (A.size() <=1){
  return A;
}
  vi C, D;
  int n = A.size()/2;
  for (int i = 0; i < A.size(); i++)
  {
    if (i < n)
    {
      C.push_back(A[i]);
    }
    else
    {
      D.push_back(A[i]);
    }
  }
  C = mergeSort(C);
  D = mergeSort(D);
  return merge(C, D);
}

int main()
{
  int len;
  cin >> len;
  vi A(len);
  for (int i =0;i<len;i++){
    cin >> A[i];
  }
  vi B = mergeSort(A);
  for (int i = 0; i < B.size(); i++)
  {
    cout << B[i] << ' ';
  }
  cout << endl;
  return 0;
}