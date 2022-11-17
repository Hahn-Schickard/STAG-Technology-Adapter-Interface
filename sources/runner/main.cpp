#include "TechnologyManagerInterface.hpp"

#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"

#include <iostream>

using namespace std;
using namespace HaSLL;
using namespace Technology_Adapter;

class TechnologyManager : public TechnologyManagerInterface {
public:
  bool registerTechnologyAdapter(TechnologyAdapterPtr /* adapter */) override {
    cout << "Registered a new adapter!" << endl;
    return true;
  }

  bool deregisterTechnologyAdapter(
      TechnologyAdapterPtr /* adapter */) override {
    cout << "Removed a given adapter!" << endl;
    return true;
  }
};

int main() {
  try {
    auto repo = make_shared<SPD_LoggerRepository>();
    LoggerManager::initialise(repo);

    auto mock = TechnologyManager();
    mock.registerTechnologyAdapter(shared_ptr<TechnologyAdapter>());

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
