#include <sstream>
#include <fstream>
#include <string>
#include <iostream>

#include <unordered_map>

int main(){
	std::ifstream in("input.txt");

	std::unordered_map<int, int> counts;
	
	for (std::string line; std::getline(in, line); ){
		std::istringstream iss(line);

		int val;
		iss >> val;
		counts[val]++;		
	}

    std::pair<int, int> best[3];
    for (auto& [k, v] : counts){
        int key = k;
        int val = v;
        std::cout << "A " << key << ' ' << val << '\n';
        for (int i = 0; i < 3; i++){
            if (best[i].second == 0 || best[i].second > val){
                std::swap(best[i].first, key);
                std::swap(best[i].second, val);
            }
        }
    }
	for (auto& bst : best){
        std::cout << bst.first << ' ' << bst.second << '\n';
    }

	return 0;
}