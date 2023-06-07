#ifndef __TECHNOLOGY_ADAPTER_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_INTERFACE_HPP

#include "HaSLL/LoggerManager.hpp"
#include "Information_Model/DeviceBuilderInterface.hpp"

#include "ModelRegistryInterface.hpp"
#include "TechnologyAdapter.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_set>

namespace Technology_Adapter {

/**
 * @brief ModelRegistryInterface wrapper, that enables TechnologyAdapter
 * implementations to keep track of their register devices
 *
 */
struct TechnologyAdapterModelRegistry {
  TechnologyAdapterModelRegistry(ModelRegistryInterfacePtr registry)
      : registry_(registry) {}

  bool registerDevice(Information_Model::NonemptyDevicePtr device) {
    auto device_id = device->getElementId();
    auto device_id_hash = std::hash<std::string>{}(device_id);
    if (registered_devices_.insert(device_id_hash).second) {
      return registry_->registerDevice(device);
    } else {
      return false;
    }
  }

  bool deregisterDevice(const std::string& device_id) {
    auto device_id_hash = std::hash<std::string>{}(device_id);
    if (registry_->deregisterDevice(device_id_hash)) {
      return registered_devices_.erase(device_id_hash) > 0 ? true : false;
    } else {
      return false;
    }
  }

  void deregisterAll() {
    for (auto device_id_hash : registered_devices_) {
      registry_->deregisterDevice(device_id_hash);
    }
    registered_devices_.clear();
  }

private:
  ModelRegistryInterfacePtr registry_;
  std::unordered_set<size_t> registered_devices_;
};

using DeviceBuilderPtr =
    std::shared_ptr<Information_Model::DeviceBuilderInterface>;
using TechnologyAdapterModelRegistryPtr =
    std::shared_ptr<TechnologyAdapterModelRegistry>;

/**
 * @brief TechnologyAdapter is used by Technology Manager to start various data
 * producing technologies as their own separate threads. TechnologyAdapter
 * instances come with in built logging mechanism to unify data logging
 *
 * This thread can stop itself by calling TechnologyAdapter::stop(), or receive
 * a call to this method from the Technology Manager.
 *
 * Implementations of this class should be implemented with a mindset that the
 * process can receive a stop command at any point during the objects lifetime.
 *
 */
struct TechnologyAdapter {
  TechnologyAdapter(const std::string& name)
      : adapter_name_(name),
        adapter_logger_(HaSLI::LoggerManager::registerLogger(adapter_name_)) {
    adapter_logger_->log(HaSLI::SeverityLevel::TRACE,
        "TechnologyAdapter::TechnologyAdapter({})", adapter_name_);
  }

  virtual ~TechnologyAdapter() {
    if (registry_interface_) {
      registry_interface_->deregisterAll();
    }
  }

  HaSLI::LoggerPtr getLogger() { return adapter_logger_; }

  void setInterfaces(
      DeviceBuilderPtr builder, ModelRegistryInterfacePtr registry) {
    adapter_logger_->log(
        HaSLI::SeverityLevel::TRACE, "TechnologyAdapter::setInterfaces()");
    builder_interface_ = builder;
    registry_interface_ =
        std::make_shared<TechnologyAdapterModelRegistry>(registry);
    interfaceSet();
  }

  /**
   * @brief Returns a shared_ptr to device builder interface which is used to
   * construct new Device instances. If the interface was not set returns an
   * empty ptr
   *
   * @return DeviceBuilderPtr
   */
  DeviceBuilderPtr getDeviceBuilder() { return builder_interface_; }

  /**
   * @brief Returns a shared_ptr to model registry interface which is used to
   * register/deregister Device instances. If the interface was not set returns
   * an empty ptr
   *
   * @return ModelRegistryPtr
   */
  TechnologyAdapterModelRegistryPtr getModelRegistry() {
    return registry_interface_;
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
      std::string error_msg =
          "Device builder interface is not set for " + adapter_name_;
      throw std::runtime_error(std::move(error_msg));
    }
    if (!registry_interface_) {
      std::string error_msg =
          "Model registry interface is not set for " + adapter_name_;
      throw std::runtime_error(std::move(error_msg));
    }
    adapter_logger_->log(HaSLI::SeverityLevel::INFO, "Started!");
  }

  /**
   * @brief Blocking stop method. Blocks until the thread is finished working.
   *
   * Implementations must use Decorator pattern for this method.
   * Implementations should call a join on the thread in the override of this
   * method.
   *
   */
  virtual void stop() {
    adapter_logger_->log(
        HaSLI::SeverityLevel::INFO, "Received a stop command!");
  }

  const std::string adapter_name_;

private:
  HaSLI::LoggerPtr adapter_logger_;
  DeviceBuilderPtr builder_interface_;
  TechnologyAdapterModelRegistryPtr registry_interface_;
  std::unordered_set<size_t> registered_devices_;
};

using TechnologyAdapterPtr = std::shared_ptr<TechnologyAdapter>;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP