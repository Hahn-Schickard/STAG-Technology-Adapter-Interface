#ifndef __TECHNOLOGY_ADAPTER_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_INTERFACE_HPP

#include "HaSLL/LoggerManager.hpp"
#include "Information_Model/DeviceBuilderInterface.hpp"

#include "ModelRegistryInterface.hpp"
#include "TechnologyAdapter.hpp"

#include <memory>
#include <stdexcept>

namespace Technology_Adapter {

using DeviceBuilderPtr =
    std::shared_ptr<Information_Model::DeviceBuilderInterface>;
using ModelRegistryPtr = std::shared_ptr<ModelRegistryInterface>;

/**
 * @brief TechnologyAdapter is a sensor/actor communication abstraction
 *
 * This interface provides access to the Information Model Builder and
 * Information Model Registry as well as a common logging mechanism
 */
struct TechnologyAdapter {
  TechnologyAdapter(const std::string& name)
      : adapter_name_(name),
        adapter_logger_(HaSLI::LoggerManager::registerLogger(adapter_name_)) {
    adapter_logger_->log(HaSLI::SeverityLevel::TRACE,
        "TechnologyAdapter::TechnologyAdapter({})", adapter_name_);
  }

  virtual ~TechnologyAdapter() = default;

  HaSLI::LoggerPtr getLogger() { return adapter_logger_; }

  /**
   * @brief Sets the DeviceBuilderPtr and ModelRegistryPtr interfaces
   *
   * Used in Information Model Manager project by Technology Manager
   * implementation
   *
   * @param builder
   * @param registry
   */
  void setInterfaces(DeviceBuilderPtr builder, ModelRegistryPtr registry) {
    adapter_logger_->log(
        HaSLI::SeverityLevel::TRACE, "TechnologyAdapter::setInterfaces()");
    builder_interface_ = builder;
    registry_interface_ = registry;
    interfaceSet();
  }

  /**
   * @brief Returns a shared_ptr to device builder interface which is used to
   * construct new Device instances
   *
   * If the interface was not set returns an empty ptr
   *
   * @return DeviceBuilderPtr
   */
  DeviceBuilderPtr getDeviceBuilder() { return builder_interface_; }

  /**
   * @brief Returns a shared_ptr to model registry interface which is used to
   * register/deregister Device instances
   *
   * If the interface was not set returns an empty ptr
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
   * guaranteed
   */
  virtual void interfaceSet() {}

  /**
   * @brief Non-blocking start method, starts Technology Adapter implementation
   * communication operations
   *
   * @attention
   * Implementations MUST use Decorator pattern for this method, if custom
   * start/stop functionality is required
   *
   * @note
   * Implementations MUST start their communication operations in a thread or an
   * async task in the override of this method if active communication
   * operations, such as listening to sockets, active polling or other time
   * intensive operations are used
   *
   * @throws std::runtime_error - if building interface was not
   * set before this method was called
   * @throws std::runtime_error - if registry interface was not
   * set before this method was called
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
   * @brief Blocking stop method, stops Technology Adapter implementation
   * communication operations. Blocks until communication operations are
   * finished
   *
   * @attention
   * Implementations MUST use Decorator pattern for this method, if custom
   * start/stop functionality is required
   *
   * @note
   * Implementations SHOULD join the thread or wait for the result of the async
   * task in the override of this method if active communication operations are
   * used. @see start() for more information
   */
  virtual void stop() {
    adapter_logger_->log(
        HaSLI::SeverityLevel::INFO, "Received a stop command!");
  }

  const std::string adapter_name_;

private:
  HaSLI::LoggerPtr adapter_logger_;
  DeviceBuilderPtr builder_interface_;
  ModelRegistryPtr registry_interface_;
};

using TechnologyAdapterPtr = std::shared_ptr<TechnologyAdapter>;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP