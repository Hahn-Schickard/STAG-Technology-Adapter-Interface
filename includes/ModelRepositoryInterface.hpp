#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP

#include "Information_Model/Device.hpp"

#include <functional>
#include <memory>
#include <stdexcept>

namespace Technology_Adapter {
/**
 * @brief ModelRepository provides access to Information Model
 * Repository
 *
 * Implemented in Information Model Manager and used by Technology Adapter
 * implementations to add/remove Device abstraction instances
 */
struct ModelRepository {
  virtual ~ModelRepository() = default;

  /**
   * @brief Adds a given Device to Information Model Repository
   *
   * Device instance MUST be built and acquired via the
   * DeviceBuilderInterface
   *
   * @throws std::runtime_error - if base implementation was called
   *
   * @param device
   * @return true - registration succeeded
   * @return false - registration failed
   */
  virtual bool add(const Information_Model::DevicePtr& device) = 0;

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
  virtual bool remove(const std::string& device_id) = 0;
};

using ModelRepositoryPtr = std::shared_ptr<ModelRepository>;

/**
 * @brief Create a dummy ModelRepository instance that can be used when calling
 * TechnologyAdapterInterface::setInterfaces() method. Forwards
 * ModelRepository::add() and ModelRepository::remove() calls to the provided
 * Callables, if any are provided.
 *
 * @attention Use this only for testing
 *
 * @param adder - is used to forward ModelRepository::add() call
 * @param remover  - is used to forward ModelRepository::remove() call
 * @return ModelRepositoryPtr
 */
ModelRepositoryPtr makeDummyModelRepo(
    std::function<bool(const Information_Model::DevicePtr&)> adder = nullptr,
    std::function<bool(const std::string&)> remover = nullptr);
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_INTERFACE_HPP