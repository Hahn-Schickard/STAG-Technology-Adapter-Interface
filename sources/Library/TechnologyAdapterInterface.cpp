#include "TechnologyAdapterInterface.hpp"

namespace Technology_Adapter {
using namespace std;

TechnologyAdapterInterface::TechnologyAdapterInterface(const string& name)
    : name_(name), logger(HaSLL::LoggerManager::registerLogger(name_)) {
  logger->trace(
      "TechnologyAdapterInterface::TechnologyAdapterInterface({})", name_);
}

TechnologyAdapterInterface::~TechnologyAdapterInterface() {
  try {
    if (registry_) {
      registry_->deregistrateAll();
    }
  } catch (const exception& ex) {
    logger->try_log(HaSLL::SeverityLevel::Critical,
        "{} Technology Adapter caught an exception during "
        "adapter destruction: {}",
        name_, ex.what());
  }
}

void TechnologyAdapterInterface::setInterfaces(
    const DeviceBuilderFactory& factory, const ModelRepositoryPtr& repository) {
  logger->trace("Technology Adapter {} setInterfaces() method called", name_);
  if (!factory) {
    throw invalid_argument("Device Builder Factory can not be empty");
  }
  if (!repository) {
    throw invalid_argument("Model Repository can not be empty");
  }
  factory_ = factory;
  registry_ = make_shared<DeviceRegistry>(repository);
  interfaceSet();
}

Information_Model::DeviceBuilderPtr
TechnologyAdapterInterface::getDeviceBuilder() const {
  if (!factory_) {
    throw DeviceBuilderFactoryNotSet(name_);
  }
  return factory_();
}

DeviceRegistryPtr TechnologyAdapterInterface::getDeviceRegistry() const {
  if (!registry_) {
    throw ModelRepositoryNotSet(name_);
  }
  return registry_;
}

string TechnologyAdapterInterface::name() const { return name_; }

void TechnologyAdapterInterface::start() {
  if (!factory_) {
    throw DeviceBuilderFactoryNotSet(name_);
  }
  if (!registry_) {
    throw ModelRepositoryNotSet(name_);
  }
  logger->info("{} Technology Adapter started", name_);
}

void TechnologyAdapterInterface::stop() {
  logger->info("{} Technology Adapter stopped", name_);
}

} // namespace Technology_Adapter
