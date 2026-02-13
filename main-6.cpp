
#include <iostream>
#include <vector>
#include <set>
#include <queue>
#include <map>
#include <string>
#include <algorithm>

using namespace std;

class eNFAtoDFA {
public:
    int numStates, numAlphabets, numAcceptStates, numTransitions, numQueries;
    vector<char> alphabets;
    int initialState;
    set<int> acceptStates;
    map<pair<int, char>, set<int>> transitions;
    vector<string> queries;
    
    void input() {
        cin >> numStates >> numAlphabets >> numAcceptStates >> numTransitions >> numQueries;
        
        alphabets.resize(numAlphabets);
        for (int i = 0; i < numAlphabets; ++i) {
            cin >> alphabets[i];
        }
        
        cin >> initialState;
        
        for (int i = 0; i < numAcceptStates; ++i) {
            int state;
            cin >> state;
            acceptStates.insert(state);
        }
        
        for (int i = 0; i < numTransitions; ++i) {
            int from, to;
            char symbol;
            cin >> from >> symbol >> to;
            transitions[make_pair(from, symbol)].insert(to);
        }
        
        queries.resize(numQueries);
        for (int i = 0; i < numQueries; ++i) {
            cin >> queries[i];
        }
    }
    
    set<int> epsilonClosure(int state) {
        set<int> closure;
        queue<int> q;
        q.push(state);
        closure.insert(state);
        
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            
            for (int nextState : transitions[make_pair(cur, '$')]) {
                if (closure.find(nextState) == closure.end()) {
                    closure.insert(nextState);
                    q.push(nextState);
                }
            }
        }
        
        return closure;
    }
    
    set<int> move(const set<int>& states, char symbol) {
        set<int> result;
        for (int state : states) {
            for (int nextState : transitions[make_pair(state, symbol)]) {
                set<int> closure = epsilonClosure(nextState);
                result.insert(closure.begin(), closure.end());
            }
        }
        return result;
    }
    
    void solve() {
        input();
        
        vector<set<int>> dfaStates = {epsilonClosure(initialState)};
        map<set<int>, int> dfaStateIndex;
        dfaStateIndex[dfaStates[0]] = 0;
        
        queue<int> q;
        q.push(0);
        
        map<pair<int, char>, int> dfaTransitions;
        
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            
            for (char symbol : alphabets) {
                if (symbol == '$') continue;
                
                set<int> newState = move(dfaStates[cur], symbol);
                
                if (!newState.empty() && dfaStateIndex.find(newState) == dfaStateIndex.end()) {
                    dfaStateIndex[newState] = dfaStates.size();
                    dfaStates.push_back(newState);
                    q.push(dfaStateIndex[newState]);
                }
                
                if (!newState.empty()) {
                    dfaTransitions[make_pair(cur, symbol)] = dfaStateIndex[newState];
                }
            }
        }
        
        set<int> dfaAcceptStates;
        for (const auto& state : dfaStateIndex) {
            for (int acceptState : acceptStates) {
                if (state.first.find(acceptState) != state.first.end()) {
                    dfaAcceptStates.insert(state.second);
                    break;
                }
            }
        }
        
        /*Print the DFA definition
        int numDFAStates = dfaStates.size();
        int numAcceptModes = dfaAcceptStates.size();
        
        cout << numDFAStates << " " << numAcceptModes << endl;
        
        cout << "0" << endl;
        
        for (int acceptState : dfaAcceptStates) {
            cout << acceptState << " ";
        }
        cout << endl;
        
        for (int i = 0; i < numDFAStates; ++i) {
            for (char symbol : alphabets) {
                if (symbol == '$') continue;
                
                auto it = dfaTransitions.find(make_pair(i, symbol));
                if (it != dfaTransitions.end()) {
                    int j = it->second;
                    cout << i << " " << symbol << " " << j << endl;
                }
            }
        }*/
        
        for (const string& query : queries) {
            int cur = 0;
            bool valid = true;
            
            for (char ch : query) {
                if (dfaTransitions.find(make_pair(cur, ch)) != dfaTransitions.end()) {
                    cur = dfaTransitions[make_pair(cur, ch)];
                } else {
                    valid = false;
                    break;
                }
            }
            
            if (valid && dfaAcceptStates.find(cur) != dfaAcceptStates.end()) {
                cout << "YES" << endl;
            } else {
                cout << "NO" << endl;
            }
        }
    }};

int main() {
    eNFAtoDFA().solve();
    return 0;
}
