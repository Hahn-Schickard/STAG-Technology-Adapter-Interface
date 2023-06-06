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
class TechnologyAdapter {
  std::string adapter_name_;
  DeviceBuilderPtr builder_interface_;
  ModelRegistryPtr registry_interface_;
  HaSLI::LoggerPtr adapter_logger_;

public:
  TechnologyAdapter(const std::string& name)
      : adapter_name_(name), builder_interface_(DeviceBuilderPtr()),
        registry_interface_(ModelRegistryPtr()),
        adapter_logger_(HaSLI::LoggerManager::registerLogger(adapter_name_)) {
    adapter_logger_->log(HaSLI::SeverityLevel::TRACE,
        "TechnologyAdapter::TechnologyAdapter({})", adapter_name_);
  }

  virtual ~TechnologyAdapter() = default;

  const std::string getAdapterName() const { return adapter_name_; }

  HaSLI::LoggerPtr getLogger() { return adapter_logger_; }

  void setInterfaces(DeviceBuilderPtr builder, ModelRegistryPtr registry) {
    adapter_logger_->log(
        HaSLI::SeverityLevel::TRACE, "TechnologyAdapter::setInterfaces()");
    builder_interface_ = builder;
    registry_interface_ = registry;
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
   * but before it is started. There is no guarantee that after Technology
   * Adapter implementation is constructed, but before it is started,
   * DeviceBuilderPtr and ModelRegistryPtr will have valid values. Only after
   * this method is called, is this guaranteed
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
};

using TechnologyAdapterPtr = std::shared_ptr<TechnologyAdapter>;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP