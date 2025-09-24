#include "TechnologyAdapter.hpp"

namespace Technology_Adapter {
using namespace std;
using namespace HaSLL;
using namespace Information_Model;

TechnologyAdapter::TechnologyAdapter(const string& name)
    : name_(name), logger(LoggerManager::registerLogger(name_)) {
  logger->trace("TechnologyAdapter::TechnologyAdapter({})", name_);
}

TechnologyAdapter::~TechnologyAdapter() {
  try {
    if (registry_) {
      registry_->deregistrateAll();
    }
  } catch (const exception& ex) {
    logger->try_log(SeverityLevel::Critical,
        "{} Technology Adapter caught an exception during "
        "adapter destruction: {}",
        name_, ex.what());
  }
}

void TechnologyAdapter::setInterfaces(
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

DeviceBuilderPtr TechnologyAdapter::getBuilder() const {
  if (!factory_) {
    throw DeviceBuilderFactoryNotSet(name_);
  }
  return factory_();
}

DeviceRegistryPtr TechnologyAdapter::getRegistry() const {
  if (!registry_) {
    throw ModelRepositoryNotSet(name_);
  }
  return registry_;
}

string TechnologyAdapter::name() const { return name_; }

void TechnologyAdapter::start() {
  if (!factory_) {
    throw DeviceBuilderFactoryNotSet(name_);
  }
  if (!registry_) {
    throw ModelRepositoryNotSet(name_);
  }
  logger->info("{} Technology Adapter started", name_);
}

void TechnologyAdapter::stop() {
  logger->info("{} Technology Adapter stopped", name_);
}

} // namespace Technology_Adapter
