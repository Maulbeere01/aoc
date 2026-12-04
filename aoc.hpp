#pragma once
#include <bits/stdc++.h>

using namespace std;

inline string read_input()
{
    ifstream input(AOC_DAY_DIR "/input.txt");
    if (!input) {
        cerr << "input.txt missing⚠️⚠️⚠️⚠️⚠️⚠️⚠️⚠️⚠️⚠️ " << AOC_DAY_DIR << '\n';
        exit(1);
    }
    stringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

inline vector<string> split_lines(const string &str)
{
    vector<string> res;
    stringstream stream(str);
    string line;
    while (std::getline(stream, line)) { res.push_back(line); }
    return res;
}