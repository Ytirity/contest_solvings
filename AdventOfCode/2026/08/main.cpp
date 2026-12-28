#include <iostream>
#include <string>

#include <vector>
#include <array>


std::string solve1(std::string seed, int pwd_st, int pwd_len){
    int curr_st = 0;
    for (int step = 1; seed.size() < pwd_st + pwd_len; step++){
        for (int i = curr_st + step - 1; i >= curr_st; i--){
            seed += seed[i];
        }
        curr_st++;
        // std::cout << seed << '\n';
    }
    return seed.substr(pwd_st - 1, pwd_len);
}

std::string solve2(std::string seed, long long pwd_st, int pwd_len){
    std::vector<std::array<long long, 3>> steps;

    for (long long step = 1, range = seed.size(); range < pwd_st + pwd_len; range+=step, step++){
        steps.push_back({step - 1, range, range + step - 1});
    }

    std::string answ;
    for (long long i = pwd_st - 1; i < pwd_st - 1 + pwd_len; i++){
        long long reduced_i = i;
        int step_i = steps.size() - 1;

        while (reduced_i >= (long long)seed.size()){
            auto& curr_step = steps[step_i];
            if (curr_step[1] <= reduced_i && reduced_i <= curr_step[2]){
                reduced_i = curr_step[0] + (curr_step[2] - reduced_i);
            }
            step_i--;
        }
        answ += seed[reduced_i];
    }

    return answ;
}

int main() {

    std::cout   << solve2("abcde", 60, 8) << '\n'
                << solve2("qkbfmvhp", 1453, 16) << '\n'
                << solve2("abcde", 100000000000060, 8) << '\n'
                << solve2("qkbfmvhp", 100000000001453, 16) << '\n';

    return 0;
}