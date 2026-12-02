#include <sstream>
#include <fstream>
#include <string>
#include <iostream>

#include <unordered_map>

int solve(std::string route){
    const std::unordered_map<char, int> mp = {
      {'r', 0},
      {'o', 1},
      {'y', 2},
      {'g', 3},
      {'b', 4},
      {'v', 5}
    };

    int res = 0;
    int curr = 1;
    for (auto ch : route){
        res += ((6 + mp.at(ch) - curr) % 6 + 1);
        curr = mp.at(ch) + 1;
    }
    return res;
}

int main(){
	std::ifstream in("input.txt");

	std::unordered_map<int, int> counts;

	int answ = 0;
	for (std::string line; std::getline(in, line); ){
		std::istringstream iss(line);

		std::string str;
		iss >> str;
        
		std::cout << solve(str) << '\n';
	}

	return 0;
}