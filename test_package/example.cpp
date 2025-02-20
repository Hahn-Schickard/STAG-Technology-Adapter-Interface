#include "Technology_Adapter_Interface/TechnologyAdapterInterface.hpp"

#include "HaSLL/LoggerManager.hpp"

#include <iostream>

using namespace std;
using namespace HaSLL;
using namespace Technology_Adapter;

int main() {
  int status = EXIT_SUCCESS;
  try {
    LoggerManager::initialise(makeDefaultRepository());

    auto adapter = std::make_unique<TechnologyAdapterInterface>("example");
    try {
      adapter->start();
      status = EXIT_FAILURE;
      cerr << "Integration test failed. Adapter started without interfaces "
              "being set"
           << endl;
    } catch (const std::logic_error& ex) {
      cout << "Integration test successful." << endl;
    }

  } catch (const exception& ex) {
    cerr << "An unhandled exception occurred while running integration test. "
            "Exception: "
         << ex.what() << endl;
    cerr << "Integration test failed." << endl;
    status = EXIT_FAILURE;
  }
  LoggerManager::terminate();
  exit(status);
}
