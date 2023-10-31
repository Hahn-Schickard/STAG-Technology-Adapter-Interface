#include "Technology_Adapter_Interface/TechnologyManagerInterface.hpp"

#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"

#include <iostream>

using namespace std;
using namespace HaSLL;
using namespace Technology_Adapter;

int main() {
  try {
    auto repo = std::make_shared<SPD_LoggerRepository>();
    LoggerManager::initialise(repo);

    auto adapter = std::make_unique<TechnologyAdapterInterface>("example");
    auto manager = std::make_unique<TechnologyManagerInterface>();

    cout << "Integration test successful." << endl;
    exit(EXIT_SUCCESS);
  } catch (const exception& ex) {
    cerr << "An unhandled exception occurred while running integration test. "
            "Exception: "
         << ex.what() << endl;
    cerr << "Integration test failed." << endl;
    exit(EXIT_FAILURE);
  }
}
