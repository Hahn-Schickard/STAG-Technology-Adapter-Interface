#ifndef __TECHNOLOGY_ADAPTER_DEVICER_REGISTRY_HPP
#define __TECHNOLOGY_ADAPTER_DEVICER_REGISTRY_HPP

#include "ModelRepository.hpp"

#include <memory>
#include <string>
#include <unordered_set>

namespace Technology_Adapter {
/**
 * @brief DeviceRegistry wrapper enables TechnologyAdapter implementations to
 * keep track of Device abstractions they add to the Information Model
 * Repository
 *
 */
struct DeviceRegistry {
  explicit DeviceRegistry(const ModelRepositoryPtr& repository);

  bool registrate(const Information_Model::DevicePtr& device);

  bool deregistrate(const std::string& device_id);

  void deregistrateAll();

  size_t size() const;

private:
  ModelRepositoryPtr repository_;
  std::unordered_set<std::string> registered_devices_;
};

using DeviceRegistryPtr = std::shared_ptr<DeviceRegistry>;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_DEVICER_REGISTRY_HPP