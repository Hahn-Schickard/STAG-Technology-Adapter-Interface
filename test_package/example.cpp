#include <HaSLL/LoggerManager.hpp>
#include <Technology_Adapter_Interface/TechnologyAdapterInterface.hpp>

#include <iostream>

using namespace std;

int main() {
  Technology_Adapter::TAI_Ptr tai;
  Technology_Adapter::DeviceRegistryPtr registry;
  Information_Model::DeviceBuilderPtr builder;
  HaSLL::LoggerPtr logger;

  cout << "Integration Test successful" << endl;

  return 0;
}
