#include "aoc.hpp"

const string TEST = R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r)";

vector<string> split(const string &str, size_t len)
{
    vector<string> tokens;
    size_t i = 0;
    do {
        tokens.push_back(str.substr(i, len));
        i += len;
    } while (i < str.length());
    if (str.length() % len != 0) { tokens.back().append(len - (str.length() % len), '?'); }
    return tokens;
}

bool compare_substrings(const string &str1, const string &str2)
{
    for (size_t i = 0; i < str1.length(); i++) {
        if ((str1[i] == '?') || (str2[i] == '?') || (str1[i] == str2[i])) { continue; }
        return false;
    }
    return true;
}

bool compare_tokens(const vector<string> &tokens)
{
    for (size_t i = 0; i < tokens.size() - 1; i++) {
        for (size_t j = i + 1; j < tokens.size(); j++) {
            // cout << "comparing: " << tokens[i] << " <> " + tokens[i+1] << '\n';
            if (!compare_substrings(tokens[i], tokens[j])) { return false; }
        }
    }
    return true;
}

long long solve(const string &barcode)
{
    for (size_t i = 1; i < barcode.length(); i++) {
        vector<string> tokens = split(barcode, i);
        // for(auto token: tokens) {
        //     cout << token << '\n';
        // }
        if (compare_tokens(tokens)) { return i; }
    }
    return barcode.length();
}

long long part1(const vector<string> &barcodes)
{
    long long sum = 0;
    for (auto &code : barcodes) { sum += solve(code); }
    return sum;
}

long long part2(const string& barcode)
{ 
    return solve(barcode);
}

int main()
{
    string barcodes = read_input();
    cout << "day 4.1: " << part1(split_lines(barcodes)) << '\n';
    erase(barcodes, '\n');
    cout << "day 4.2: " << part2(barcodes) << '\n';
}