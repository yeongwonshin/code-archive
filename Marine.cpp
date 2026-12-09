#include<iostream>
#include<queue>
#include<string>
#include<algorithm>
#include<vector>
using namespace std;

string Gifts(const string& d, int n, int m) {
    string digits =d;
    sort(digits.begin(), digits.end());
    digits.erase(unique(digits.begin(), digits.end()), digits.end());
    vector<int> parent(2*n, -1);
    vector<char> choice(2*n);
    queue<int> q;
    parent[0]=0;
    q.push(0);
    int target = n + m;
    while(!q.empty()){
        int cur = q.front();
        q.pop();
        if(cur==target){
            string answer;
            while(cur!=0){
                answer.push_back(choice[cur]);
                cur=parent[cur];
            }
            reverse(answer.begin(), answer.end());
            return answer;

        }
        for(char ch: digits){
            if (cur==0&&ch =='0')continue;
            int digit = ch - '0';
            long long value = 1LL*(cur%n)*10+digit;
            int next;
            if(cur<n&&value<n) next = (int)value;
            else next = n+(int)(value%n);
            if(parent[next]!=-1)continue;
            parent[next]=cur;
            choice[next]=ch;
            q.push(next);
        }
    }
    

    return "IMPOSSIBLE";
}

int main() {
    ios_base::sync_with_stdio(0);
    int test_num;
    cin >> test_num;

    while (test_num--) {
        string d;
        int n, m;
        cin >> d >> n >> m;

        cout << Gifts(d, n, m) << "\n";
    }

    return 0;
}
