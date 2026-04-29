#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include <iomanip>

void parseLine(const std::string& line, std::string& name, double& amount, std::string& excluded) {
    std::stringstream ss(line);
    ss >> name >> amount;
    std::string slash;
    ss >> slash;
    std::getline(ss, excluded);
    if (!excluded.empty() && excluded[0] == ' ') {
        excluded.erase(0, 1);
    }
}

int main()
{
    std::ifstream file("dopfile.txt");
    std::ofstream file_ans("dopans.txt");
    file_ans << std::fixed << std::setprecision(1);
    int cnt;
    file >> cnt;
    std::string* names = new std::string[cnt];
    for (int i = 0; i < cnt; i++){
        file >> names[i];
    }
    std::map<std::string, double> paid;
    std::map<std::string, double> norm;
    for (int i = 0; i < cnt; i++) {
        paid[names[i]] = 0;
    }
    for (int i = 0; i < cnt; i++) {
        norm[names[i]] = 0;
    }
    std::string line;
    getline(file, line);
    while (getline(file,line)) {
        if (line.empty()) continue;
        std::string name;
        double amount;
        std::string excluded;
        parseLine(line, name, amount, excluded);
        paid[name] += amount;
        if (excluded.empty()) {
            double share = amount/cnt;
            for (int i = 0; i < cnt; i++) {
                norm[names[i]] += share;
            }
        }
        else {
            int involved = 0;
            for (int i = 0; i < cnt; i++){
                if (excluded.find(names[i]) == std::string::npos) {
                    involved++;
                }
            }
            double share = amount / involved;
            for (int i = 0; i < cnt; i++){
                if (excluded.find(names[i]) == std::string::npos) {
                    norm[names[i]] += share;
                }
            }
        }
    }
    std::map<std::string,double> balance;
    for (int i = 0; i < cnt; i++) {
        balance[names[i]] = paid[names[i]] - norm[names[i]];
    }
    std::vector<std::pair<std::string, double>> debt;
    std::vector<std::pair<std::string, double>> credit;
    for (int i = 0; i < cnt; i++) {
        std::string name = names[i];
        double b = balance[name];
        if (b < 0) {
            debt.push_back({name, -b});
        }
        else if (b > 0) {
            credit.push_back({name, b});
        }
    }
    for (int i = 0; i < cnt; i++) {
        file_ans << names[i] << " " << paid[names[i]] << " " << norm[names[i]] << "\n";
    }
    int i = 0;
    int j = 0;
    while (i < debt.size() && j < credit.size()) {
        double pay = std::min(debt[i].second, credit[j].second);
        file_ans << debt[i].first << " " << pay << " " << credit[j].first << "\n";
        debt[i].second -= pay;
        credit[j].second -= pay;
        if (debt[i].second == 0) {
            i++;
        }
        if (credit[j].second == 0) {
            j++;
        }
    }
    return 0;
}