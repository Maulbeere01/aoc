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

vector<pair<int, string>> v;

long long part1()
{
    unordered_map<string, int> m;
    // istringstream input(TEST);
    ifstream input(AOC_DAY_DIR "/input.txt");
    string line;
    while (getline(input, line)) { m[line]++; }
    for (auto entry : m) { v.push_back({entry.second, entry.first}); }
    sort(v.begin(), v.end());
    int64_t result = 1;
    for (int i = 1; i <= 3; i++) { result *= stoi(v[v.size() - i].second); }
    return result;
}

long long part2()
{
    int64_t result = 1;
    for (int i = 0; i < 3; i++) { result *= stoi(v[i].second); }
    return result;
}

int main()
{
    cout << "day 1.1: " << part1() << '\n';
    cout << "day 1.2: " << part2() << '\n';
}
