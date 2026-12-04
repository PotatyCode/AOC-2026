#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
int main() {
  std::ifstream file("input.txt");
  std::string line;

  if (!file)
    return 1;

  std::unordered_map<int, int> list;
  while (std::getline(file, line)) {
    int line_num = std::stoi(line);
    ++list[line_num];
  }
  std::multimap<int, int> rev_list;
  for (const auto &value : list) {
    rev_list.insert({value.second, value.first});
  };
  for (const auto &value : rev_list) {
    std::cout << value.first << ':' << value.second << '\n';
  }
};
