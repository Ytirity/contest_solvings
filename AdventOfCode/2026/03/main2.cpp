#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int solve(std::vector<std::vector<bool>>& grid){
    int result = 0;

    for (int i = 0; i < grid.size(); i++){
        for (int j = 0; j < grid[0].size(); j++){
            if (!grid[i][j])
                continue;
            
            for (int move_r = 1; move_r < (int)grid[0].size() - j; move_r++){
                for (int move_d = 0; move_d < (int)grid.size() - i - move_r; move_d++){
                    if (j - move_d >= 0
                        && grid[i + move_d][j + move_r] && grid[i + move_r][j - move_d]
                        && grid[i + move_d + move_r][j + move_r - move_d]){
                            result++;
                        }
                            
                }
            }
        }
    }

    return result;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл\n";
        return 1;
    }

    std::vector<std::vector<bool>> grid;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::vector<bool> row;
        row.reserve(line.size());

        for (char c : line) {
            row.push_back(c == '#');
        }

        grid.push_back(std::move(row));
    }

    std::cout << solve(grid) << '\n';

    return 0;
}