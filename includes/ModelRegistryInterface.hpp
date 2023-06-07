#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP

#include "Information_Model/Device.hpp"

#include <memory>

namespace Technology_Adapter {
/**
 * @brief ModelRegistryInterface provides access to Information Model Repository
 *
 * Implemented in Information Model Manager and used by Technology Adapter
 * implementations to (de)register Device abstraction instances
 */
struct ModelRegistryInterface {
  virtual ~ModelRegistryInterface() = default;

  /**
   * @brief Registers a given device to Information Model Registry
   *
   * Device instance MUST be built and acquired via the
   * Information_Model::DeviceBuilderInterface
   *
   * @param device
   * @return true - registration succeeded
   * @return false - registration failed
   */
  virtual bool registerDevice(
      Information_Model::NonemptyDevicePtr /* device */) {
    throw std::runtime_error(
        "Called base implementation of ModelRegistryInterface::registerDevice");
  }

  /**
   * @brief This method deletes a given Device from the Information Model
   * Registry
   *
   * @param device_id
   * @return true - deletion succeeded
   * @return false - deletion failed
   */
  virtual bool deregisterDevice(const std::string& /* device_id */) {
    throw std::runtime_error("Called base implementation of "
                             "ModelRegistryInterface::deregisterDevice");
  }
};
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP