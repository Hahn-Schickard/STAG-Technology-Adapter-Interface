#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP

#include "Information_Model/Device.hpp"

#include <memory>

namespace Technology_Adapter {
struct ModelRepositoryInterface {
  virtual ~ModelRepositoryInterface() = default;

  /**
   * @brief Adds a given Device to Information Model Repository
   *
   * Device instance MUST be built and acquired via the
   * Information_Model::DeviceBuilderInterface
   *
   * @param device
   * @return true - registration succeeded
   * @return false - registration failed
   */
  virtual bool add(Information_Model::NonemptyDevicePtr /* device */) {
    throw std::runtime_error("Called base implementation of "
                             "ModelRepositoryInterface::add");
  }

  /**
   * @brief Removes a Device, identified by the given device hash ID (calculated
   * using the Device ID), from the Information Model Repository
   *
   * @param device_id_hash
   * @return true - deletion succeeded
   * @return false - deletion failed
   */
  virtual bool remove(size_t /* device_id_hash */) {
    throw std::runtime_error("Called base implementation of "
                             "ModelRepositoryInterface::remove");
  }
};

using ModelRepositoryInterfacePtr = std::shared_ptr<ModelRepositoryInterface>;
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP