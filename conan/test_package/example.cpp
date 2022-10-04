#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"
#include "Technology_Adapter_Interface/TechnologyManagerInterface.hpp"

using namespace std;
using namespace HaSLL;
using namespace Technology_Adapter;

class TechnologyManager : public TechnologyManagerInterface {
public:
  bool registerTechnologyAdapter(TechnologyAdapterPtr adapter) override {
    return true;
  }

  bool deregisterTechnologyAdapter(TechnologyAdapterPtr adapter) override {
    return true;
  }
};

int main() {
  auto repo = make_shared<SPD_LoggerRepository>();
  LoggerManager::initialise(repo);

  auto mock = TechnologyManager();
  mock.registerTechnologyAdapter(shared_ptr<TechnologyAdapter>());
  exit(EXIT_SUCCESS);
}
