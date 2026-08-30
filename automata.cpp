#include <bits/stdc++.h>
using namespace std;

// ============================================================
// DFA
// ============================================================

class DFA {
private:
    int n;
    vector<char> alphabet;
    vector<vector<int>> transition;
    int startState;
    set<int> finalStates;

public:
    void input() {
        cout << "\n===== DFA INPUT =====\n";

        cout << "Enter number of states: ";
        cin >> n;

        int m;
        cout << "Enter number of symbols: ";
        cin >> m;

        alphabet.resize(m);

        cout << "Enter alphabet symbols: ";
        for (int i = 0; i < m; i++)
            cin >> alphabet[i];

        transition.assign(n, vector<int>(m));

        cout << "\nEnter transition table:\n";
        cout << "For every state, enter destination for each symbol.\n";

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cout << "delta(q" << i << ", " << alphabet[j] << ") = q";
                cin >> transition[i][j];
            }
        }

        cout << "Enter start state: q";
        cin >> startState;

        int f;
        cout << "Enter number of final states: ";
        cin >> f;

        cout << "Enter final states: ";
        for (int i = 0; i < f; i++) {
            int x;
            cin >> x;
            finalStates.insert(x);
        }
    }

    int getSymbolIndex(char c) {
        for (int i = 0; i < alphabet.size(); i++) {
            if (alphabet[i] == c)
                return i;
        }
        return -1;
    }

    void display() {
        cout << "\n===== DFA TRANSITION TABLE =====\n";

        cout << "State\t";
        for (char c : alphabet)
            cout << c << "\t";
        cout << "\n";

        for (int i = 0; i < n; i++) {
            cout << "q" << i << "\t";

            for (int j = 0; j < alphabet.size(); j++) {
                cout << "q" << transition[i][j] << "\t";
            }

            cout << "\n";
        }

        cout << "\nStart State: q" << startState;

        cout << "\nFinal States: ";
        for (int x : finalStates)
            cout << "q" << x << " ";

        cout << "\n";
    }

    void testString() {
        string s;

        cout << "\nEnter string to test: ";
        cin >> s;

        int current = startState;

        cout << "\nPath: q" << current;

        for (char c : s) {
            int index = getSymbolIndex(c);

            if (index == -1) {
                cout << "\nInvalid symbol: " << c << "\n";
                return;
            }

            current = transition[current][index];

            cout << " --" << c << "--> q" << current;
        }

        cout << "\n\nResult: ";

        if (finalStates.count(current))
            cout << "ACCEPTED\n";
        else
            cout << "REJECTED\n";
    }

    void run() {
        input();
        display();
        testString();
    }
};


// ============================================================
// NFA
// ============================================================

class NFA {
private:
    int n;
    vector<char> alphabet;

    // transition[state][symbol] = set of destination states
    vector<vector<set<int>>> transition;

    int startState;
    set<int> finalStates;

public:
    void input() {
        cout << "\n===== NFA INPUT =====\n";

        cout << "Enter number of states: ";
        cin >> n;

        int m;
        cout << "Enter number of symbols: ";
        cin >> m;

        alphabet.resize(m);

        cout << "Enter alphabet symbols: ";
        for (int i = 0; i < m; i++)
            cin >> alphabet[i];

        transition.assign(n, vector<set<int>>(m));

        cout << "\nEnter transitions.\n";
        cout << "Enter number of destination states for each transition.\n";

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {

                int k;

                cout << "delta(q" << i << ", "
                     << alphabet[j] << ") has how many states? ";

                cin >> k;

                cout << "Enter destination states: ";

                for (int x = 0; x < k; x++) {
                    int state;
                    cin >> state;

                    transition[i][j].insert(state);
                }
            }
        }

        cout << "Enter start state: q";
        cin >> startState;

        int f;

        cout << "Enter number of final states: ";
        cin >> f;

        cout << "Enter final states: ";

