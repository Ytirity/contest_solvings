#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <unordered_map>
#include <unordered_set>
#include <iomanip>

int solve1(std::unordered_map<int, std::unordered_set<int>>& neighs){

    std::vector<std::vector<int>> grid;
    std::unordered_set<int> used;

    // create first row
    int corner_val, curr_val;
    for (auto& [k, st] : neighs){
        if (st.size() == 2){
            corner_val = k;
            curr_val = *st.begin();
            break;
        }
    }
    std::vector<int> curr_row = {corner_val, curr_val};
    used.insert(corner_val);
    used.insert(curr_val);

    while (neighs[curr_val].size() != 2){
        for (auto& neigh : neighs[curr_val]){
            if (neighs[neigh].size() < 4 && used.count(neigh) == 0){
                curr_val = neigh;
                break;
            }
        }
        curr_row.push_back(curr_val);
        used.insert(curr_val);
    }
    grid.push_back(curr_row);

    //continue grid creation
    while (true){
        bool has_next = false;
        for (auto& val : curr_row){
            for (auto& neigh : neighs[val]){
                if (used.count(neigh) == 0){
                    val = neigh;
                    used.insert(neigh);
                    has_next = true;
                    break;
                }
            }
        }

        if (has_next)
            grid.push_back(curr_row);
        else
            break;
    }

    // output grid
    for (auto& row : grid){
        for (auto& val : row)
            std::cout << std::setw(6) << val;
        std::cout << '\n';
    }
    // solve2 - easier to calc by grid in output

    return grid[grid.size() / 2][grid[0].size() / 2];
}



int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл\n";
        return 1;
    }

    std::unordered_map<int, std::unordered_set<int>> input;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        int key, val;
        char sep;

        if (ss >> key >> sep) {
            while (ss >> val) {
                input[key].insert(val);
                input[val].insert(key);
                ss >> sep;
            }
        }
    }

    std::cout << solve1(input); // << ' ' << solve2(input) << '\n';

    return 0;
}