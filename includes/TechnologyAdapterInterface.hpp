#ifndef __TECHNOLOGY_ADAPTER_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_INTERFACE_HPP

#include "HaSLL/LoggerManager.hpp"
#include "Information_Model/DeviceBuilderInterface.hpp"

#include "ModelRepositoryInterface.hpp"

#include <functional>
#include <memory>
#include <stdexcept>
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
  DeviceRegistry(NonemptyModelRepositoryInterfacePtr repository)
      : repository_(repository) {}

  bool registrate(Information_Model::NonemptyDevicePtr device) {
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

/**
 * @brief TechnologyAdapter is a sensor/actor communication abstraction
 *
 * This interface provides access to the Information Model Builder and
 * Information Model Registry from Information Model Manager Project as well as
 * a common logging mechanism
 *
 * @attention
 * Implementers **MUST** be familiar with @ref ImplementationGuidelines and @ref
 * AdapterLifetime
 */
struct TechnologyAdapterInterface {
  using UniqueDeviceBuilderInterfacePtr =
      std::unique_ptr<Information_Model::DeviceBuilderInterface>;
  using DeviceBuilderFactory =
      std::function<UniqueDeviceBuilderInterfacePtr(void)>;

  TechnologyAdapterInterface(const std::string& adapter_name)
      : name(adapter_name), logger(HaSLI::LoggerManager::registerLogger(name)) {
    logger->trace(
        "TechnologyAdapterInterface::TechnologyAdapterInterface({})", name);
  }

  virtual ~TechnologyAdapterInterface() {
    if (registry_) {
      registry_->deregistrateAll();
    }
  }

  void setInterfaces(DeviceBuilderFactory factory,
      NonemptyModelRepositoryInterfacePtr repository) {
    logger->trace("Technology Adapter {} setInterfaces() method called", name);
    if (factory) {
      factory_ = factory;
    } else {
      throw std::invalid_argument("Device Builder Factory can not be empty");
    }
    registry_ = std::make_shared<DeviceRegistry>(repository);
    interfaceSet();
  }

  /**
   * @brief Returns a pointer to a device builder which is used to
   * construct new Device instances.
   *
   * @pre `setInterface` has been called
   *
   * @return NonemptyDeviceBuilderInterfacePtr
   */
  Information_Model::NonemptyDeviceBuilderInterfacePtr getDeviceBuilder() {
    if (factory_) {
      return Information_Model::NonemptyDeviceBuilderInterfacePtr(factory_());
    } else {
      std::string error_msg = "Could not get Device Builder, because Device "
                              "Builder Factory is not set for " +
          name;
      throw std::runtime_error(std::move(error_msg));
    }
  }

  /**
   * @brief Returns a pointer to model registry interface which is used to
   * register/deregister Device instances.
   *
   * @pre `setInterface` has been called
   *
   * @return NonemptyDeviceRegistryPtr
   */
  NonemptyDeviceRegistryPtr getDeviceRegistry() {
    return NonemptyDeviceRegistryPtr(registry_);
  }

  /**
   * @brief Used to inform implementation that DeviceBuilder and DeviceRegistry
   * interfaces are set
   *
   * If this capability is not required, you MAY leave this method as is
   *
   * @attention
   * This method is only called after construction is finished. For more
   * information, please see @ref InterfaceInstantiation
   */
  virtual void interfaceSet() {}

  /**
   * @brief Non-blocking start method, throws std::runtime_error if building and
   * registration interface was not set before this method was called
   *
   * If overriden, implementations MUST call the base method first.
   * Implementations should start a thread in the override of this method.
   */
  virtual void start() {
    if (!factory_) {
      std::string error_msg = "Device Builder Factory is not set for " + name;
      throw std::runtime_error(std::move(error_msg));
    }
    if (!registry_) {
      std::string error_msg = "Model Registry interface is not set for " + name;
      throw std::runtime_error(std::move(error_msg));
    }
    logger->info("{} Technology Adapter started", name);
  }

  /**
   * @brief Blocking stop method. Blocks until the thread is finished working.
   *
   * If overriden, implementations SHOULD call the base method.
   * Implementations SHOULD join the thread in the override of this method.
   */
  virtual void stop() { logger->info("{} Technology Adapter stopped", name); }

  const std::string name; // NOLINT(readability-identifier-naming)
  const HaSLI::LoggerPtr logger; // NOLINT(readability-identifier-naming)

private:
  DeviceBuilderFactory factory_;
  DeviceRegistryPtr registry_;
};

using TAI = TechnologyAdapterInterface;
using TechnologyAdapterInterfacePtr = std::shared_ptr<TAI>;
using TAI_Ptr = TechnologyAdapterInterfacePtr;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP
