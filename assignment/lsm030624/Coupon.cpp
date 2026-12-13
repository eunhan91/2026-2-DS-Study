/*
1. 사용한 AI (model 까지) :
    Chat GPT 6 Astra

2. 과제에서 활용한 부분 :
    함수 구현에 있어서 활용을 하였습니다.

3. 어떤 도움이 필요했는지 :
    상품권 번호에서 키와 해시값이 어떤 위치에 있는지 파악하고, 이를 반복문으로 추출하는 방법에 도움이 필요했습니다.
    또한 위조 상품권이 여러 번 입력되어도 매번 위조로 집계되도록, 해시 검증과 사용 기록 확인을 어떤 순서로 처리해야 하는지 알고 싶었습니다.

4. AI 제시 코드에서 추가, 개선한 부분 :
    처음 제시된 코드에서는 main()이 번호 분리, 검증, 집계를 모두 수행했습니다. 각 함수의 역할이 드러나도록 AI에 드라이버 루틴 방식으로 수정을 요청했습니다.
    수정한 코드에서는 decode()가 번호 분리를, count_coupons()가 검증과 집계를 담당하며, main()에서는 입력 처리, 함수 호출, 결과 출력의 흐름을 확인할 수 있습니다.
*/

#include <bits/stdc++.h>
using namespace std;

#define HM 100000000

struct Coupon {
    unsigned long key = 0;
    unsigned int printedHash = 0;
};

struct Counts {
    int valid = 0;
    int invalid = 0;
    int used = 0;
};

unsigned long PNUhash(unsigned long x, int salt) {
    x += salt;
    x = (x ^ (x >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
    x = (x ^ (x >> 27)) * UINT64_C(0x94d049bb133111eb);
    x = x ^ (x >> 31);
    return x % HM;
} // end of PNUhash()

Coupon decode(const string& code) {
    Coupon coupon;
    for (int j = 0; j < 20; ++j) {
        int digit = code[j] - '0';
        // Hash digits occupy positions 1-2, 7-8, 13-14, 19-20.
        if (j % 6 < 2)
            coupon.printedHash = coupon.printedHash * 10 + digit;
        else
            coupon.key = coupon.key * 10 + digit;
    }
    return coupon;
} // end of decode()

Counts count_coupons(int n, int salt) {
    Counts result;
    unordered_set<unsigned long> redeemed;
    redeemed.reserve(n);
    string code;

    for (int i = 0; i < n; ++i) {
        cin >> code;
        Coupon coupon = decode(code);
        if (PNUhash(coupon.key, salt) != coupon.printedHash)
            ++result.invalid;
        else if (redeemed.insert(coupon.key).second)
            ++result.valid;
        else
            ++result.used;
    }
    return result;
} // end of count_coupons()

int main() {
    int n, salt;
    cin >> n >> salt;
    Counts result = count_coupons(n, salt);
    cout << result.valid << '\n' << result.invalid << '\n' << result.used << '\n';
} // end of main()
