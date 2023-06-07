#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP

#include "../ModelRepositoryInterface.hpp"

#include <functional>
#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {

using RegistrationHandler =
    std::function<bool(Information_Model::NonemptyDevicePtr)>;
using DeregistrationHandler = std::function<bool(size_t)>;

struct ModelRepositoryMock : public ModelRepositoryInterface {
  ModelRepositoryMock() = default;
  ModelRepositoryMock(RegistrationHandler registrator)
      : ModelRepositoryMock(registrator, DeregistrationHandler()) {}
  ModelRepositoryMock(DeregistrationHandler deregistrator)
      : ModelRepositoryMock(RegistrationHandler(), deregistrator) {}
  ModelRepositoryMock(
      RegistrationHandler registrator, DeregistrationHandler deregistrator)
      : registrator_(registrator), deregistrator_(deregistrator) {
    if (registrator_) {
      ON_CALL(*this, add)
          .WillByDefault(
              [this](Information_Model::NonemptyDevicePtr device) -> bool {
                return registrator_(device);
              });
    }
    if (deregistrator_) {
      ON_CALL(*this, remove)
          .WillByDefault([this](size_t device_id_hash) -> bool {
            return deregistrator_(device_id_hash);
          });
    }
  }

  MOCK_METHOD(bool, add, (Information_Model::NonemptyDevicePtr /* device */),
      (override));
  MOCK_METHOD(bool, remove, (size_t /* device_id_hash */), (override));

private:
  RegistrationHandler registrator_;
  DeregistrationHandler deregistrator_;
};
} // namespace testing
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP