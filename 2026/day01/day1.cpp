#include "aoc.hpp"

const string TEST = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";

long long part1() {
    unordered_map<string, int> m;
    // istringstream input(TEST);
    ifstream input(AOC_DAY_DIR "/input.txt");
    string line;
    while(getline(input, line)) { m[line]++; }
    priority_queue<pair<int, string>> pq;
    for(auto entry : m) { pq.push({entry.second, entry.first}); }
    int64_t result = 1;
    for( int i = 0; i < 3; i++){
        result *= stoi(pq.top().second);
        pq.pop();
     }
    return result;
}

int main() {
    cout << "day 1.1: " << part1() << '\n';
}