        for (int i = 0; i < f; i++) {
            int x;
            cin >> x;
            finalStates.insert(x);
        }
    }

    int getSymbolIndex(char c) {
        for (int i = 0; i < alphabet.size(); i++) {
            if (alphabet[i] == c)
                return i;
        }

        return -1;
    }

    void display() {
        cout << "\n===== NFA TRANSITION TABLE =====\n";

        cout << "State\t";

        for (char c : alphabet)
            cout << c << "\t";

        cout << "\n";

        for (int i = 0; i < n; i++) {

            cout << "q" << i << "\t";

            for (int j = 0; j < alphabet.size(); j++) {

                cout << "{";

                for (int state : transition[i][j])
                    cout << "q" << state << " ";

                cout << "}\t";
            }

            cout << "\n";
        }

        cout << "\nStart State: q" << startState;

        cout << "\nFinal States: ";

        for (int x : finalStates)
            cout << "q" << x << " ";

        cout << "\n";
    }

    bool containsFinal(const set<int>& states) {
        for (int state : states) {
            if (finalStates.count(state))
                return true;
        }

        return false;
    }

    void testString() {

        string s;

        cout << "\nEnter string to test: ";
        cin >> s;

        set<int> current;

        current.insert(startState);

        cout << "\nInitial states: {q" << startState << "}";

        for (char c : s) {

            int index = getSymbolIndex(c);

            if (index == -1) {
                cout << "\nInvalid symbol: " << c << "\n";
                return;
            }

            set<int> next;

            for (int state : current) {

                for (int destination : transition[state][index]) {
                    next.insert(destination);
                }
            }

            current = next;

            cout << "\nAfter reading '" << c << "': {";

            for (int state : current)
                cout << "q" << state << " ";

            cout << "}";
        }

        cout << "\n\nResult: ";

        if (containsFinal(current))
            cout << "ACCEPTED\n";
        else
            cout << "REJECTED\n";
    }

    // --------------------------------------------------------
    // NFA -> DFA
    // --------------------------------------------------------

    struct DFAResult {

        vector<set<int>> states;

        vector<vector<int>> transition;

        int startState;

        set<int> finalStates;

        vector<char> alphabet;
    };

    DFAResult convertToDFA() {

        DFAResult result;

        result.alphabet = alphabet;

        map<set<int>, int> stateNumber;

        queue<set<int>> q;

        // DFA start state = {NFA start state}
        set<int> start;

        start.insert(startState);

        stateNumber[start] = 0;

        result.states.push_back(start);

        q.push(start);

        result.startState = 0;

        while (!q.empty()) {

            set<int> current = q.front();

            q.pop();

            int currentNumber = stateNumber[current];

            // Make sure transition row exists
            if (result.transition.size() <= currentNumber)
                result.transition.resize(currentNumber + 1);

            result.transition[currentNumber].resize(
                alphabet.size()
            );

            for (int symbol = 0; symbol < alphabet.size(); symbol++) {

                set<int> next;

                // Find all NFA destinations
                for (int state : current) {

                    for (int destination :
                         transition[state][symbol]) {

                        next.insert(destination);
                    }
                }

                // If this subset hasn't appeared before
                if (!stateNumber.count(next)) {

                    int newNumber = result.states.size();

                    stateNumber[next] = newNumber;

                    result.states.push_back(next);

                    q.push(next);
                }

                result.transition[currentNumber][symbol]
                    = stateNumber[next];
            }
        }

        // Find DFA final states
        for (int i = 0; i < result.states.size(); i++) {

            if (containsFinal(result.states[i])) {
                result.finalStates.insert(i);
            }
        }

        return result;
    }

    void displayDFA(DFAResult& dfa) {

        cout << "\n\n========================================";
        cout << "\n        NFA -> DFA RESULT";
        cout << "\n========================================\n";

        cout << "\nDFA States:\n";

        for (int i = 0; i < dfa.states.size(); i++) {

            cout << "D" << i << " = {";

            for (int state : dfa.states[i])
                cout << "q" << state << " ";

            cout << "}";

            if (i == dfa.startState)
                cout << "  <-- START";

            if (dfa.finalStates.count(i))
                cout << "  <-- FINAL";

            cout << "\n";
        }

        cout << "\n===== DFA TRANSITION TABLE =====\n";

        cout << "State\t";

        for (char c : dfa.alphabet)
            cout << c << "\t";

        cout << "\n";

        for (int i = 0; i < dfa.states.size(); i++) {

            cout << "D" << i << "\t";

            for (int j = 0; j < dfa.alphabet.size(); j++) {

                cout << "D"
                     << dfa.transition[i][j]
                     << "\t";
            }

            cout << "\n";
        }

        cout << "\nDFA Start State: D"
             << dfa.startState << "\n";

        cout << "DFA Final States: ";

        for (int state : dfa.finalStates)
            cout << "D" << state << " ";

        cout << "\n";
    }

    void runConversion() {

        input();

        display();

        DFAResult dfa = convertToDFA();

        displayDFA(dfa);
    }

    void run() {

        input();

        display();

        testString();
    }
};


// ============================================================
// MAIN MENU
// ============================================================

int main() {

    int choice;

    while (true) {

        cout << "\n\n";
        cout << "=====================================\n";
        cout << "     AUTOMATA THEORY PROGRAM\n";
        cout << "=====================================\n";

        cout << "1. DFA\n";
        cout << "2. NFA\n";
        cout << "3. NFA -> DFA\n";
        cout << "4. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {

            case 1: {
                DFA dfa;
                dfa.run();
                break;
            }

            case 2: {
                NFA nfa;
                nfa.run();
                break;
            }

            case 3: {
                NFA nfa;
                nfa.runConversion();
                break;
            }

            case 4:
                cout << "\nProgram terminated.\n";
                return 0;

            default:
                cout << "\nInvalid choice!\n";
        }
    }

    return 0;
}