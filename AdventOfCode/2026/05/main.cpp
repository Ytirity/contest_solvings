#include <iostream>
#include <functional>
#include <unordered_set>

int change(int val, int from_num, int to_num){
    if (val == 0 && from_num == 0)
        return to_num;

    int result = 0;
    int mult = 1;
    while (val != 0){
        int curr_num = val % 10;
        val /= 10;
        result += mult * (curr_num == from_num ? to_num : curr_num);
        mult *= 10;
    }
    return result;
}

//[/3]
int op1(int val){ 
    return val / 3;
}
//[*5]
int op2(int val){
    return val * 5;
}
//[*8]
int op3(int val){
    return val * 8;
}
//[bksp]
int op4(int val){
    return val / 10;
}
//[9]
int op5(int val){
    return val * 10 + 9;
}
//[1->9]
int op6(int val){
    return change(val, 1, 9);
}
//[2]
int op7(int val){
    return val * 10 + 2;
}
//[oct]
int op8(int val){
    int result = 0;
    int mult = 1;
    while (val != 0){
        result += (val % 8) * mult;
        val /= 8;
        mult *= 10;
    }
    return result;
}
//[0->3]
int op9(int val){
    return change(val, 0, 3);
}

std::vector<std::function<int(int)>> ops = {op1, op2, op3, op4, op5, op6, op7, op8, op9};

int solve1(){
    std::unordered_set<int> vals;
    for (int i = 0; i < 9 * 9 * 9; i++){
        int curr = i;
        int val = 0;

        val = ops[curr % 9](val);
        curr /= 9;
        val = ops[curr % 9](val);
        curr /= 9;
        val = ops[curr](val);
        
        vals.insert(val);
    }

    int sum = 0;
    for (int val : vals){
        sum += val;
    }
    return sum;
}

int solve2(){
    std::unordered_set<int> vals;
    std::unordered_set<int> to_consider = {0};

    while (!to_consider.empty()){
        int curr = *to_consider.begin();
        
        for (auto& op : ops){
            int next = op(curr);

            if (next <= 9999 && vals.count(next) == 0)
                to_consider.insert(next);
        }

        vals.insert(curr);
        to_consider.erase(curr);
    }

    int sum = 0;
    for (int val : vals){
        sum += val;
    }
    return sum;
}

int main() {

    std::cout << solve1() << ' ' << solve2() << '\n';

    return 0;
}