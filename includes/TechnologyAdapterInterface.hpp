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
  DeviceRegistry(ModelRepositoryInterfacePtr repository)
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
  ModelRepositoryInterfacePtr repository_;
  std::unordered_set<std::string> registered_devices_;
};

using DeviceBuilderInterfacePtr =
    std::shared_ptr<Information_Model::DeviceBuilderInterface>;
using ModelRegistryPtr = std::shared_ptr<DeviceRegistry>;

/**
 * @brief TechnologyAdapterInterface is used by Technology Manager to start
 * various data producing technologies as their own separate threads.
 * TechnologyAdapterInterface instances come with in built logging mechanism to
 * unify data logging
 *
 * This thread can stop itself by calling TechnologyAdapterInterface::stop(), or
 * receive a call to this method from the Technology Manager.
 *
 * Implementations of this class should be implemented with a mindset that the
 * process can receive a stop command at any point during the objects lifetime.
 *
 */
struct TechnologyAdapterInterface {
  TechnologyAdapterInterface(const std::string& adapter_name)
      : name(adapter_name),
        logger_(HaSLI::LoggerManager::registerLogger(name)) {
    logger_->trace(
        "TechnologyAdapterInterface::TechnologyAdapterInterface({})", name);
  }

  virtual ~TechnologyAdapterInterface() {
    if (registry_interface_) {
      registry_interface_->deregisterAll();
    }
  }

  HaSLI::LoggerPtr getLogger() { return logger_; }

  void setInterfaces(DeviceBuilderInterfacePtr builder,
      ModelRepositoryInterfacePtr repository) {
    logger_->trace("Technology Adapter {} setInterfaces() method called", name);
    builder_interface_ = builder;
    registry_interface_ = std::make_shared<DeviceRegistry>(repository);
    interfaceSet();
  }

  /**
   * @brief Returns a shared_ptr to device builder interface which is used to
   * construct new Device instances. If the interface was not set returns an
   * empty ptr
   *
   * @return DeviceBuilderInterfacePtr
   */
  DeviceBuilderInterfacePtr getDeviceBuilder() { return builder_interface_; }

  /**
   * @brief Returns a shared_ptr to model registry interface which is used to
   * register/deregister Device instances. If the interface was not set returns
   * an empty ptr
   *
   * @return ModelRegistryPtr
   */
  ModelRegistryPtr getModelRegistry() { return registry_interface_; }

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
   * but before it is started. There is no guarantee that DeviceBuilderPtr and
   * ModelRegistryPtr will have valid values before an Adapter implementation is
   * started, even is it is constructed. Only after this method is called it is
   * guaranteed.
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
    if (!registry_interface_) {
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
  DeviceBuilderInterfacePtr builder_interface_;
  ModelRegistryPtr registry_interface_;
  std::unordered_set<size_t> registered_devices_;
};

using TAI = TechnologyAdapterInterface;
using TechnologyAdapterInterfacePtr = std::shared_ptr<TAI>;
using TAI_Ptr = TechnologyAdapterInterfacePtr;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP