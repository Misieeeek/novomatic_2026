module;

#include <exception>
#include <iostream>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

module Logger.App;

import Logger.LogParser;
import Logger.LogAnalyzer;
import Logger.FilterFactory;
import Logger.FileLogReader;
import Logger.ConsolePresenter;
import Logger.cmdParser;
import Logger.FilterCriteria;

namespace logg {
int App::run(std::span<const std::string_view> args) {
  CommandLineParser cli;
  FilterCriteria criteria;
  try {
    criteria = cli.parse(args);
  } catch (const std::exception& ex) {
    std::cerr << "Argument error: " << ex.what() << "\n\n"
              << CommandLineParser::helpText();
    return 2;
  }

  if (criteria.showHelp) {
    std::cout << CommandLineParser::helpText();
    return 0;
  }

  if (criteria.inputFile.empty()) {
    std::cerr << "Error: --file <path> is required\n\n"
              << CommandLineParser::helpText();
    return 2;
  }

  try {
    auto parser = std::make_shared<LogParser>();
    FileLogReader reader{criteria.inputFile, parser};
    auto entries = reader.readAll();

    FilterFactory ff;
    auto filter = ff.createFrom(criteria);

    LogAnalyzer analyzer;

    if (criteria.countOnly) {
      auto n = analyzer.count(entries, *filter);
      std::cout << n << '\n';
    } else {
      auto result = analyzer.filter(entries, *filter);
      ConsolePresenter presenter{std::cout};
      presenter.present(result);
    }
    return 0;
  } catch (const std::exception& ex) {
    std::cerr << "Error: " << ex.what() << '\n';
    return 1;
  }
}

int App::run(int argc, char** argv) {
  std::vector<std::string_view> args;
  args.reserve(static_cast<std::size_t>(argc));
  for (int i = 0; i < argc; ++i) {
    args.emplace_back(argv[i]);
  }
  App app;
  return app.run(args);
}
}  // namespace logg
