#include "TechnologyAdapterInterface.hpp"

#include <HaSLL/LoggerManager.hpp>
#include <Information_Model_Mocks/MockBuilder.hpp>

#include <chrono>
#include <iostream>
#include <thread>

using namespace std;
using namespace HaSLL;
using namespace Information_Model::testing;
using namespace Technology_Adapter;

struct ExampleModelRepository : ModelRepository {
  bool add(const Information_Model::DevicePtr&) override {
    // dummy implementation
    return true;
  }

  bool remove(const std::string&) override {
    // dummy implementation
    return true;
  }
};

struct ExampleTechnologyAdapter : public TechnologyAdapterInterface {
  explicit ExampleTechnologyAdapter() : TechnologyAdapterInterface("Example") {}

  void interfaceSet() final {
    cout << "Interfaces will only be set after constructor, but before start "
            "call"
         << endl;
  }

  void start() final {
    TechnologyAdapterInterface::start();
    logger->trace("This is how you decorate the start call");
  }
};

int main() {
  int status = EXIT_SUCCESS;
  try {
    LoggerManager::initialise(makeDefaultRepository());
    {
      auto example_technology_adapter = make_shared<ExampleTechnologyAdapter>();
      // simulate that interfaces where set
      example_technology_adapter->setInterfaces(
          []() { return make_shared<MockBuilder>(); },
          make_shared<ExampleModelRepository>());

      example_technology_adapter->start();

      this_thread::sleep_for(10ms);

      example_technology_adapter->stop();
    }
    cout << "Example finished" << endl;
  } catch (const exception& ex) {
    cerr << "An unhandled exception occurred while running mock test. "
            "Exception: "
         << ex.what() << endl;
    status = EXIT_FAILURE;
  }
  LoggerManager::terminate();
  exit(status);
}
