/*문제
준규는 새로운 언어인 "조말어"를 창조하려고 한다. 먼저, 준규는 조말어의 기초가 되는 단어를 모두 적은 목록을 만들었다. 이 목록에 있는 단어를 "기초 어휘"라고 한다.

이제 기초 어휘를 가지고 새로운 단어를 창조하여 "조말어대사전"을 만들 것이다. "조말어대사전"에 수록될 단어들은 다음의 조건 중 하나를 만족해야 한다.

"기초 어휘"이다.
단어를 두 부분으로 나누었을 때, 앞 부분이 기초 어휘의 앞 부분(혹은 전체)이고, 뒷 부분이 기초어휘의 뒷 부분(혹은 전체)이다. (앞 부분과 뒷 부분은 prefix와 suffix로 이해하면 된다)
위의 규칙을 따른 조말어대사전에는 총 몇 개의 단어들이 수록될까?

입력
첫째 줄에는 기초 어휘의 개수 n(1 ≤ n ≤ 10 000)이 주어진다. 그 다음, n개의 줄에는 각 기초 어휘가 주어진다. 기초 어휘는 길이가 1이상 40이하 이며 소문자 알파벳으로 이루어져있다. 

또한 준규는 매우 게을러서 기초 어휘 목록에 중복된 단어가 있는지 검사하지 않는다. 주의하자.

출력
조말어대사전에 수록될 단어의 개수를 출력한다.

예제 입력 1 
3
abc
def
abef
예제 출력 1 
60

*/

#include <bits/stdc++.h>
using namespace std;

struct Trie {
    vector<array<int, 26>> node;
    long long cnt[26] = {};//0으로 초기화
    //cnt[c]: 길이가 2 이상이고 c로 끝나는 서다 prefix의 개수

    Trie(int capacity) {
        node.reserve(capacity);
        node.push_back({});//기존 node 0으로 모두 초기화(행 하나짜리)
    }

    void insert(const string& s) {
        int cur = 0;

        for (char ch : s) {
            int c = ch - 'a';

            if (node[cur][c] == 0) {//자식노드가 없다면
                node[cur][c] = node.size();//몇 번째 노드인지
                node.push_back({});//모든 원소가 0으로 초기화된 새로운 행 추가

                // 길이가 2 이상인 문자열만 집계
                if (cur != 0)//노드 0은 루트노드임. 시작점 같은 느낌.
//cur!=0이면 이미 최소 한 개의 문자를 처리했음을 의미하고 여기에 새로운 문자 하나 추가하므로 문자열 길이는 최소 2
                    cnt[c]++;
            }

            cur = node[cur][c];
        }
    }

    long long size() {
        return node.size() - 1;
    }//루트는 빈 노드이므로 prefix에 미포함

    void clear() {
        node.clear();//모든 노드(행) 제거
        node.push_back({});
        fill(cnt, cnt + 26, 0);//끝위치는 초기화 범위에 포함하지 않음.
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> words(n);
    bool single[26] = {};
//길이가 1인 기초 어휘가 존재하는지 여부를 체크
//prefix +suffix로 만든 단어는 최소 길이 2 이상인데, 한 글자인 기초 어휘도 사전에 넣기
//위해 single로 구별을 해주는 거임.
    int totalLength = 0;

    for (int i = 0; i < n; i++) {
        cin >> words[i];
        totalLength += words[i].size();

        if (words[i].size() == 1)
            single[words[i][0] - 'a'] = true;
    }

    Trie trie(totalLength + 1);
//totalLength + 1을 capacity로 전달하는 이유는 Trie에서 생성될 수 있는 최대 노드 개수가
//모든 문자열의 길이 합 + 루트 노드 1개이기 때문이다.
    // 1. Prefix Trie 생성
    for (const string& s : words)
        trie.insert(s);

    long long P = trie.size();
    long long prefixCnt[26];

    copy(trie.cnt, trie.cnt + 26, prefixCnt);
//trie.cnt배열의 원소 26개를 prefixCnt배열에 복사

    // 2. 기존 Trie 초기화
    trie.clear();

    // 3. Suffix Trie 생성
    for (string& s : words) {
        reverse(s.begin(), s.end());
        trie.insert(s);
    }

    long long S = trie.size();

    // 4. 모든 prefix와 suffix의 조합
    long long ans = P * S;

    // 5. 중복 제거
    for (int c = 0; c < 26; c++)
        ans -= prefixCnt[c] * trie.cnt[c];

    // 6. 길이가 1인 기초 어휘 추가
    for (int c = 0; c < 26; c++) {
        if (single[c])
            ans++;
    }

    cout << ans << '\n';

    return 0;
}
/*struct Trie {
    vector<vector<int>> node =
        vector<vector<int>>(1, vector<int>(26));

    long long cnt[26] = {};

    Trie(int capacity) {
        node.reserve(capacity);
    }

    void insert(const string& s) {
        int cur = 0;

        for (char ch : s) {
            int c = ch - 'a';

            if (node[cur][c] == 0) {
                node[cur][c] = node.size();
                node.push_back(vector<int>(26));

                if (cur != 0)
                    cnt[c]++;
            }

            cur = node[cur][c];
        }
    }

    long long size() {
        return node.size() - 1;
    }

    void clear() {
        node.clear();
        node.push_back(vector<int>(26));
        fill(cnt, cnt + 26, 0);
    }
};
*/