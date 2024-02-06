#ifndef __TECHNOLOGY_ADAPTER_DEVICER_REGISTRY_HPP
#define __TECHNOLOGY_ADAPTER_DEVICER_REGISTRY_HPP

#include "ModelRepositoryInterface.hpp"

#include <memory>
#include <string>
#include <unordered_set>

namespace Technology_Adapter {
using namespace Information_Model;

/**
 * @brief DeviceRegistry wrapper enables TechnologyAdapter implementations to
 * keep track of Device abstractions they add to the Information Model
 * Repository
 *
 */
struct DeviceRegistry {
  DeviceRegistry(const NonemptyModelRepositoryInterfacePtr& repository)
      : repository_(repository) {}

  bool registrate(const NonemptyDevicePtr& device) {
    auto added = repository_->add(device);
    if (added) {
      auto device_id = device->getElementId();
      return registered_devices_.insert(device_id).second;
    }
    return added;
  }

  bool deregistrate(const std::string& device_id) {
    auto removed = repository_->remove(device_id);
    removed =
        removed && (registered_devices_.erase(device_id) > 0 ? true : false);
    return removed;
  }

  void deregistrateAll() {
    for (auto device_id : registered_devices_) {
      repository_->remove(device_id);
    }
    registered_devices_.clear();
  }

private:
  NonemptyModelRepositoryInterfacePtr repository_;
  std::unordered_set<std::string> registered_devices_;
};

using DeviceRegistryPtr = std::shared_ptr<DeviceRegistry>;
using NonemptyDeviceRegistryPtr =
    NonemptyPointer::NonemptyPtr<DeviceRegistryPtr>;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_DEVICER_REGISTRY_HPP