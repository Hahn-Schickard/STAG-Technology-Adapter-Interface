#include "TechnologyManagerInterface.hpp"

using namespace std;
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
  auto mock = TechnologyManager();
  mock.registerTechnologyAdapter(shared_ptr<TechnologyAdapter>());
  exit(EXIT_SUCCESS);
}
