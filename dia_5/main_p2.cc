#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_set>
#include <sstream>

int main(int argc, char* argv[]) {
  std::ifstream input(argv[1]);
  std::vector<std::string> buttons;
  std::string token;
  while (input >> token) {
    if (token.size() >= 2 && token.front() == '[' && token.back() == ']') {
      buttons.push_back(token.substr(1, token.size() - 2));
    }    
  }
  std::unordered_set<int> results = {0};
  std::vector<int> actual = {0};

  while (!actual.empty()) {
    std::vector<int> nuevos;
    for (int number : actual) {
      for (std::string& button : buttons) {
        int result{0};
        if (button == "bksp") { 
          result = number / 10; 
        } else if (button == "oct") {
            std::stringstream ss;
            ss << std::oct << number;
            result = std::stoll(ss.str());
        } else if (button[0] == '*') {
            result = number * std::stoll(button.substr(1));
        } else if (button[0] == '/') {
            result = number / std::stoll(button.substr(1));
        } else if (button.find("->") != std::string::npos) {
            size_t flecha = button.find("->");
            std::string a = button.substr(0, flecha);
            std::string b = button.substr(flecha + 2);
            std::string texto = std::to_string(number);
            size_t pos = 0;
            while ((pos = texto.find(a, pos)) != std::string::npos) {
              texto.replace(pos, a.length(), b);
              pos += b.length();
            }
            result = std::stoll(texto);
        } else {
            if (number == 0) {
              result = std::stoll(button);
            } else {
                result = std::stoll(std::to_string(number) + button);
            }
        }
        if (result > 9999) { continue; }
        
        if (results.find(result) == results.end()) {
          results.insert(result);
          nuevos.push_back(result);
        }
      }
    }

        // Pasar a la siguiente vuelta con los números nuevos
    actual = std::move(nuevos);
  }

    // Sumar todos los números únicos obtenidos
  long long total = 0;
  for (long long number : results) {
    total += number;
  }

  std::cout << total << "\n";
  return 0;
}