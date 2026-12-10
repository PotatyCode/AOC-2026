#include <alloca.h>
#include <cstddef>
#include <fstream>
#include <numeric>
#include <print>
#include <string>
#include <vector>
bool checkPattern(const std::string &line, const std::string &pattern);
void fixLine(std::string &line, size_t patternSize);
std::vector<std::string> parseFile(const std::string input);
int main() {
  auto inputs = 0;
  std::vector<std::string> code = parseFile("input.txt");
  std::string line = std::accumulate(code.begin(), code.end(), std::string(""));
  for (std::size_t i = 1; i <= line.size(); i++) {
    auto tmpLine = line;
    fixLine(tmpLine, i);
    auto pattern = tmpLine.substr(0, i);
    if (checkPattern(tmpLine, pattern)) {
      std::println("{}", pattern);
      inputs += pattern.size();
      break;
    }
  }
  std::print("{0}", inputs);
}
std::vector<std::string> parseFile(const std::string input) {
  std::vector<std::string> code;
  std::ifstream file(input);
  std::string line;
  while (std::getline(file, line)) {
    code.push_back(line);
  }
  return code;
}
#include <string>

void fixLine(std::string &line, std::size_t patternSize) {
  if (patternSize == 0)
    return;

  for (std::size_t i = 0; i < patternSize && i < line.size(); ++i) {
    char replacement = 'r';

    for (std::size_t j = i; j < line.size(); j += patternSize) {
      if (line[j] != '?') {
        replacement = line[j];
        break;
      }
    }

    for (std::size_t j = i; j < line.size(); j += patternSize) {
      if (line[j] == '?')
        line[j] = replacement;
    }
  }
}
bool checkPattern(const std::string &line, const std::string &pattern) {
  for (std::size_t i = 0; i < line.size(); i++) {
    auto giveLine = line.at(i);
    auto patternAtPoint = pattern[i % pattern.size()];
    if (line.at(i) != pattern[i % pattern.size()]) {
      return false;
    }
  }
  return true;
}
