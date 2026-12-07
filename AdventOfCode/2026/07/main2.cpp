#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using ll = long long;
using Matrix = std::vector<std::vector<ll>>;

std::pair<ll, ll> parse_xy(const std::string& s) {
    size_t comma = s.find(',');
    return {std::stoll(s.substr(0, comma)), std::stoll(s.substr(comma + 1))};
}

// Приводит расширенную матрицу (num_vars переменных + 2 столбца ответов X и Y) к ступенчатому виду
// Возвращает ранг матрицы (количество обработанных ненулевых строк)
// Делается в long long, чтобы не терять в точности (проще - делать в double, и не делать gdc - делается, чтобы выйти за ll ограничения)
int gauss_jordan(Matrix& mat, int num_vars) {
    int m = mat.size();
    int total_cols = num_vars + 2;
    int row = 0;

    for (int col = 0; col < num_vars && row < m; col++) {
        int sel = -1;
        for (int i = row; i < m; i++) {
            if (mat[i][col] != 0) {
                sel = i;
                break;
            }
        }
        if (sel == -1)
            continue;

        std::swap(mat[sel], mat[row]);
        ll pivot = mat[row][col];

        for (int i = 0; i < m; i++) {
            if (i == row || mat[i][col] == 0)
                continue;

            ll factor = mat[i][col];
            ll g = 0;
            for (int j = 0; j < total_cols; j++) {
                mat[i][j] = mat[i][j] * pivot - mat[row][j] * factor;
                g = std::gcd(g, std::abs(mat[i][j]));
            }
            if (g > 1) {
                for (int j = 0; j < total_cols; j++)
                    mat[i][j] /= g;
            }
        }
        row++;
    }

    return row;
}

std::unordered_map<std::string, std::pair<ll, ll>> extract_solutions(
    const Matrix& mat, int rank, const std::vector<std::string>& id_var) {
    
    int n = id_var.size();
    std::unordered_map<std::string, std::pair<ll, ll>> coords;

    for (int i = 0; i < rank; i++) {
        int non_zero = 0;
        int target_col = -1;
        for (int j = 0; j < n; j++) {
            if (mat[i][j] != 0) {
                non_zero++;
                target_col = j;
            }
        }
        if (non_zero == 1) {
            ll k = mat[i][target_col];
            coords[id_var[target_col]] = {mat[i][n] / k, mat[i][n + 1] / k};
        }
    }

    return coords;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) return 1;

    std::unordered_map<std::string, int> var_id;
    std::vector<std::string> id_var;
    auto get_id = [&](const std::string& name) {
        if (!var_id.count(name)) {
            var_id[name] = id_var.size();
            id_var.push_back(name);
        }
        return var_id[name];
    };

    struct RawEq {
        std::vector<std::pair<int, ll>> terms;
        ll rx, ry;
    };
    std::vector<RawEq> raw_eqs;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string a, word, b, c;
        if (!(iss >> a >> word >> word)) continue;

        RawEq e;
        if (word == "at") {
            iss >> b;
            auto [x, y] = parse_xy(b);
            e.terms.push_back({get_id(a), 1});
            e.rx = x;
            e.ry = y;
        } else if (word == "between") {
            iss >> b >> word >> c;
            e.terms.push_back({get_id(a), 2});
            e.terms.push_back({get_id(b), -1});
            e.terms.push_back({get_id(c), -1});
            e.rx = 0;
            e.ry = 0;
        } else {
            auto [dx, dy] = parse_xy(word);
            iss >> word >> b;
            e.terms.push_back({get_id(a), 1});
            e.terms.push_back({get_id(b), -1});
            e.rx = dx;
            e.ry = dy;
        }
        raw_eqs.push_back(e);
    }

    int n = id_var.size();
    Matrix mat(raw_eqs.size(), std::vector<ll>(n + 2, 0));
    for (int i = 0; i < raw_eqs.size(); i++) {
        for (auto [col, coeff] : raw_eqs[i].terms)
            mat[i][col] += coeff;
        
        mat[i][n] = raw_eqs[i].rx;
        mat[i][n + 1] = raw_eqs[i].ry;
    }

    int rank = gauss_jordan(mat, n);
    auto coords = extract_solutions(mat, rank, id_var);

    std::cout << "SHOVEL" << " = " << coords["SHOVEL"].first << "," << coords["SHOVEL"].second << "\n";
    std::cout << "X" << " = " << coords["X"].first << "," << coords["X"].second << "\n";

    return 0;
}
