#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP

#include "../ModelRegistryInterface.hpp"

#include <functional>
#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {

using RegistrationHandler =
    std::function<bool(Information_Model::NonemptyDevicePtr)>;
using DeregistrationHandler = std::function<bool(size_t)>;

struct ModelRegistryMock : public ModelRegistryInterface {
  ModelRegistryMock() = default;
  ModelRegistryMock(RegistrationHandler registrator)
      : ModelRegistryMock(registrator, DeregistrationHandler()) {}
  ModelRegistryMock(DeregistrationHandler deregistrator)
      : ModelRegistryMock(RegistrationHandler(), deregistrator) {}
  ModelRegistryMock(
      RegistrationHandler registrator, DeregistrationHandler deregistrator)
      : registrator_(registrator), deregistrator_(deregistrator) {
    if (registrator_) {
      ON_CALL(*this, registerDevice)
          .WillByDefault(
              [this](Information_Model::NonemptyDevicePtr device) -> bool {
                return registrator_(device);
              });
    }
    if (deregistrator_) {
      ON_CALL(*this, deregisterDevice)
          .WillByDefault([this](size_t device_id_hash) -> bool {
            return deregistrator_(device_id_hash);
          });
    }
  }

  MOCK_METHOD(bool, registerDevice,
      (Information_Model::NonemptyDevicePtr /* device */), (override));
  MOCK_METHOD(
      bool, deregisterDevice, (size_t /* device_id_hash */), (override));

private:
  RegistrationHandler registrator_;
  DeregistrationHandler deregistrator_;
};
} // namespace testing
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP