#ifndef __TECHNOLOGY_ADAPTER_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_INTERFACE_HPP

#include "HaSLL/LoggerManager.hpp"
#include "Information_Model/DeviceBuilderInterface.hpp"

#include "DeviceRegistry.hpp"

#include <functional>
#include <memory>
#include <stdexcept>
#include <string>

namespace Technology_Adapter {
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
  using UniqueDeviceBuilderPtr =
      std::unique_ptr<Information_Model::DeviceBuilderInterface>;
  using DeviceBuilderFactory = std::function<UniqueDeviceBuilderPtr(void)>;
  using NonemptyDeviceBuilderInterfacePtr =
      Information_Model::NonemptyDeviceBuilderInterfacePtr;

  TechnologyAdapterInterface(const TechnologyAdapterInterface&) = delete;

  explicit TechnologyAdapterInterface(const std::string& name)
      : name_(name), logger(HaSLL::LoggerManager::registerLogger(name_)) {
    logger->trace(
        "TechnologyAdapterInterface::TechnologyAdapterInterface({})", name_);
  }

  virtual ~TechnologyAdapterInterface() {
    try {
      if (registry_) {
        registry_->deregistrateAll();
      }
    } catch (const std::exception& ex) {
      try {
        logger->critical("{} Technology Adapter caught an exception during "
                         "adapter destruction: {}",
            name_, ex.what());
      } catch (...) {
        // logger no longer exists
        // suppress for now
        // @TODO: look for ways to indicate a critical error occurred during
        // destruction
      }
    } catch (...) {
      try {
        logger->critical("{} Technology Adapter caught an unkown exception "
                         "during adapter destruction",
            name_);
      } catch (...) {
        // logger no longer exists
        // suppress for now
        // @TODO: look for ways to indicate a critical error occurred during
        // destruction
      }
    }
  }

  TechnologyAdapterInterface& operator=(
      const TechnologyAdapterInterface&) = delete;

  void setInterfaces(const DeviceBuilderFactory& factory,
      const NonemptyModelRepositoryInterfacePtr& repository) {
    logger->trace("Technology Adapter {} setInterfaces() method called", name_);
    if (factory) {
      factory_ = factory;
    } else {
      throw std::invalid_argument("Device Builder Factory can not be empty");
    }
    registry_ = std::make_shared<DeviceRegistry>(repository);
    interfaceSet();
  }

  /**
   * @brief Returns a new device builder instance, to construct new Device
   * abstractions.
   *
   * @pre `setInterfaces()` has been called
   *
   * @return NonemptyDeviceBuilderInterfacePtr
   * @throws std::invalid_argument - in case setInterfaces() was not called
   */
  NonemptyDeviceBuilderInterfacePtr getDeviceBuilder() const {
    if (factory_) {
      return NonemptyDeviceBuilderInterfacePtr(factory_());
    } else {
      throw std::invalid_argument(
          "Could not get Device Builder, because Device "
          "Builder Factory is not set for " +
          name_);
    }
  }

  /**
   * @brief Returns model registry interface which is used to
   * register/deregister Device abstractions.
   *
   * @pre `setInterfaces()` has been called
   *
   * @return NonemptyDeviceRegistryPtr
   * @throws std::invalid_argument - in case setInterfaces() was not called
   */
  NonemptyDeviceRegistryPtr getDeviceRegistry() const {
    return NonemptyDeviceRegistryPtr(registry_);
  }

  /**
   * @brief Returns the assigned adapter name
   *
   * @return std::string
   */
  std::string name() const { return name_; }

  /**
   * @brief Used to inform the implementation that DeviceBuilderFactory and
   * ModelRepositoryInterface interfaces are set
   *
   * If this capability is not required, you MAY leave this method as is
   *
   * @attention
   * This method is only called after construction is finished. For more
   * information, please see @ref InterfaceInstantiation
   */
  virtual void interfaceSet() {}

  /**
   * @brief Non-blocking start method.
   * MAY be overriden by the implementation
   *
   * If overriden, implementations MUST call the base method first.
   * Implementations should start a thread in the override of this method.
   * Implementations MAY throw std::runtime_error exception in case of a failed
   * start.
   *
   * @throws std::logic_error - if either DeviceBuilderFactory or
   * DeviceRegistryPtr was not set
   */
  virtual void start() {
    if (!factory_) {
      throw std::logic_error("Device Builder Factory is not set for " + name_);
    }
    if (!registry_) {
      throw std::logic_error(
          "Model Repository interface is not set for " + name_);
    }
    logger->info("{} Technology Adapter started", name_);
  }

  /**
   * @brief Blocking stop method. Blocks until the thread is finished working.
   * MAY be overriden by the implementation
   *
   * If overriden, implementations SHOULD call the base method.
   * Implementations SHOULD join the thread in the override of this method.
   */
  virtual void stop() { logger->info("{} Technology Adapter stopped", name_); }

private:
  std::string name_;
  DeviceBuilderFactory factory_;
  DeviceRegistryPtr registry_;

protected:
  HaSLL::LoggerPtr logger; // NOLINT(readability-identifier-naming)
};

using TAI = TechnologyAdapterInterface;
using TechnologyAdapterInterfacePtr = std::shared_ptr<TAI>;
using TAI_Ptr = TechnologyAdapterInterfacePtr;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP
