#ifndef __TECHNOLOGY_ADAPTER_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_INTERFACE_HPP

#include "HaSLL/LoggerManager.hpp"
#include "Information_Model/DeviceBuilder.hpp"

#include "DeviceRegistry.hpp"

#include <functional>
#include <memory>
#include <stdexcept>
#include <string>

namespace Technology_Adapter {

struct DeviceBuilderFactoryNotSet : std::logic_error {
  explicit DeviceBuilderFactoryNotSet(const std::string& tai_name)
      : logic_error("Device Builder Factory is not set for " + tai_name +
            " technology adapter") {}
};

struct ModelRepositoryNotSet : std::logic_error {
  explicit ModelRepositoryNotSet(const std::string& tai_name)
      : logic_error("Model Repository interface is not set for " + tai_name +
            " technology adapter") {}
};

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
  using DeviceBuilderFactory =
      std::function<Information_Model::DeviceBuilderPtr(void)>;

  TechnologyAdapterInterface(const TechnologyAdapterInterface&) = delete;

  explicit TechnologyAdapterInterface(const std::string& name);

  virtual ~TechnologyAdapterInterface();

  TechnologyAdapterInterface& operator=(
      const TechnologyAdapterInterface&) = delete;

  void setInterfaces(const DeviceBuilderFactory& factory,
      const ModelRepositoryPtr& repository);

  /**
   * @brief Returns a new device builder instance, to construct new Device
   * abstractions.
   *
   * @pre `setInterfaces()` has been called
   *
   * @throws DeviceBuilderFactoryNotSet - in case setInterfaces() was not called
   *
   * @return NonemptyDeviceBuilderInterfacePtr
   */
  Information_Model::DeviceBuilderPtr getDeviceBuilder() const;

  /**
   * @brief Returns model registry interface which is used to
   * register/deregister Device abstractions.
   *
   * @pre `setInterfaces()` has been called
   *
   * @throws ModelRepositoryNotSet - in case setInterfaces() was not called
   *
   * @return NonemptyDeviceRegistryPtr
   */
  DeviceRegistryPtr getDeviceRegistry() const;

  /**
   * @brief Returns the assigned adapter name
   *
   * @return std::string
   */
  std::string name() const;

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
   * Implementations MAY throw std::runtime_error exception in case of a
   * failed start.
   *
   * @throws std::logic_error - if either DeviceBuilderFactory or
   * DeviceRegistryPtr was not set
   */
  virtual void start();

  /**
   * @brief Blocking stop method. Blocks until the thread is finished working.
   * MAY be overriden by the implementation
   *
   * If overriden, implementations SHOULD call the base method.
   * Implementations SHOULD join the thread in the override of this method.
   */
  virtual void stop();

private:
  std::string name_;
  DeviceBuilderFactory factory_;
  DeviceRegistryPtr registry_;

protected:
  HaSLL::LoggerPtr logger;
};

using TAI = TechnologyAdapterInterface;
using TechnologyAdapterInterfacePtr = std::shared_ptr<TAI>;
using TAI_Ptr = TechnologyAdapterInterfacePtr;
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_INTERFACE_HPP
