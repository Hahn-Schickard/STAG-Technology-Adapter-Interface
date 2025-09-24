#include "DeviceRegistry.hpp"

namespace Technology_Adapter {
using namespace std;

DeviceRegistry::DeviceRegistry(const ModelRepositoryPtr& repository)
    : repository_(repository) {}

bool DeviceRegistry::registrate(const Information_Model::DevicePtr& device) {
  auto added = repository_->add(device);
  if (added) {
    auto device_id = device->id();
    return registered_devices_.insert(device_id).second;
  }
  return added;
}

bool DeviceRegistry::deregistrate(const string& device_id) {
  auto removed = repository_->remove(device_id);
  removed = removed && (registered_devices_.erase(device_id) > 0);
  return removed;
}

void DeviceRegistry::deregistrateAll() {
  for (const auto& device_id : registered_devices_) {
    repository_->remove(device_id);
  }
  registered_devices_.clear();
}

size_t DeviceRegistry::size() const { return registered_devices_.size(); }
} // namespace Technology_Adapter