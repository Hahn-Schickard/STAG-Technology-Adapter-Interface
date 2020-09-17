#include "TechnologyManagerInterface.hpp"

#include <iostream>

using namespace std;
using namespace Technology_Adapter;
using namespace Information_Access_Manager;

class TechnologyManager : public TechnologyManagerInterface {
public:
  bool registerTechnologyAdapter(
      shared_ptr<Technology_Adapter::TechnologyAdapter> adapter) override {
    return true;
  }

  bool deregisterTechnologyAdapter(
      shared_ptr<Technology_Adapter::TechnologyAdapter> adapter) override {
    return true;
  }
};

int main() {
  auto mock = TechnologyManager();
  mock.registerTechnologyAdapter(shared_ptr<TechnologyAdapter>());
  exit(EXIT_SUCCESS);
}
