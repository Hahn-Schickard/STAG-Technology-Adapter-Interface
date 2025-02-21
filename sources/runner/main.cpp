#include "TechnologyAdapterInterface.hpp"
#include "mocks/ModelRepositoryInterface_MOCK.hpp"

#include "HaSLL/LoggerManager.hpp"
#include "Information_Model/mocks/DeviceBuilderInterface_MOCK.hpp"

#include <chrono>
#include <iostream>
#include <thread>

using namespace std;
using namespace HaSLL;
using namespace Information_Model::testing;
using namespace Technology_Adapter;
using namespace Technology_Adapter::testing;

// NOLINTNEXTLINE(readability-identifier-naming)
struct Example_TechnologyAdapter : public TechnologyAdapterInterface {
  explicit Example_TechnologyAdapter(const string& name)
      : TechnologyAdapterInterface(name) {
    // simulate that interfaces where set
    setInterfaces([]() { return std::make_unique<DeviceBuilderMock>(); },
        Nonempty::make_shared<ModelRepositoryMock>());
  }

  void interfaceSet() final {
    cout << "Interfaces will only be set after constructor, but before start "
            "call"
         << endl;
  }

  void start() final {
    logger->trace("This is how you decorate the start call");
    TechnologyAdapterInterface::start();
  }
};

int main() {
  int status = EXIT_SUCCESS;
  try {
    LoggerManager::initialise(makeDefaultRepository());
    {
      auto example_technology_adapter =
          make_shared<Example_TechnologyAdapter>("Example");

      example_technology_adapter->start();

      this_thread::sleep_for(10ms);

      example_technology_adapter->stop();
    }
    cout << "Mock test successful." << endl;
  } catch (const exception& ex) {
    cerr << "An unhandled exception occurred while running mock test. "
            "Exception: "
         << ex.what() << endl;
    cerr << "Mock test failed." << endl;
    status = EXIT_FAILURE;
  }
  LoggerManager::terminate();
  exit(status);
}
