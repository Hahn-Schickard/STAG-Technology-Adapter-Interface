#include "TechnologyManagerInterface.hpp"
#include "mocks/ModelRegistryInterface_MOCK.hpp"

#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"
#include "Information_Model/mocks/DeviceBuilderInterface_MOCK.hpp"

#include <chrono>
#include <iostream>

using namespace std;
using namespace HaSLL;
using namespace Information_Model::testing;
using namespace Technology_Adapter;
using namespace Technology_Adapter::testing;

// NOLINTNEXTLINE(readability-identifier-naming)
struct Example_TechnologyManager : public TechnologyManagerInterface {
  bool registerTechnologyAdapter(TechnologyAdapterPtr adapter) override {
    cout << "Registered " << adapter->adapter_name_ << " Technology Adapter"
         << endl;
    return true;
  }

  bool deregisterTechnologyAdapter(TechnologyAdapterPtr adapter) override {
    cout << "Removed " << adapter->adapter_name_ << " Technology Adapter"
         << endl;
    return true;
  }
};

// NOLINTNEXTLINE(readability-identifier-naming)
struct Example_TechnologyAdapter : public TechnologyAdapter {
  Example_TechnologyAdapter(const string& name) : TechnologyAdapter(name) {}

  void interfaceSet() final {
    // simulate that interfaces where set
    setInterfaces(make_shared<DeviceBuilderInterfaceMock>(),
        make_shared<ModelRegistryMock>());
    cout << "Interfaces will only be set after constructor, but before start "
            "call"
         << endl;
  }

  void start() final {
    adapter_logger_->trace("This is how you decorate the start call");
    TechnologyAdapter::start();
  }
};

int main() {
  try {
    auto repo = make_shared<SPD_LoggerRepository>();
    LoggerManager::initialise(repo);

    auto fake_technology_manager = Example_TechnologyManager();
    {
      auto example_technology_adapter =
          make_shared<Example_TechnologyAdapter>("Example");
      fake_technology_manager.registerTechnologyAdapter(
          example_technology_adapter);

      example_technology_adapter->interfaceSet();
      example_technology_adapter->start();

      this_thread::sleep_for(10ms);

      example_technology_adapter->stop();
      fake_technology_manager.deregisterTechnologyAdapter(
          example_technology_adapter);
    }
    cout << "Mock test successful." << endl;
    exit(EXIT_SUCCESS);
  } catch (const exception& ex) {
    cerr << "An unhandled exception occurred while running mock test. "
            "Exception: "
         << ex.what() << endl;
    cerr << "Mock test failed." << endl;
    exit(EXIT_FAILURE);
  }
}
