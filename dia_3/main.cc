#include <iostream>
#include <vector>
#include <string>
#include <fstream>

int main(int argc, char* argv[]) {
  // ---- PARTE 1 ----
  std::ifstream input(argv[1]);
  std::string line;
  std::vector<std::string> map;
  while (std::getline(input, line)) {
    map.push_back(line);
  }

  int count{0};

  for (int i{0}; i < map.size(); ++i) {
    for (int j{0}; j < map[i].size(); ++j) {
      if (map[i][j] == '#') {
        for (int k{j + 1}; k < map[i].size(); ++k) {
          int d = k - j;
          if (i + d >= map.size()) {
            break;
          }
          if (map[i][k] == '#' && map[i + d][j] == '#' && map[i + d][k] == '#') {
            ++count;
          }
        }
      }
    }
  }

  std::cout << count << std::endl;

  // ---- PARTE 2 ----
  
}