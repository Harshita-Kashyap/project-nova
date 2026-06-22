#include <iostream>
#include <unordered_map>
#include <vector>
#include <set>

using namespace std;

unordered_map<string, vector<string>> grammar;
unordered_map<string, set<string>> firstSets;
unordered_map<string, set<string>> followSets;

bool isTerminal(string symbol) {
    if (symbol == "#")
        return false;

    return !(symbol[0] >= 'A' && symbol[0] <= 'Z');
}

set<string> computeFirst(string symbol) {
    if (isTerminal(symbol)) {
        return {symbol};
    }

    if (!firstSets[symbol].empty()) {
        return firstSets[symbol];
    }

    set<string> result;

    for (string production : grammar[symbol]) {
        if (production == "#") {
            result.insert("#");
            continue;
        }

        bool allNullable = true;

        for (char ch : production) {
            string nextSymbol(1, ch);

            set<string> nextFirst = computeFirst(nextSymbol);

            for (string item : nextFirst) {
                if (item != "#") {
                    result.insert(item);
                }
            }

            if (nextFirst.find("#") == nextFirst.end()) {
                allNullable = false;
                break;
            }
        }

        if (allNullable) {
            result.insert("#");
        }
    }

    firstSets[symbol] = result;
    return result;
}

set<string> firstOfString(string symbols) {
    set<string> result;

    if (symbols.empty()) {
        result.insert("#");
        return result;
    }

    bool allNullable = true;

    for (char ch : symbols) {
        string symbol(1, ch);

        set<string> first = computeFirst(symbol);

        for (string item : first) {
            if (item != "#") {
                result.insert(item);
            }
        }

        if (first.find("#") == first.end()) {
            allNullable = false;
            break;
        }
    }

    if (allNullable) {
        result.insert("#");
    }

    return result;
}

void computeFollow(vector<string> nonTerminals, string startSymbol) {
    followSets[startSymbol].insert("$");

    bool changed = true;

    while (changed) {
        changed = false;

        for (auto rule : grammar) {
            string lhs = rule.first;
            vector<string> productions = rule.second;

            for (string production : productions) {
                for (int i = 0; i < production.length(); i++) {
                    string currentSymbol(1, production[i]);

                    if (isTerminal(currentSymbol) || currentSymbol == "#") {
                        continue;
                    }

                    string beta = production.substr(i + 1);

                    set<string> firstBeta = firstOfString(beta);

                    int beforeSize = followSets[currentSymbol].size();

                    for (string item : firstBeta) {
                        if (item != "#") {
                            followSets[currentSymbol].insert(item);
                        }
                    }

                    if (firstBeta.find("#") != firstBeta.end()) {
                        for (string item : followSets[lhs]) {
                            followSets[currentSymbol].insert(item);
                        }
                    }

                    int afterSize = followSets[currentSymbol].size();

                    if (afterSize > beforeSize) {
                        changed = true;
                    }
                }
            }
        }
    }
}

void printSet(string name, set<string> values) {
    cout << name << " = { ";

    for (string item : values) {
        cout << item << " ";
    }

    cout << "}" << endl;
}

int main() {
    grammar["S"] = {"ABC"};
    grammar["A"] = {"a", "#"};
    grammar["B"] = {"b", "#"};
    grammar["C"] = {"c"};

    vector<string> nonTerminals = {"S", "A", "B", "C"};

    for (string nt : nonTerminals) {
        computeFirst(nt);
    }

    computeFollow(nonTerminals, "S");

    cout << "FIRST SETS" << endl;
    cout << "----------" << endl;

    for (string nt : nonTerminals) {
        printSet("FIRST(" + nt + ")", firstSets[nt]);
    }

    cout << endl;

    cout << "FOLLOW SETS" << endl;
    cout << "-----------" << endl;

    for (string nt : nonTerminals) {
        printSet("FOLLOW(" + nt + ")", followSets[nt]);
    }

    return 0;
}