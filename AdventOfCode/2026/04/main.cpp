#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int solve1(std::vector<std::string>& barcodes){
    int result = 0;

    for (auto& barcode : barcodes){
        for (int temp_size = 1; temp_size <= barcode.size(); temp_size++){
            std::vector<char> temp(temp_size, '?');
            for (int i = 0; i < barcode.size(); i++){
                if (temp[i % temp_size] != '?' && barcode[i] != '?' 
                    && temp[i % temp_size] != barcode[i])
                    goto bad_template;
                if (temp[i % temp_size] == '?')
                    temp[i % temp_size] = barcode[i];
            }
            result += temp_size;
            break;

            bad_template:;
        }
    }

    return result;
}

int solve2(std::vector<std::string>& barcode_parts){
    std::string barcode = "";
    for (auto& barcode_part : barcode_parts){
        barcode += barcode_part;
    }

    for (int temp_size = 1; temp_size <= barcode.size(); temp_size++){
        std::vector<char> temp(temp_size, '?');
        for (int i = 0; i < barcode.size(); i++){
            if (temp[i % temp_size] != '?' && barcode[i] != '?' 
                && temp[i % temp_size] != barcode[i])
                goto bad_template;
            if (temp[i % temp_size] == '?')
                temp[i % temp_size] = barcode[i];
        }
        return temp_size;

        bad_template:;
    }

    return 0;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл\n";
        return 1;
    }

    std::vector<std::string> input;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        input.push_back(line);
    }

    std::cout << solve1(input) << ' ' << solve2(input) << '\n';

    return 0;
}