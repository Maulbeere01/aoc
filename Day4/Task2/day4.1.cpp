#include <iostream>
#include <fstream>
#include <vector>
#include <string>

int main() {
    std::ifstream file("../input.txt");

    std::string line;
    std::vector<std::vector<char>> paper;
    int total_count = 0;

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::vector<char> row(line.begin(), line.end());
        paper.push_back(row);
    }
    bool removed_roll = true;
    while(removed_roll){
        removed_roll = false;
        for (int i = 0; i < (int)paper.size(); i++) {
            for (int j = 0; j < (int)paper[0].size(); j++) {
                if(paper[i][j] != '@') continue;
                int neighbors = 0;
                
                for (int k = i - 1; k <= i + 1; k++) {
                    for (int l = j - 1; l <= j + 1; l++) {
                        if (k == i && l == j) continue;
                        
                        if (k < 0 || l < 0 || k >= (int)paper.size() || l >= (int)paper[0].size()) {
                            continue;
                        }

                        if (paper[k][l] == '@') {
                            neighbors++;
                        }
                    }
                }

                if (neighbors < 4) {
                    paper[i][j] = '#';
                    removed_roll = true;
                    total_count++;
                }
            }
        }
     }

    std::cout << total_count << '\n';
    return 0;
}