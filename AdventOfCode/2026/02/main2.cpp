#include <sstream>
#include <fstream>
#include <string>
#include <iostream>

#include <unordered_map>

int solve(std::string route){
    std::unordered_map<char, int> mp;
    for (auto ch : route){
        mp[ch]++;
    }
    mp['r']++;

    //int res = 5 * 5; // assumption all letters exist - wrong assumption! - no `y` letter
    int res = 5 * 3 + 4; 
    for (auto& [_, v] : mp){
        res += ((v - 1) * 6);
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