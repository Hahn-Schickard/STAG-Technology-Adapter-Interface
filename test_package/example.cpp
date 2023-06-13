#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"
#include "Information_Model/mocks/DeviceBuilderInterface_MOCK.hpp"
#include "Technology_Adapter_Interface/TechnologyManagerInterface.hpp"
#include "Technology_Adapter_Interface/mocks/ModelRepositoryInterface_MOCK.hpp"

#include <chrono>
#include <exception>
#include <iostream>
#include <string>

using namespace std;
using namespace HaSLL;
using namespace Information_Model::testing;
using namespace Technology_Adapter;
using namespace Technology_Adapter::testing;

class TechnologyManager : public TechnologyManagerInterface {
public:
  bool registerTechnologyAdapter(TechnologyAdapterPtr /* adapter */) override {
    return true;
  }

  bool deregisterTechnologyAdapter(
      TechnologyAdapterPtr /* adapter */) override {
    return true;
  }
};

struct Example_TechnologyAdapter : public TechnologyAdapter {
  Example_TechnologyAdapter(const string& name) : TechnologyAdapter(name) {}

  void interfaceSet() final {
    setInterfaces(make_shared<DeviceBuilderInterfaceMock>(),
        make_shared<ModelRepositoryMock>());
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
      this_thread::sleep_for(1ms);
      example_technology_adapter->stop();

      fake_technology_manager.deregisterTechnologyAdapter(
          example_technology_adapter);
    }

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
