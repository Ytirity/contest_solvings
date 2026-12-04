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

            for (int k = j+1; k < grid[0].size(); k++){
                if (!grid[i][k])
                    continue;
                
                int sq_size = k - j;
                if (i + sq_size < grid.size() && grid[i + sq_size][j]
                     && grid[i + sq_size][k])
                     result++;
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