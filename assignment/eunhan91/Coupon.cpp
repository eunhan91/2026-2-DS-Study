/*
1. 사용한 AI: GPT-6.2 Astra (High)

2. 과제에 활용한 부분: for문 안에서 쿠폰 코드의 키와 해시값을 추출하는 로직을 점검하는 데 활용했습니다.
   식별자 작성에도 도움을 받았습니다.

3. 도움이 필요했던 부분: 각 자리의 숫자를 키와 해시값 중 어디에 누적해야 하는지 판단하는 과정에서
   실수가 있어, 인덱스에 따른 분기 조건과 각 값을 누적하는 식을 점검하는 데 도움을 받았습니다.

4. AI가 제시한 코드에서 개선한 부분: 로직 에러를 수정하는 데 도움받았고, 예외처리 해결이었기에 따로 코드에 큰 수정을 더하지는 않았고
   가독성 문제 정도만을 해결하였습니다. 
*/
#include <bits/stdc++.h>

#define HM 100000000

using namespace std;
using Ulong=unsigned long;

Ulong PNUhash( unsigned long long x, int salt) {
    x = x + salt ;
    x = (x ^ (x >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
    x = (x ^ (x >> 27)) * UINT64_C(0x94d049bb133111eb);
    x = x ^ (x >> 31);
    return x % HM;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, salt;

    cin >> n >> salt;

    unordered_set<Ulong> redeemed;

    redeemed.reserve(n);

    int valid = 0, invalid = 0, used = 0;

    string code;

    for (int i = 0; i < n; ++i) {
        cin >> code;

        Ulong key = 0, printed_hash = 0;

        for (int j = 0; j < 20; ++j) 
            if (j % 6 < 2) printed_hash = printed_hash * 10 + (code[j] - '0');
            else           key = key * 10 + (code[j] - '0');
        

        if (PNUhash(key, salt) != printed_hash) ++invalid;
        else if (redeemed.insert(key).second)   ++valid;
        else                                    ++used;
    }
    
    cout << valid << '\n' << invalid << '\n' << used << '\n';
}