#ifndef __TECHNOLOGY_ADAPTER_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_INTERFACE_HPP

#include "HaSLL/LoggerManager.hpp"
#include "Information_Model/DeviceBuilderInterface.hpp"

#include "ModelRepositoryInterface.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_set>

namespace Technology_Adapter {

/**
 * @brief ModelRegistry wrapper enables TechnologyAdapter implementations to
 * keep track of Device abstractions they add to the Information Model
 * Repository
 *
 */
struct DeviceRegistry {
  DeviceRegistry(NonemptyModelRepositoryInterfacePtr repository)
      : repository_(repository) {}

  bool registerDevice(Information_Model::NonemptyDevicePtr device) {
    auto device_id = device->getElementId();
    auto added = registered_devices_.insert(device_id).second;
    if (added) {
      return repository_->add(device);
    }
    return added;
  }

  bool deregisterDevice(const std::string& device_id) {
    auto removed = repository_->remove(device_id);
    removed =
        removed && (registered_devices_.erase(device_id) > 0 ? true : false);
    return removed;
  }

  void deregisterAll() {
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

/**
 * @brief TechnologyAdapter is a sensor/actor communication abstraction
 *
 * This interface provides access to the Information Model Builder and
 * Information Model Registry from Information Model Manager Project as well as
 * a common logging mechanism
 */
struct TechnologyAdapterInterface {
  using NonemptyDeviceBuilderInterfacePtr = NonemptyPointer::NonemptyPtr<
      Information_Model::DeviceBuilderInterfacePtr>;
  using NonemptyDeviceRegistryPtr =
      NonemptyPointer::NonemptyPtr<DeviceRegistryPtr>;

  TechnologyAdapterInterface(const std::string& adapter_name)
      : name(adapter_name),
        logger_(HaSLI::LoggerManager::registerLogger(name)) {
    logger_->trace(
        "TechnologyAdapterInterface::TechnologyAdapterInterface({})", name);
  }

  virtual ~TechnologyAdapterInterface() {
    if (registry_) {
      registry_->deregisterAll();
    }
  }

  HaSLI::LoggerPtr getLogger() { return logger_; }

  void setInterfaces(NonemptyDeviceBuilderInterfacePtr builder,
      NonemptyModelRepositoryInterfacePtr repository) {
    logger_->trace("Technology Adapter {} setInterfaces() method called", name);
    builder_interface_ = builder.base();
    registry_ = std::make_shared<DeviceRegistry>(repository);
    interfaceSet();
  }

  /**
   * @brief Returns a shared_ptr to device builder interface which is used to
   * construct new Device instances. If the interface was not set returns an
   * empty ptr
   *
   * @return DeviceBuilderInterfacePtr
   */
  NonemptyDeviceBuilderInterfacePtr getDeviceBuilder() {
    return NonemptyDeviceBuilderInterfacePtr(builder_interface_);
  }

  /**
   * @brief Returns a shared_ptr to model registry interface which is used to
   * register/deregister Device instances. If the interface was not set returns
   * an empty ptr
   *
   * @return ModelRegistryInterfacePtr
   */
  NonemptyDeviceRegistryPtr getDeviceRegistry() {
    return NonemptyDeviceRegistryPtr(registry_);
  }

  /**
   * @brief This method is called once a valid Building and Registration
   * Interface was set
   *
   * It is used to inform the implementers of this class,
   * instead of implementers having to rely on getDeviceBuilder() and
   * getModelRegistry() method calls to return valid interface implementations
   *
   * If this capability is not required, you MAY leave this method with it's
   * default implementation
   *
   * @attention
   * This method is ONLY called once a Technology Adapter implementation is
   * registered by Information Model Manager. Adapter registration WILL happen
   * ONLY after Technology Adapter implementation constructor call is finished,
   * but before it is started. There is no guarantee that
   * DeviceBuilderInterfacePtr and ModelRegistryInterfacePtr will have valid
   * values before an Adapter implementation is started, even is it is
   * constructed. Only after this method is called it is guaranteed.
   */
  virtual void interfaceSet() {}

  /**
   * @brief Non-blocking start method, throws std::runtime_error if building and
   * registration interface was not set before this method was called
   *
   * Implementations must use Decorator pattern for this method.
   * Implementations should start a thread in the override of this method.
   *
   */
  virtual void start() {
    if (!builder_interface_) {
      std::string error_msg = "Device builder interface is not set for " + name;
      throw std::runtime_error(std::move(error_msg));
    }
    if (!registry_) {
      std::string error_msg = "Model registry interface is not set for " + name;
      throw std::runtime_error(std::move(error_msg));
    }
    logger_->info("{} Technology Adapter started", name);
  }

  /**
   * @brief Blocking stop method. Blocks until the thread is finished working.
   *
   * Implementations must use Decorator pattern for this method.
   * Implementations should call a join on the thread in the override of this
   * method.
   *
   */
  virtual void stop() { logger_->info("{} Technology Adapter stopped", name); }

  const std::string name; // NOLINT(readability-identifier-naming)

protected:
  HaSLI::LoggerPtr logger_;

private:
  Information_Model::DeviceBuilderInterfacePtr builder_interface_;
  DeviceRegistryPtr registry_;
};

using TAI = TechnologyAdapterInterface;
using TechnologyAdapterInterfacePtr = std::shared_ptr<TAI>;
using TAI_Ptr = TechnologyAdapterInterfacePtr;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP