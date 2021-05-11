#include "TechnologyManagerInterface.hpp"

#include <iostream>

using namespace std;
using namespace Technology_Adapter;

class TechnologyManager : public TechnologyManagerInterface {
public:
  bool registerTechnologyAdapter(TechnologyAdapterPtr adapter) override {
    cout << "Registered a new adapter!" << endl;
    return true;
  }

  bool deregisterTechnologyAdapter(TechnologyAdapterPtr adapter) override {
    cout << "Removed a given adapter!" << endl;
    return true;
  }
};

int main() {
  auto fake = TechnologyManager();
  fake.registerTechnologyAdapter(shared_ptr<TechnologyAdapter>());
  exit(EXIT_SUCCESS);
}
