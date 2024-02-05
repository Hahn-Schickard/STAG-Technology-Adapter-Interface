#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP

#include "Information_Model/Device.hpp"

#include <memory>
#include <stdexcept>

namespace Technology_Adapter {
/**
 * @brief ModelRepositoryInterface provides access to Information Model
 * Repository
 *
 * Implemented in Information Model Manager and used by Technology Adapter
 * implementations to add/remove Device abstraction instances
 */
struct ModelRepositoryInterface {
  virtual ~ModelRepositoryInterface() = default;

  /**
   * @brief Adds a given Device to Information Model Repository
   *
   * Device instance MUST be built and acquired via the
   * Information_Model::DeviceBuilderInterface
   *
   * @throws std::runtime_error - if base implementation was called
   *
   * @param device
   * @return true - registration succeeded
   * @return false - registration failed
   */
  virtual bool add(const Information_Model::NonemptyDevicePtr& /* device */) {
    throw std::runtime_error("Called base implementation of "
                             "ModelRepositoryInterface::add");
  }

  /**
   * @brief Removes a Device, identified by the given device ID, from the
   * Information Model Repository
   *
   * @throws std::runtime_error - if base implementation was called
   *
   * @param device_id
   * @return true - deletion succeeded
   * @return false - deletion failed
   */
  virtual bool remove(const std::string& /* device_id */) {
    throw std::runtime_error("Called base implementation of "
                             "ModelRepositoryInterface::remove");
  }
};

using ModelRepositoryInterfacePtr = std::shared_ptr<ModelRepositoryInterface>;
using NonemptyModelRepositoryInterfacePtr =
    NonemptyPointer::NonemptyPtr<ModelRepositoryInterfacePtr>;
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP