#include <iostream>
#include <memory>

import AutoLayout.App;

int main(int argc, char* argv[]) {
  std::filesystem::path inputPath = "data/sample.json";
  std::filesystem::path outputPath = "output.png";

  if (argc >= 2) {
    inputPath = argv[1];
  }
  if (argc >= 3) {
    outputPath = argv[2];
  }
}
