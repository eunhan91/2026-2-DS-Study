#include <iostream>     // std::cout
#include <algorithm>    // std::count_if
#include <vector>       // std::vector
using namespace std ;

bool myfunc (int i) { return ( (i>0) && (i%2 != 0)); }

int main () {
  vector<int> myvector { 41,-2,63,43, -55, 66,71,80,-9,-51,52, 93};

  int mycount = count_if (myvector.begin(), myvector.end(), myfunc );

  cout << "myvector에 있는 홀수의 갯수는 : " << mycount ;

  return 0;
}

/*// 출력 결과
myvector에 있는 홀수의 갯수는 : 5
*/
