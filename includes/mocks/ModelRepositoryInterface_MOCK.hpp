#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP

#include "../ModelRepositoryInterface.hpp"

#include <functional>
#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {

struct ModelRepositoryMock : public ModelRepositoryInterface {
  using NonemptyDevicePtr = Information_Model::NonemptyDevicePtr;
  using RegistrationHandler = std::function<bool(NonemptyDevicePtr)>;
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
      ON_CALL(*this, add)
          .WillByDefault([this](const NonemptyDevicePtr& device) -> bool {
            return registrator_(device);
          });
    }
    if (deregistrator_) {
      ON_CALL(*this, remove)
          .WillByDefault([this](const std::string& device_id) -> bool {
            return deregistrator_(device_id);
          });
    }
  }

  MOCK_METHOD(bool, add, (const NonemptyDevicePtr& /* device */), (override));
  MOCK_METHOD(bool, remove, (const std::string& /* device_id */), (override));

private:
  RegistrationHandler registrator_;
  DeregistrationHandler deregistrator_;
};

using ModelRepositoryMockPtr = std::shared_ptr<ModelRepositoryMock>;
using NonemptyModelRepositoryMockPtr =
    Nonempty::Pointer<ModelRepositoryMockPtr>;
} // namespace testing
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP