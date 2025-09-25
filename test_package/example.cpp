#include <HaSLL/LoggerManager.hpp>
#include <Technology_Adapter_Interface/ResponseRepository.hpp>
#include <Technology_Adapter_Interface/TechnologyAdapter.hpp>

#include <iostream>

using namespace std;

int main() {
  Technology_Adapter::TechnologyAdapterPtr technology_adapter;
  Technology_Adapter::DeviceRegistryPtr registry;
  Information_Model::DeviceBuilderPtr builder;
  auto promised_mt = Technology_Adapter::makeResponseRepository(true);
  auto promised_st = Technology_Adapter::makeResponseRepository(false);
  HaSLL::LoggerPtr logger;

  cout << "Integration Test successful" << endl;

  return 0;
}
