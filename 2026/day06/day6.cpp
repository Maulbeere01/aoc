#include "aoc.hpp"

vector<pair<int, vector<int>>> parse(const vector<string> &input)
{
    vector<pair<int, vector<int>>> result;
    for (auto &line : input) {
        size_t dash = line.find('-');
        int node = stoi(line.substr(0, dash));

        vector<int> connected;
        istringstream rest(line.substr(dash + 1));
        string part;
        while (getline(rest, part, ',')) { connected.push_back(stoi(part)); }
        result.push_back({node, connected});
    }
    return result;
}

long long part1(const vector<string> &input)
{
    vector<pair<int, vector<int>>> connections = parse(input);
    unordered_map<int, vector<int>> neigh;
    for (auto &e : connections) {
        for (auto &n : e.second) {
            neigh[e.first].push_back(n);
            neigh[n].push_back(e.first);
        }
    }

    queue<int> q;
    unordered_set<int> visited;
    for (auto &[node, neighs] : neigh) {
        if (neighs.size() < 4) {
            q.push(node);
            visited.insert(node);
        }
    }

    while (q.size() > 1) {
        int node = q.front();
        q.pop();
        for (auto &n : neigh[node]) {
            if (visited.count(n) == 0) {
                q.push(n);
                visited.insert(n);
            }
        }
    }
    return q.front();
}

long long part2(const string &barcode)
{ return 0; }

int main()
{
    string manual = read_input();
    cout << "day 6.1: " << part1(split_lines(manual)) << '\n';
    // cout << "day 6.2: " << part2(manual) << '\n';
}