#include <HaSLL/LoggerManager.hpp>
#include <gtest/gtest.h>

#include <iostream>

using namespace std;
using namespace HaSLL;

int main(int argc, char** argv) {
  int status = -1;
  try {
    LoggerManager::initialise(makeDefaultRepository());
    cout << "Setting up the GTest Framework" << endl;
    testing::InitGoogleTest(&argc, argv);

    cout << "Running tests" << endl;
    auto status = RUN_ALL_TESTS();
    cout << "Tests finished, result: " << status << endl;
  } catch (const exception& ex) {
    cerr << "An unhandled exception occurred while running unit tests. "
            "Exception: "
         << ex.what() << endl;
  }
  LoggerManager::terminate();
  return status;
}
