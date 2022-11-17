#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"
#include "Technology_Adapter_Interface/TechnologyManagerInterface.hpp"

#include <exception>
#include <iostream>

using namespace std;
using namespace HaSLL;
using namespace Technology_Adapter;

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

int main() {
  try {
    auto repo = make_shared<SPD_LoggerRepository>();
    LoggerManager::initialise(repo);

    auto mock = TechnologyManager();
    mock.registerTechnologyAdapter(shared_ptr<TechnologyAdapter>());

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
