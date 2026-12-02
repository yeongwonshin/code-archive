/*Salesman
The salesman A wants to make a meeting plan. With meeting start time and end time for input, the salesman A wants to have meetings with as many companies as possible.

The meeting time is given on a 24-hour basis.
Output the start times and end times of each meeting to be held.
Input
*/
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<pair<int, int>> salesman(int N, vector<pair<int, int>> meetings) {
    vector<pair<int, int>> answer;

    // TODO: Implement the salesman function
    sort(meetings.begin(), meetings.end(), [](const pair<int, int>&a, const pair<int, int>&b){
        if (a.second==b.second) return a.first<b.first;
        return a.second<b.second;
    });
    int lastEnd =0;
    for(int i=0;i<N;i++){
        if(meetings[i].first>=lastEnd){
            answer.push_back(meetings[i]);
            lastEnd = meetings[i].second;
        }
    }
    return answer;
}


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<pair<int, int>> meetings(N);

    for (int i = 0; i < N; i++) {
        cin >> meetings[i].first >> meetings[i].second;
    }

    vector<pair<int, int>> ans = salesman(N, meetings);

    for (auto meeting: ans) {
        cout << meeting.first << " " << meeting.second << " ";
    }
    cout << '\n';

    return 0;
}