#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP

#include "Information_Model/Device.hpp"

#include <memory>

namespace Technology_Adapter {
class ModelRegistryInterface {
public:
  virtual ~ModelRegistryInterface() = default;

  /**
   * @brief This method takes ownership of a given Device instance and registers
   * it within the Information Model. This method MUST be called like this:
   * @code{.cpp}
   * auto device = BuildingAndRegistrationInterface->getDevice();
   * BuildingAndRegistrationInterface->registerDevice(move(device));
   * @endcode
   *
   * @param device
   * @return true - registration succeeded
   * @return false - registration failed
   */
  virtual bool registerDevice(
      std::shared_ptr<Information_Model::Device> /* device */) {
    throw std::runtime_error(
        "Called base implementation of ModelRegistryInterface::registerDevice");
  }

  /**
   * @brief This method deletes a given Device, identified by its ID.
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