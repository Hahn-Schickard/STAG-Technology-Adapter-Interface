#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP

#include "../ModelRepositoryInterface.hpp"

#include <functional>
#include <gmock/gmock.h>

namespace Technology_Adapter::testing {
struct ModelRepositoryMock : public ModelRepository {
  using DevicePtr = Information_Model::DevicePtr;
  using RegistrationHandler = std::function<bool(DevicePtr)>;
  using DeregistrationHandler = std::function<bool(const std::string&)>;

  ModelRepositoryMock() = default;
  explicit ModelRepositoryMock(const RegistrationHandler& registrator)
      : ModelRepositoryMock(registrator, DeregistrationHandler()) {}
  explicit ModelRepositoryMock(const DeregistrationHandler& deregistrator)
      : ModelRepositoryMock(RegistrationHandler(), deregistrator) {}
  ModelRepositoryMock(const RegistrationHandler& registrator,
      const DeregistrationHandler& deregistrator)
      : registrator_(registrator), deregistrator_(deregistrator) {
    if (registrator_) {
      ON_CALL(*this, add).WillByDefault([this](const DevicePtr& device) {
        return registrator_(device);
      });
    }
    if (deregistrator_) {
      ON_CALL(*this, remove)
          .WillByDefault([this](const std::string& device_id) {
            return deregistrator_(device_id);
          });
    }
  }

  MOCK_METHOD(bool, add, (const DevicePtr&), (override));
  MOCK_METHOD(bool, remove, (const std::string&), (override));

private:
  RegistrationHandler registrator_;
  DeregistrationHandler deregistrator_;
};

using ModelRepositoryMockPtr = std::shared_ptr<ModelRepositoryMock>;
} // namespace Technology_Adapter::testing

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP