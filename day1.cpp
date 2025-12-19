#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> readRows(const std::string& file) {
    std::vector<std::string> rows;

    std::ifstream inputFile(file);

    std::string row;
    
    while (std::getline(inputFile, row)) {
        rows.push_back(row);
    }

    return rows;
}

int main() {
    int cnt = 0;
    std::vector<std::string> allRows = readRows("input.txt");
    int dial = 50;

    for (auto& row : allRows) {
        char dir = row[0];
        int dist = std::stoi(row.substr(1));
        
        // Zähle wie oft wir 0 passieren
        int firstHit;
        if (dir == 'L') {
            firstHit = (dial == 0) ? 100 : dial;
        } else {
            firstHit = (dial == 0) ? 100 : (100 - dial);
        }
        
        if (dist >= firstHit) {
            cnt += (dist - firstHit) / 100 + 1;
        }
        
        // Update dial position
        if (dir == 'L') {
            dial = ((dial - dist) % 100 + 100) % 100;
        } else {
            dial = (dial + dist) % 100;
        }
    }
    
    std::cout << cnt << std::endl;
    return 0;
}