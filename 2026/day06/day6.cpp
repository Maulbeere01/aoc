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

unordered_map<int, pair<int, int>>  get_coords(unordered_map<int, vector<int>> connections) {
    unordered_map<int, pair<int, int>> pos;
    int corner;
    for(auto &[node, neighs] : connections) {
        if(neighs.size() == 2) {
            corner = node;
            break;
        }
    }

    vector<int> first_row;
    int x = 0, y = 0;
    first_row.push_back(corner);
    pos[corner] = {x++, y};
    int next = connections[corner][0];
    while (true) {
        first_row.push_back(next);
        pos[next] = {x++, y};
        if(connections[next].size() == 2) break;
        for (int other : connections[next]) {
            if(!pos.count(other) && connections[other].size() < 4) {
                next = other;
                break;
            }
        }
    }

    while(true) {
        x = 0;
        y++;
        vector<int> row;
        for (int node : first_row) {
            for (int other : connections[node]) {
                if (!pos.count(other)) {
                    row.push_back(other);
                    break;
                }
            }
        }
        if (row.empty()) break;
        for(int node : row) pos[node] = {x++, y};
        first_row = row;
    }
    return pos;
}

pair<int, int> part2(const vector<string> &input)
{
    vector<pair<int, vector<int>>> connections = parse(input);
    unordered_map<int, vector<int>> neigh;
    for (auto &e : connections) {
        for (auto &n : e.second) {
            neigh[e.first].push_back(n);
            neigh[n].push_back(e.first);
        }
    }
    unordered_map<int, pair<int, int>> pos = get_coords(neigh);
    // for(auto [node, cords] : pos) {
    //     cout << node << " : " << cords.first << ", " << cords.second << '\n';
    // }
    cout << " x1= " << pos[1].first << " y1= " << pos[1].second << " x2= " << pos[2].first << " y2= " << pos[2].second << " x3= " << pos[3].first << " y3= " << pos[3].second << '\n';
    cout << "x1 - x2 = " << pos[1].first -pos[2].first << '\n';
    cout << "y1 - y2 = " << pos[1].second -pos[2].second << '\n';
    cout << "supposed to be: " << '\n';
    cout << "x1 - x2 = " << (47 - 29) << '\n';
    cout << "y1 - y2 = " << (30 - 59) << "\n\n";

    cout << "x2 - x3 = " << pos[2].first -pos[3].first << '\n';
    cout << "y2 - y3 = " << pos[2].second -pos[3].second << '\n';
    cout << "supposed to be: " << '\n';
    cout << "x2 - x3 = " << (29 - 56) << '\n';
    cout << "y2 - y3 = " << (59 - 35) << "\n\n";

    cout << "x1 - x3 = " << pos[1].first -pos[3].first << '\n';
    cout << "y1 - y3 = " << pos[1].second -pos[3].second << '\n';
    cout << "supposed to be: " << '\n';
    cout << "x1 - x3 = " << (47 - 56) << '\n';
    cout << "y1 - y3 = " << (30 - 35) << "\n\n";
    pos[2026] = {pos[2026].first * -1 + (47 + pos[1].first), pos[2026].second + (30 - pos[1].second)};

    return pos[2026]; 
}

int main()
{
    string manual = read_input();
    // cout << "day 6.1: " << part1(split_lines(manual)) << '\n';
    pair coords2026 = part2(split_lines(manual));
    cout << coords2026.first << ", " << coords2026.second << '\n';
}