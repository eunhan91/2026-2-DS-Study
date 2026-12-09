/*
1. 사용한 AI (model 까지) :
    Chat GPT 6 Astra

2. 과제에서 활용한 부분 :
    함수 구현에 있어서 활용을 하였습니다.

3. 어떤 도움이 필요했는지 :
    bay에 대해 어떤 식으로 접근 해야할 지에 대한 도움이 필요했습니다.
    한 칸 한 칸 단위로 바라보는 것이 더 낫다고 알려주었습니다.

4. AI 제시 코드에서 추가, 개선한 부분 :
    prefix에 값을 더해서 갱신하는 방식을 사용하였습니다.
*/

#include <bits/stdc++.h>
using namespace std;

using llong = long long;
using Edge = pair<int, int>;

struct Bay {
    int n;
    int targetArea;
    vector<vector<int>> tree;
    vector<bool> hasRight;
    vector<bool> hasDown;
};

Bay read_input() {
    Bay bay;
    cin >> bay.n >> bay.targetArea;

    int total = bay.n * bay.n;
    bay.tree.resize(total + 1);
    bay.hasRight.assign(total + 1, false);
    bay.hasDown.assign(total + 1, false);

    for (int i = 0; i < total - 1; ++i) {
        int u, v;
        cin >> u >> v;  // 입력 조건에서 u < v

        bay.tree[u].push_back(v);
        bay.tree[v].push_back(u);

        if (v == u + 1) bay.hasRight[u] = true;
        else bay.hasDown[u] = true;
    }

    return bay;
} // end of read_input()

// u에서 v로 한 칸 이동할 때의 부호 있는 면적 기여값
llong weight(int u, int v, int n) {
    int col = (u - 1) % n;

    if (v == u + n) return col;   // 아래로 이동
    if (v == u - n) return -col;  // 위로 이동
    return 0;                     // 수평 이동
} // end of weight()

vector<llong> build_prefix(const Bay& bay) {
    int total = bay.n * bay.n;
    vector<llong> prefix(total + 1, 0);

    // {현재 정점, 부모 정점}
    stack<pair<int, int>> st;
    st.emplace(1, 0);

    while (!st.empty()) {
        auto [u, parent] = st.top();
        st.pop();

        for (int v : bay.tree[u]) {
            if (v == parent) continue;

            prefix[v] = prefix[u] + weight(u, v, bay.n);
            st.emplace(v, u);
        }
    }
    return prefix;
} // end of build_prefix()

llong cycle_area(int u, int v, int n, const vector<llong>& prefix) {
    // 트리 경로 u → v를 따라간 뒤, 새 간선 v → u로 복귀
    return abs(prefix[v] - prefix[u] + weight(v, u, n));
} // end of cycle_area()

Edge find_edge(const Bay& bay, const vector<llong>& prefix) {
    int n = bay.n;
    int total = n * n;

    for (int u = 1; u <= total; ++u) {
        int col = (u - 1) % n;

        // 같은 u에서는 오른쪽 간선 (u, u+1)이 사전순으로 먼저 온다.
        if (col < n - 1 && !bay.hasRight[u]) {
            int v = u + 1;
            if (cycle_area(u, v, n, prefix) == bay.targetArea)
                return {u, v};
        }

        if (u + n <= total && !bay.hasDown[u]) {
            int v = u + n;
            if (cycle_area(u, v, n, prefix) == bay.targetArea)
                return {u, v};
        }
    }

    return {0, 0};
} // end of find_edge()

int main() {
    Bay bay = read_input();
    vector<llong> prefix = build_prefix(bay);
    auto [u, v] = find_edge(bay, prefix);
    cout << u << ' ' << v << '\n';
} // end of main()
